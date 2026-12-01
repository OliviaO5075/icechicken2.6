#include "main.h"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

// These are out of 127
const int DRIVE_SPEED = 127;
const int TURN_SPEED = 127;
const int SWING_SPEED = 110;

///
// Constants
///
void default_constants() {
  // P, I, D, and Start I
  chassis.pid_drive_constants_set(15.6, 0.0, 32.0);         // Fwd/rev constants, used for odom and non odom motions, 41
  chassis.pid_heading_constants_set(13.0, 0.0, 22.0);        // Holds the robot straight while going forward without odom
  chassis.pid_turn_constants_set(11.0, 0.05, 57.0, 15.0);     // Turn in place constants
  chassis.pid_swing_constants_set(6.0, 0.0, 65.0);           // Swing constants
  chassis.pid_odom_angular_constants_set(6.5, 0.0, 52.5);    // Angular control for odom motions
  chassis.pid_odom_boomerang_constants_set(5.8, 0.0, 32.5);  // Angular control for boomerang motions

  // Exit conditions
  chassis.pid_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
  chassis.pid_swing_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
  chassis.pid_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 500_ms);
  chassis.pid_odom_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 750_ms);
  chassis.pid_odom_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 750_ms);
  chassis.pid_turn_chain_constant_set(3_deg);
  chassis.pid_swing_chain_constant_set(5_deg);
  chassis.pid_drive_chain_constant_set(3_in);

  // Slew constants
  chassis.slew_turn_constants_set(3_deg, 70);
  chassis.slew_drive_constants_set(3_in, 70);
  chassis.slew_swing_constants_set(3_in, 80);

  // The amount that turns are prioritized over driving in odom motions
  // - if you have tracking wheels, you can run this higher.  1.0 is the max
  chassis.odom_turn_bias_set(0.9);

  chassis.odom_look_ahead_set(7_in);           // This is how far ahead in the path the robot looks at
  chassis.odom_boomerang_distance_set(16_in);  // This sets the maximum distance away from target that the carrot point can be
  chassis.odom_boomerang_dlead_set(0.625);     // This handles how aggressive the end of boomerang motions are

  chassis.pid_angle_behavior_set(ez::shortest);  // Changes the default behavior for turning, this defaults it to the shortest path there
}

