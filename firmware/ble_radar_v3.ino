#include <Arduino.h>
#include <U8g2lib.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <Preferences.h>

#define OLED_SDA 5
#define OLED_SCL 6
#define BTN_BOOT 9

U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, OLED_SCL, OLED_SDA, U8X8_PIN_NONE);

Preferences prefs;
BLEScan* pBLEScan = nullptr;

struct Target {
  String addr;
  String name;
  float smoothRssi;
  int lastRssi;
  unsigned long lastSeenMs;
};

static const int MAX_TARGETS = 16;
Target targets[MAX_TARGETS];
int targetCount = 0;
int selectedIdx = 0;

enum Mode { MODE_SCAN, MODE_LOCK };
Mode mode = MODE_SCAN;
String trackedAddr = "";
String trackedName = "";
float trackedSmoothRssi = -95.0f;
int trackedPeakRssi = -95;
unsigned long trackedLastSeen = 0;

bool btnDown = false;
bool holdHandled = false;
unsigned long pressStartMs = 0;
unsigned long lastReleaseMs = 0;
int pendingTaps = 0;

unsigned long lastScanMs = 0;
unsigned long lastDrawMs = 0;
float sweepAngle = 0.0f;

float estimateMeters(float rssi) {
  const float txPower = -59.0f;
  const float n = 2.2f;
  if (rssi >= -10.0f) return 0.1f;
  return powf(10.0f, (txPower - rssi) / (10.0f * n));
}

int rssiToPercent(float rssi) {
  int pct = (int)map((long)roundf(rssi), -95, -42, 0, 100);
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return pct;
}

void sortTargets() {
  for (int i = 0; i < targetCount - 1; i++) {
    for (int j = i + 1; j < targetCount; j++) {
      if (targets[j].smoothRssi > targets[i].smoothRssi) {
        Target tmp = targets[i];
        targets[i] = targets[j];
        targets[j] = tmp;
      }
    }
  }
}

void pruneStaleTargets() {
  unsigned long now = millis();
  int writeIdx = 0;
  for (int i = 0; i < targetCount; i++) {
    if (now - targets[i].lastSeenMs <= 15000) {
      targets[writeIdx++] = targets[i];
    }
  }
  targetCount = writeIdx;
  if (selectedIdx >= targetCount) selectedIdx = 0;
}

void upsertTarget(const String& addr, const String& name, int rssi) {
  unsigned long now = millis();

  if (mode == MODE_LOCK && addr == trackedAddr) {
    trackedSmoothRssi = (trackedLastSeen == 0)
      ? (float)rssi
      : (0.65f * trackedSmoothRssi + 0.35f * (float)rssi);
    if (name.length() > 0) trackedName = name;
    if (rssi > trackedPeakRssi) trackedPeakRssi = rssi;
    trackedLastSeen = now;
  }

  for (int i = 0; i < targetCount; i++) {
    if (targets[i].addr == addr) {
      targets[i].smoothRssi = 0.6f * targets[i].smoothRssi + 0.4f * (float)rssi;
      targets[i].lastRssi = rssi;
      targets[i].lastSeenMs = now;
      if (name.length() > 0) targets[i].name = name;
      return;
    }
  }

  if (targetCount < MAX_TARGETS) {
    targets[targetCount++] = { addr, name, (float)rssi, rssi, now };
  } else {
    int weakest = 0;
    for (int i = 1; i < MAX_TARGETS; i++) {
      if (targets[i].smoothRssi < targets[weakest].smoothRssi) weakest = i;
    }
    if ((float)rssi > targets[weakest].smoothRssi) {
      targets[weakest] = { addr, name, (float)rssi, rssi, now };
    }
  }
}

class RadarCallbacks : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice dev) override {
    String addr = String(dev.getAddress().toString().c_str());
    addr.toUpperCase();
    String name = dev.haveName() ? String(dev.getName().c_str()) : "";
    int rssi = dev.getRSSI();
    upsertTarget(addr, name, rssi);
  }
};

void saveTrackedToNVS() {
  prefs.begin("bleradar", false);
  prefs.putString("addr", trackedAddr);
  prefs.putString("name", trackedName);
  prefs.end();
}

void clearTrackedFromNVS() {
  prefs.begin("bleradar", false);
  prefs.clear();
  prefs.end();
}

void loadTrackedFromNVS() {
  prefs.begin("bleradar", true);
  trackedAddr = prefs.getString("addr", "");
  trackedName = prefs.getString("name", "");
  prefs.end();
  if (trackedAddr.length() > 0) {
    mode = MODE_LOCK;
    trackedSmoothRssi = -95.0f;
    trackedPeakRssi = -95;
    trackedLastSeen = 0;
  }
}

void lockCurrentTarget() {
  if (targetCount == 0) return;
  Target& t = targets[selectedIdx];
  trackedAddr = t.addr;
  trackedName = t.name;
  trackedSmoothRssi = t.smoothRssi;
  trackedPeakRssi = t.lastRssi;
  trackedLastSeen = millis();
  saveTrackedToNVS();
  mode = MODE_LOCK;
}

void nextTarget() {
  if (targetCount == 0) return;
  selectedIdx = (selectedIdx + 1) % targetCount;
  if (mode == MODE_LOCK) {
    Target& t = targets[selectedIdx];
    trackedAddr = t.addr;
    trackedName = t.name;
    trackedSmoothRssi = t.smoothRssi;
    trackedPeakRssi = t.lastRssi;
    trackedLastSeen = t.lastSeenMs;
    saveTrackedToNVS();
  }
}

