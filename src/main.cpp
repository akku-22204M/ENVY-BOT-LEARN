

#include "main.h"
#include "fmt/format.h"
#include "lemlib/api.hpp"
#include "lemlib/chassis/chassis.hpp"
#include "liblvgl/llemu.hpp"
#include "pros/llemu.hpp"
#include "pros/motors.h"
#include "pros/motors.hpp"
#include <cstdint>
#include <cstdio>
pros::MotorGroup left_motor({-10, -9, -8}, pros::MotorGearset::blue);
pros::MotorGroup right_motor({1, 2, 3}, pros::MotorGearset::blue);
lemlib::Drivetrain DT(&left_motor, &right_motor, 11, 3, 450, 0);
pros::Rotation vertRotation1(-5);
pros::Imu imu1(6);
// pros::Imu imu2(2);
lemlib::TrackingWheel vertT1(&vertRotation1, 1.625, 0.0, 1);
lemlib::OdomSensors sensors(&vertT1, nullptr, nullptr, nullptr, &imu1);
lemlib::ControllerSettings lateral_controller(5,
                                              0, 
                                              5.5, 
                                              3, 
                                              0.5, 
                                              100, 
                                              1.5, 
                                              200,
                                              20);
lemlib::ControllerSettings angular_controller(3.5, 
                                              0, 
                                              19, 
                                              300,
                                              0.5, 
                                              300, 
                                              1,
                                              1000, 
                                              20);
lemlib::Chassis chassis(DT, lateral_controller, angular_controller, sensors);


// pros::Task avgTask([] {
//   while (true) {
//     imu1.set_heading((imu1.get_heading() + imu2.get_heading()) / 2);
//     pros::delay(2);
//   }

// 3.6
// pros::Imu imu2(99);
// pros::Imu imuAVG(99);

// kp=12
// kd=24

// runs first at start of the code
//  Doesn't move motors if connected to match contoller
void initialize() { chassis.calibrate(); 
pros::lcd::initialize();
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
  chassis.setPose(0, 0, 0);
  chassis.moveToPoint(36, 72, 10000);
  chassis.turnToHeading(180, 100000);
  chassis.moveToPoint(72, 36, 10000);
  // chassis.turnToHeading(90, 100000);
  // chassis.setPose(0,0,0);
  while(true) {
    pros::lcd::print(0, "Y: %f", chassis.getPose().y);
    pros::delay(20);
  }
}

void opcontrol() {
  right_motor.move(127);
  pros::Controller controller(pros::E_CONTROLLER_MASTER);

  while (true) {
    int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
    chassis.arcade(leftY, rightX, true, 0.40);
    pros::delay(20);
  }
}