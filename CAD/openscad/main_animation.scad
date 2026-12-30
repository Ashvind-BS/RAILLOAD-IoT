// RAILLOAD-IoT SIH 2026 - 3D Presentation Animation

// $t is OpenSCAD's internal animation variable (loops from 0.0 to 1.0)
// We calculate the X position of the wagon based on time
start_x = -400;
end_x = 400;
current_x = start_x + ($t * (end_x - start_x));

// --- 1. STATIC ENVIRONMENT ---
module infrastructure() {
    // Tracks / Sleepers (Distributed along the rail line)
    color("SaddleBrown") {
        for (i = [-500 : 100 : 500]) {
            translate([i, 0, 0]) import("part_sleeper.stl");
        }
    }

    // Instrumented Weighbridge
    color("DimGray") import("part_wb_base.stl");
    color("Silver") translate([0, 0, 1]) import("part_wb_deck.stl");

    // Sensor Gantry
    color("DarkSlateGray") {
        // Posts (Shifted up to stand on the ground, and outward to clear tracks)
        translate([0, 110, 113]) import("part_gantry_post.stl");
        translate([0, -110, 113]) import("part_gantry_post.stl");
        
        // Overhead Beam
        translate([0, 0, 232]) import("part_gantry_beam.stl");
    }

    // ToF / LiDAR Bracket & Simulated Laser
    color("Gold") translate([0, 0, 238]) import("part_tof_bracket.stl");
    
    // Visual effect: Semi-transparent LiDAR scan cone
    color("Red", 0.3) 
        translate([0, 0, 230]) 
        rotate([180, 0, 0]) // Point downward
        cylinder(h=160, r1=2, r2=40, center=false, $fn=50);
}

// --- 2. DYNAMIC WAGON ---
module rolling_stock() {
    // Move the entire wagon assembly along the X-axis over time
    translate([current_x, 0, 0]) {
        
        // Wagon Body
        color("FireBrick") import("part_body.stl");
        
        // Bogies (Front and Rear wheels/frames)
        color("#202020") {
            translate([110, 0, 0]) import("part_bogie_frame.stl");
            translate([-110, 0, 0]) import("part_bogie_frame.stl");
        }
        
        // Optional: Simulated Coal Load Block inside the wagon
        color("#252525") 
            translate([0, 0, 130]) 
            scale([0.9, 0.8, 1]) 
            cube([280, 80, 40], center=true);
    }
}

// --- 3. RENDER SCENE ---
infrastructure();
rolling_stock();