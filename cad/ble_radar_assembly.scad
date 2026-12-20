// BLE Proximity Radar - Full Assembly Source CAD (OpenSCAD)
show_electronics = true;
explode = 0.0;

module pcb_board() { color("#1b6b3a") cube([60, 60, 1.6]); }
module esp32_c3_supermini() {
    color("#2b1414") translate([39, 34, 1.6]) cube([18, 22, 3.0]);
    color("#b8bcc2") translate([43, 52, 4.6]) cube([9, 6, 3.2]);
}
module oled_128x64() {
    color("#16396e") translate([6, 33, 1.6]) cube([27, 25, 2.2]);
    color("#dce6f2") translate([9, 38, 3.8]) cube([21, 13, 1.2]);
}
module tp4056_mod() { color("#1c4e80") translate([38, 17, 1.6]) cube([19, 13, 2.5]); }
module lipo_battery() { color("#9aa0a6") translate([6, 4, 1.6]) cube([29, 14, 5.5]); }
module push_button(x, y) {
    color("#d0d4d9") translate([x, y, 1.6]) cube([6, 6, 3.5]);
    color("#1f1f1f") translate([x+1.5, y+1.5, 5.1]) cylinder(h=1.5, r=1.5, $fn=16);
}
module enclosure_base() {
    color("#2c2f36") difference() {
        cube([65.2, 65.2, 12.0]);
        translate([2, 2, 2]) cube([61.2, 61.2, 11.0]);
    }
}
module enclosure_lid() {
    color("#3a3f47") difference() {
        cube([65.2, 65.2, 5.0]);
        translate([2, 2, 0]) cube([61.2, 61.2, 3.0]);
        translate([11, 40, 2.5]) cube([22, 14, 3.0]);
        translate([47, 32, 2.5]) cylinder(h=3.0, r=2.6, $fn=20);
        translate([14, 21, 2.5]) cylinder(h=3.0, r=2.6, $fn=20);
    }
}

translate([-2.6, -2.6, -2.0 - explode]) enclosure_base();
translate([2.6, 2.6, 0]) {
    pcb_board();
    if (show_electronics) {
        esp32_c3_supermini();
        oled_128x64();
        tp4056_mod();
        lipo_battery();
        push_button(44, 29);
        push_button(11, 18);
    }
}
translate([-2.6, -2.6, 10.0 + explode * 2.0]) enclosure_lid();