///
// Drive Example
///
void drive_example() {
  // toggle
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(1000);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_drive_set(11_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(9.5_in, DRIVE_SPEED);
  chassis.pid_wait();

  // score pre load
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();
   
  sixbar.set_brake_mode(MOTOR_BRAKE_HOLD);
  sixbar1.set_brake_mode(MOTOR_BRAKE_HOLD); 

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(300);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_swing_set(ez::LEFT_SWING, -90_deg, -110, -45);
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(20_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-3.5_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(650);
  sixbar.move(0);
  sixbar1.move(0);

  claw.set(true);
  pros::delay(100);

  // // get wall stack
  chassis.pid_drive_set(-5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-40_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(18_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-20_deg, 110);
  chassis.pid_wait();

  chassis.pid_drive_set(3_in, 50);
  chassis.pid_wait();

  claw.set(false);
  pros::delay(500);

  //score wall stack
  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(50);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_drive_set(-2_in, 50);
  chassis.pid_wait();

  chassis.pid_turn_set(-37_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-21_in, 127);
  chassis.pid_wait_quick_chain();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(400);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(9_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(200);
  sixbar.move(0);
  sixbar1.move(0);

  claw.set(true);
  pros::delay(200);
  
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

}


void turn_example() {
 // toggle
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(1000);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_drive_set(11_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(9.5_in, DRIVE_SPEED);
  chassis.pid_wait();

  // score pre load
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(300);
  sixbar.move(0);
  sixbar1.move(0);
   
  sixbar.set_brake_mode(MOTOR_BRAKE_HOLD);
  sixbar1.set_brake_mode(MOTOR_BRAKE_HOLD); 

  chassis.pid_swing_set(ez::LEFT_SWING, 90_deg, -45, -110);
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(30_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-3.5_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(650);
  sixbar.move(0);
  sixbar1.move(0);

  claw.set(true);
  pros::delay(500);

  // get wall stack
  chassis.pid_drive_set(-5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(42_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(18_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(20_deg, 110);
  chassis.pid_wait();

  chassis.pid_drive_set(3_in, 50);
  chassis.pid_wait();

  claw.set(false);
  pros::delay(500);

  //score wall stack
  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(50);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_drive_set(-2_in, 50);
  chassis.pid_wait();

  chassis.pid_turn_set(37_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-21_in, 127);
  chassis.pid_wait_quick_chain();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(400);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(9_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(200);
  sixbar.move(0);
  sixbar1.move(0);

  claw.set(true);
  pros::delay(200);
  
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();
}

///
// Combining Turn + Drive
///
void drive_and_turn() {
    // toggle
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(15_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(15_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(500);
  sixbar.move(0);
  sixbar1.move(0);

  // score pre load
  chassis.pid_drive_set(-10.5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();
   
  sixbar.set_brake_mode(MOTOR_BRAKE_HOLD);
  sixbar1.set_brake_mode(MOTOR_BRAKE_HOLD); 

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(50);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_swing_set(ez::LEFT_SWING, -90_deg, -110, -45);
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(18_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-3_in, DRIVE_SPEED);
  chassis.pid_wait();

  claw.set(true);
  pros::delay(750);

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(200);
  sixbar.move(0);
  sixbar1.move(0);

  // get wall stack
  chassis.pid_drive_set(-4_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();
  chassis.pid_turn_set(-42_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(15_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-20_deg, 110);
  chassis.pid_wait();

  chassis.pid_drive_set(6_in, 50);
  chassis.pid_wait();

  claw.set(false);
  pros::delay(500);

  //score wall stack
  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(50);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_drive_set(-2_in, 50);
  chassis.pid_wait();

  chassis.pid_turn_set(-37_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-21_in, 127);
  chassis.pid_wait_quick_chain();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(400);
  sixbar.move(0);
  sixbar1.move(0);

  chassis.pid_turn_set(-90_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(9_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(200);
  sixbar.move(0);
  sixbar1.move(0);

  claw.set(true);
  pros::delay(200);
  
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(180_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(50_in, DRIVE_SPEED);
  chassis.pid_wait();
}

///
// Wait Until and Changing Max Speed
///
void wait_until_change_speed() {
  chassis.pid_drive_set(0_in, DRIVE_SPEED);
  chassis.pid_wait();
}

///
// Swing Example
///
void swing_example() {
  chassis.pid_drive_set(73_in, DRIVE_SPEED);
  chassis.pid_wait();
}

///
// Motion Chaining
///
void motion_chaining() {
  sixbar.set_brake_mode(MOTOR_BRAKE_HOLD);
  sixbar1.set_brake_mode(MOTOR_BRAKE_HOLD); 

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);
  
  chassis.pid_drive_set(12_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(3_deg, TURN_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);

  chassis.pid_drive_set(-3.5_in, DRIVE_SPEED);
  chassis.pid_wait();
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  // get wall stack
  chassis.pid_drive_set(-7_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(91_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(4_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(113_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(6_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  claw.set(false);
  pros::delay(500);

  chassis.pid_drive_set(-1_in, 127);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(87_deg, 127);
  chassis.pid_wait();

  // back out to score
  chassis.pid_drive_set(-2_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(68_deg, 127);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(650);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);

  chassis.pid_drive_set(-5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(127, 127);

  chassis.pid_turn_set(24_deg, 50);
  chassis.pid_wait();

  // align with goal for scoring wall stack
  chassis.pid_drive_set(8_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_drive_set(-1.5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(550);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  //change toggles
  chassis.pid_drive_set(-9_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(42_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-15_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(62_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.drive_set(50, 0);

  chassis.pid_drive_set(6_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(65_deg, TURN_SPEED);
  chassis.pid_wait();

  intake.move(-80);
  intake1.move(-80);
  pros::delay(675);
  intake.move(0);
  intake1.move(0);
  pros::delay(5);

  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();
}

///
// Auto that tests everything
///
void combining_movements() {
  sixbar.set_brake_mode(MOTOR_BRAKE_HOLD);
  sixbar1.set_brake_mode(MOTOR_BRAKE_HOLD); 

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);

  chassis.drive_set(0, 127);
  
  chassis.pid_drive_set(12_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);

  chassis.drive_set(127, 127);

  chassis.pid_drive_set(-3_in, DRIVE_SPEED);
  chassis.pid_wait();
  pros::delay(50);

  chassis.pid_turn_set(-8_deg, TURN_SPEED);
  chassis.pid_wait();

  claw.set(true);
  pros::delay(500);

  // get wall stack
  chassis.pid_drive_set(-7_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(-86_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.drive_set(0, 80);

  chassis.pid_drive_set(1_in, 50);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-114_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(4.5_in, 50);
  chassis.pid_wait_quick_chain();

  claw.set(false);
  pros::delay(500);

  chassis.drive_set(127, 127);

  chassis.pid_drive_set(-1_in, 50);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-87_deg, 50);
  chassis.pid_wait();

  // back out to score
  chassis.drive_set(0, 90);

  chassis.pid_drive_set(-2_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(700);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);

  chassis.pid_turn_set(-5_deg, TURN_SPEED);
  chassis.pid_wait();

  // align with goal for scoring wall stack
  chassis.pid_drive_set(5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(550);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  //change toggles
  chassis.pid_drive_set(-7_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-42_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-5_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-49_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-14_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-66_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.drive_set(0, 50);

  chassis.pid_drive_set(6_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(-72_deg, TURN_SPEED);
  chassis.pid_wait();

  intake.move(-80);
  intake1.move(-80);
  pros::delay(675);
  intake.move(0);
  intake1.move(0);
  pros::delay(5);

  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();
}

///
// Interference example
///
void tug(int attempts) {
  for (int i = 0; i < attempts - 1; i++) {
    // Attempt to drive backward
    printf("i - %i", i);
    chassis.pid_drive_set(-12_in, 127);
    chassis.pid_wait();

    // If failsafed...
    if (chassis.interfered) {
      chassis.drive_sensor_reset();
      chassis.pid_drive_set(-2_in, 20);
      pros::delay(1000);
    }
    // If the robot successfully drove back, return
    else {
      return;
    }
  }
}

// If there is no interference, the robot will drive forward and turn 90 degrees.
// If interfered, the robot will drive forward and then attempt to drive backward.
void interfered_example() {
  chassis.pid_drive_set(24_in, DRIVE_SPEED, true);
  chassis.pid_wait();

  if (chassis.interfered) {
    tug(3);
    return;
  }

  chassis.pid_turn_set(90_deg, TURN_SPEED);
  chassis.pid_wait();
}

///
// Odom Drive PID
///
void odom_drive_example() {
  sixbar.set_brake_mode(MOTOR_BRAKE_HOLD);
  sixbar1.set_brake_mode(MOTOR_BRAKE_HOLD); 

  chassis.pid_drive_set(9_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(88_deg, TURN_SPEED);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);

  chassis.pid_drive_set(19_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(250);

  chassis.pid_drive_set(-3.2_in, DRIVE_SPEED);
  chassis.pid_wait();
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  // back off allaince goal and go to the loader for a stack
  chassis.pid_drive_set(-6_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(49_deg, TURN_SPEED);
  chassis.pid_wait();
  
  chassis.pid_drive_set(29_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(132_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(59_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(183_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(12_in, DRIVE_SPEED);
  chassis.pid_wait();

  claw.set(false);
  pros::delay(500);

  // score first stack from loader in allaince goal
  chassis.pid_drive_set(-16_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(550);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_turn_set(270_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(38_in, DRIVE_SPEED);
  chassis.pid_wait();
  pros::delay(250);
  chassis.pid_drive_set(3_in, 50);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(550);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  // back off of the goal get second stack from loader
  chassis.pid_drive_set(-39_in, DRIVE_SPEED);
  chassis.pid_wait();

  chassis.pid_turn_set(178_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(20_in, DRIVE_SPEED);
  chassis.pid_wait();

  claw.set(false);
  pros::delay(500);

  // score second stack from loader in allaince goal
  chassis.pid_drive_set(-18_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(700);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_turn_set(270_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(46_in, 90);
  chassis.pid_wait();
  pros::delay(250);

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(400);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  // back off of the goal get third stack from loader
  chassis.pid_drive_set(-42_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_turn_set(178_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(20_in, DRIVE_SPEED);
  chassis.pid_wait();

  claw.set(false);
  pros::delay(500);

  // score third stack from loader in allaince goal
  chassis.pid_drive_set(-16_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(950);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_turn_set(270_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(46_in, 90);
  chassis.pid_wait();
  pros::delay(250);

  chassis.pid_drive_set(42_in, 50);
  chassis.pid_wait();
  pros::delay(250);

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(200);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  // back off of the goal get fourth stack from loader
  chassis.pid_drive_set(-42_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(600);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_turn_set(178_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(21_in, DRIVE_SPEED);
  chassis.pid_wait();

  claw.set(false);
  pros::delay(500);

  // score fourth stack from loader in allaince goal
  chassis.pid_drive_set(-20_in, DRIVE_SPEED);
  chassis.pid_wait();

  sixbar.move(-127);
  sixbar1.move(-127);
  pros::delay(1250);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_turn_set(270_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(46_in, 90);
  chassis.pid_wait();
  pros::delay(250);

  chassis.pid_drive_set(42_in, 50);
  chassis.pid_wait();
  pros::delay(250);

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(325);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  claw.set(true);
  pros::delay(500);

  // // back off of the goal get fifth stack from loader
  // chassis.pid_drive_set(-42_in, DRIVE_SPEED);
  // chassis.pid_wait();

  // sixbar.move(127);
  // sixbar1.move(127);
  // pros::delay(700);
  // sixbar.move(0);
  // sixbar1.move(0);
  // pros::delay(50);

  // chassis.pid_turn_set(178_deg, TURN_SPEED);
  // chassis.pid_wait();

  // chassis.pid_drive_set(21_in, DRIVE_SPEED);
  // chassis.pid_wait();

  // claw.set(false);
  // pros::delay(250);

  // // score fifth stack from loader in allaince goal
  // chassis.pid_drive_set(-23_in, DRIVE_SPEED);
  // chassis.pid_wait();

  // sixbar.move(-127);
  // sixbar1.move(-127);
  // pros::delay(1500);
  // sixbar.move(0);
  // sixbar1.move(0);
  // pros::delay(50);

  // chassis.pid_turn_set(270_deg, TURN_SPEED);
  // chassis.pid_wait();

  // chassis.pid_drive_set(32_in, 50);
  // chassis.pid_wait();
  // pros::delay(250);

  // chassis.pid_drive_set(6_in, 25);
  // chassis.pid_wait();
  // pros::delay(250);

  // chassis.pid_turn_set(275_deg, TURN_SPEED);
  // chassis.pid_wait();

  // sixbar.move(-127);
  // sixbar1.move(-127);
  // pros::delay(100);
  // sixbar.move(0);
  // sixbar1.move(0);
  // pros::delay(50);

  // sixbar.move(127);
  // sixbar1.move(127);
  // pros::delay(200);
  // sixbar.move(0);
  // sixbar1.move(0);
  // pros::delay(50);

  // claw.set(true);
  // pros::delay(500); // removed the part of adding fifth stack because it was not worth the risk of losing points, being inconsistant, and taking too long to score, being outside of the 60 seconds

  //back off to change toggle
  chassis.pid_drive_set(-12_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  sixbar.move(127);
  sixbar1.move(127);
  pros::delay(900);
  sixbar.move(0);
  sixbar1.move(0);
  pros::delay(50);

  chassis.pid_turn_set(45_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-21_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(76_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-25_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(83_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(-6_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();

  chassis.pid_turn_set(92_deg, TURN_SPEED);
  chassis.pid_wait();

  intake.move(-80);
  intake1.move(-80);
  pros::delay(750);
  intake.move(0);
  intake1.move(0);
  pros::delay(5);

  // back off toggle and turn to center goal to park
  chassis.pid_turn_set(0_deg, TURN_SPEED);
  chassis.pid_wait();

  chassis.pid_drive_set(60_in, DRIVE_SPEED);
  chassis.pid_wait_quick_chain();
}

///
// Odom Pure Pursuit
///
void odom_pure_pursuit_example() {
  // Drive to 0, 30 and pass through 6, 10 and 0, 20 on the way, with slew
  chassis.pid_odom_set({{{6_in, 10_in}, fwd, DRIVE_SPEED},
                        {{0_in, 20_in}, fwd, DRIVE_SPEED},
                        {{0_in, 30_in}, fwd, DRIVE_SPEED}},
                       true);
  chassis.pid_wait();

  // Drive to 0, 0 backwards
  chassis.pid_odom_set({{0_in, 0_in}, rev, DRIVE_SPEED},
                       true);
  chassis.pid_wait();
}

///
// Odom Pure Pursuit Wait Until
///
void odom_pure_pursuit_wait_until_example() {
  chassis.pid_odom_set({{{0_in, 24_in}, fwd, DRIVE_SPEED},
                        {{12_in, 24_in}, fwd, DRIVE_SPEED},
                        {{24_in, 24_in}, fwd, DRIVE_SPEED}},
                       true);
  chassis.pid_wait_until_index(1);  // Waits until the robot passes 12, 24
  // Intake.move(127);  // Set your intake to start moving once it passes through the second point in the index
  chassis.pid_wait();
  // Intake.move(0);  // Turn the intake off
}

///
// Odom Boomerang
///
void odom_boomerang_example() {
  chassis.pid_odom_set({{0_in, 24_in, 45_deg}, fwd, DRIVE_SPEED},
                       true);
  chassis.pid_wait();

  chassis.pid_odom_set({{0_in, 0_in, 0_deg}, rev, DRIVE_SPEED},
                       true);
  chassis.pid_wait();
}

///
// Odom Boomerang Injected Pure Pursuit
///
void odom_boomerang_injected_pure_pursuit_example() {
  chassis.pid_odom_set({{{0_in, 24_in, 45_deg}, fwd, DRIVE_SPEED},
                        {{12_in, 24_in}, fwd, DRIVE_SPEED},
                        {{24_in, 24_in}, fwd, DRIVE_SPEED}},
                       true);
  chassis.pid_wait();

  chassis.pid_odom_set({{0_in, 0_in, 0_deg}, rev, DRIVE_SPEED},
                       true);
  chassis.pid_wait();
}

///
// Calculate the offsets of your tracking wheels
///
void measure_offsets() {
  // Number of times to test
  int iterations = 10;

  // Our final offsets
  double l_offset = 0.0, r_offset = 0.0, b_offset = 0.0, f_offset = 0.0;

  // Reset all trackers if they exist
  if (chassis.odom_tracker_left != nullptr) chassis.odom_tracker_left->reset();
  if (chassis.odom_tracker_right != nullptr) chassis.odom_tracker_right->reset();
  if (chassis.odom_tracker_back != nullptr) chassis.odom_tracker_back->reset();
  if (chassis.odom_tracker_front != nullptr) chassis.odom_tracker_front->reset();
  
  for (int i = 0; i < iterations; i++) {
    // Reset pid targets and get ready for running an auton
    chassis.pid_targets_reset();
    chassis.drive_imu_reset();
    chassis.drive_sensor_reset();
    chassis.drive_brake_set(MOTOR_BRAKE_HOLD);
    chassis.odom_xyt_set(0_in, 0_in, 0_deg);
    double imu_start = chassis.odom_theta_get();
    double target = i % 2 == 0 ? 90 : 270;  // Switch the turn target every run from 270 to 90

    // Turn to target at half power
    chassis.pid_turn_set(target, 63, ez::raw);
    chassis.pid_wait();
    pros::delay(250);

    // Calculate delta in angle
    double t_delta = util::to_rad(fabs(util::wrap_angle(chassis.odom_theta_get() - imu_start)));

    // Calculate delta in sensor values that exist
    double l_delta = chassis.odom_tracker_left != nullptr ? chassis.odom_tracker_left->get() : 0.0;
    double r_delta = chassis.odom_tracker_right != nullptr ? chassis.odom_tracker_right->get() : 0.0;
    double b_delta = chassis.odom_tracker_back != nullptr ? chassis.odom_tracker_back->get() : 0.0;
    double f_delta = chassis.odom_tracker_front != nullptr ? chassis.odom_tracker_front->get() : 0.0;

    // Calculate the radius that the robot traveled
    l_offset += l_delta / t_delta;
    r_offset += r_delta / t_delta;
    b_offset += b_delta / t_delta;
    f_offset += f_delta / t_delta;
  }

  // Average all offsets
  l_offset /= iterations;
  r_offset /= iterations;
  b_offset /= iterations;
  f_offset /= iterations;

  // Set new offsets to trackers that exist
  if (chassis.odom_tracker_left != nullptr) chassis.odom_tracker_left->distance_to_center_set(l_offset);
  if (chassis.odom_tracker_right != nullptr) chassis.odom_tracker_right->distance_to_center_set(r_offset);
  if (chassis.odom_tracker_back != nullptr) chassis.odom_tracker_back->distance_to_center_set(b_offset);
  if (chassis.odom_tracker_front != nullptr) chassis.odom_tracker_front->distance_to_center_set(f_offset);
}

// . . .
// Make your own autonomous functions here!
// . . .