void handleButton() {
  unsigned long now = millis();
  bool down = (digitalRead(BTN_BOOT) == LOW);

  if (down && !btnDown) {
    btnDown = true;
    pressStartMs = now;
    holdHandled = false;
  } else if (down && btnDown && !holdHandled) {
    if (now - pressStartMs >= 950) {
      trackedAddr = "";
      trackedName = "";
      clearTrackedFromNVS();
      mode = MODE_SCAN;
      pendingTaps = 0;
      holdHandled = true;
    }
  } else if (!down && btnDown) {
    unsigned long held = now - pressStartMs;
    btnDown = false;
    if (!holdHandled && held >= 30) {
      pendingTaps++;
      lastReleaseMs = now;
    }
  }

  if (pendingTaps > 0 && (now - lastReleaseMs >= 220)) {
    if (pendingTaps >= 2) {
      mode = (mode == MODE_SCAN) ? MODE_LOCK : MODE_SCAN;
      if (mode == MODE_LOCK) lockCurrentTarget();
    } else {
      nextTarget();
    }
    pendingTaps = 0;
  }
}

void drawRadarScreen() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tf);

  unsigned long now = millis();
  bool hasTarget = false;
  String label = "NO BEACON";
  float rssi = -95.0f;
  int peak = -95;
  bool stale = false;

  if (mode == MODE_LOCK && trackedAddr.length() > 0) {
    hasTarget = true;
    label = trackedName.length() > 0 ? trackedName : trackedAddr.substring(9);
    stale = (trackedLastSeen == 0) || (now - trackedLastSeen > 6000);
    rssi = stale ? -95.0f : trackedSmoothRssi;
    peak = trackedPeakRssi;
  } else if (targetCount > 0) {
    if (selectedIdx >= targetCount) selectedIdx = 0;
    Target& t = targets[selectedIdx];
    hasTarget = true;
    label = t.name.length() > 0 ? t.name : t.addr.substring(9);
    stale = (now - t.lastSeenMs > 6000);
    rssi = t.smoothRssi;
    peak = t.lastRssi;
  }

  char hdr[26];
  snprintf(hdr, sizeof(hdr), "%s %d/%d",
           mode == MODE_LOCK ? "LOCK" : "SCAN",
           targetCount > 0 ? selectedIdx + 1 : 0,
           targetCount);
  u8g2.drawStr(0, 10, hdr);
  u8g2.setFont(u8g2_font_5x7_tf);
  u8g2.drawStr(74, 10, "1x:NXT 2x:LCK");
  u8g2.drawHLine(0, 13, 128);

  const int cx = 25;
  const int cy = 40;
  u8g2.drawCircle(cx, cy, 21, U8G2_DRAW_ALL);
  u8g2.drawCircle(cx, cy, 13, U8G2_DRAW_ALL);
  u8g2.drawCircle(cx, cy, 5, U8G2_DRAW_ALL);

  int sx = cx + (int)(cosf(sweepAngle) * 21.0f);
  int sy = cy + (int)(sinf(sweepAngle) * 21.0f);
  u8g2.drawLine(cx, cy, sx, sy);

  int pct = hasTarget ? rssiToPercent(rssi) : 0;
  if (hasTarget && !stale) {
    float radius = ((100 - pct) / 100.0f) * 19.0f;
    int bx = cx + (int)(cosf(sweepAngle * 0.35f) * radius);
    int by = cy + (int)(sinf(sweepAngle * 0.35f) * radius);
    u8g2.drawDisc(bx, by, 2, U8G2_DRAW_ALL);
  }

  if (label.length() > 12) label = label.substring(0, 12);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(53, 25, label.c_str());

  char line2[22];
  if (!hasTarget) {
    snprintf(line2, sizeof(line2), "Scanning...");
  } else if (stale) {
    snprintf(line2, sizeof(line2), "LOST %lus", (now - trackedLastSeen) / 1000);
  } else {
    snprintf(line2, sizeof(line2), "%ddBm %d%%", (int)roundf(rssi), pct);
  }
  u8g2.drawStr(53, 37, line2);

  char line3[18];
  if (hasTarget && !stale) {
    snprintf(line3, sizeof(line3), "~%.1fm", estimateMeters(rssi));
  } else {
    snprintf(line3, sizeof(line3), "--.-m");
  }
  u8g2.drawStr(53, 48, line3);

  u8g2.drawFrame(53, 52, 73, 10);
  int fillW = (pct * 69) / 100;
  if (fillW > 0) u8g2.drawBox(55, 54, fillW, 6);

  int peakPct = rssiToPercent((float)peak);
  int peakX = 55 + (peakPct * 69) / 100;
  u8g2.drawVLine(peakX, 50, 14);

  u8g2.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_BOOT, INPUT_PULLUP);
  u8g2.begin();
  loadTrackedFromNVS();

  BLEDevice::init("C3-Radar-v3");
  pBLEScan = BLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new RadarCallbacks());
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(80);
  pBLEScan->setWindow(60);
}

void loop() {
  handleButton();

  unsigned long now = millis();
  if (now - lastScanMs > 550) {
    lastScanMs = now;
    pBLEScan->start(1, false);
    handleButton();
    pBLEScan->clearResults();
    pruneStaleTargets();
    sortTargets();
  }

  if (now - lastDrawMs > 65) {
    lastDrawMs = now;
    sweepAngle += 0.32f;
    if (sweepAngle > TWO_PI) sweepAngle -= TWO_PI;
    drawRadarScreen();
  }
}
