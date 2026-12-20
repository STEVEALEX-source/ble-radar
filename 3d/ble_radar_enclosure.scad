// BLE Proximity Radar - 2-Piece Enclosure (60x60mm PCB)
pcb_w = 60.0;
pcb_d = 60.0;
wall  = 2.0;
clearance = 0.6;
inner_w = pcb_w + clearance * 2;
inner_d = pcb_d + clearance * 2;
base_h = 12.0;
lid_h  = 6.0;
outer_w = inner_w + wall * 2;
outer_d = inner_d + wall * 2;

module rounded_box(w, d, h, r=2.0) {
    hull() {
        for (x = [r, w-r], y = [r, d-r]) {
            translate([x, y, 0]) cylinder(h=h, r=r, $fn=24);
        }
    }
}

module base_case() {
    difference() {
        rounded_box(outer_w, outer_d, base_h, 2.5);
        translate([wall, wall, wall]) cube([inner_w, inner_d, base_h]);
        translate([wall + 40, outer_d - wall - 1, base_h - 5]) cube([11, wall + 3, 6]);
        translate([outer_w - wall - 1, wall + 12, base_h - 6]) cube([wall + 3, 11, 6]);
    }
    for (x = [wall + 3, outer_w - wall - 3], y = [wall + 3, outer_d - wall - 3]) {
        translate([x, y, wall])
            difference() {
                cylinder(h=4.0, r=2.4, $fn=16);
                cylinder(h=5.0, r=1.0, $fn=16);
            }
    }
}

module top_lid() {
    difference() {
        rounded_box(outer_w, outer_d, lid_h, 2.5);
        translate([wall, wall, 0]) cube([inner_w, inner_d, lid_h - wall]);
        translate([wall + 6, wall + 34, lid_h - wall - 1]) cube([26, 15, wall + 2]);
        translate([wall + 44, wall + 33, lid_h - wall - 1]) cylinder(h=wall + 2, r=2.6, $fn=20);
        translate([wall + 14, wall + 18, lid_h - wall - 1]) cylinder(h=wall + 2, r=2.6, $fn=20);
    }
}

base_case();
translate([outer_w + 10, 0, 0]) top_lid();
