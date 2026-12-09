
/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef GLOBAL_VARIABLE_DEFINITIONS
#define	GLOBAL_VARIABLE_DEFINITIONS

#include <xc.h> // include processor files - each processor file is guarded.  

//register definitions - inputs
#define left_qrd_value ADC1BUF4
#define right_qrd_value ADC1BUF14 
#define center_qrd_value ADC1BUF13 
#define sample_collection_value ADC1BUF0
#define ball_qrd_value ADC1BUF1
#define satellite_sensor_value ADC1BUF12
#define front_sharp_value ADC1BUF11
#define right_sharp_value ADC1BUF10
#define left_sharp_value ADC1BUF9


//register definitions - outputs
#define left_wheel_PWM_period OC1RS
#define right_wheel_PWM_period OC2RS
#define left_wheel_PWM_state OC1CON1bits.OCM
#define right_wheel_PWM_state OC2CON1bits.OCM
#define left_wheel_dir _LATB8
#define right_wheel_dir _LATB9
#define led_1_state _LATB4
#define led_2_state _LATA4
#define laser_state _LATB7
#define servo_pulse_width OC3R

//Global constants
//const int TILE_WIDTH = 610;
const int TILE_WIDTH = 615;
const float WHEEL_DIAMETER_MM = 89.95; //mm
const int STEPS_PER_REV = 800; //quarter stepping
const float PI = 3.141592;
const float ROBOT_WIDTH_MM = 203.0; //distance from wheel to wheel
const int SERVO_PWM_PERIOD = 10000; //leave this at 10000 to keep pwm at 50hz
const int FRONT_SHARP_THRESH_DIST = 300; // Front SHARP distance. Higher = closer, lower = farther away
const int LEFT_SHARP_THRESH_DIST = 450; // Left SHARP distance threshold. ~1.5 ft
const int RIGHT_SHARP_THRESH_DIST = 700; // RIght SHARP distance threshold. ~1.5 ft

const int RIGHT_SHARP_MIN_DIST = 1300;
const int LEFT_SHARP_MIN_DIST = 2500;

const int LEFT_SHARP_DEPOSIT_DIST = 1000; // Left SHARP distance threshold. ~1.5 ft
const int RIGHT_SHARP_DEPOSIT_DIST = 2000; // RIght SHARP distance threshold. ~1.5 ft

const int FORWARD = 0;
const int BACKWARD = 1;

const float MAX_WHEEL_SPEED = 2000.0;
const float MIN_WHEEL_SPEED = 70.0; //necessary to prevent integer overflow when convtering to period
const int MAX_INTEGRAL_VALUE = 200;

const int BASE_WHEEL_PULSE_WIDTH = 100;
const float CLOCK_FREQUENCY = 4000000.0;
const int PWM_OFF = 0b000;
const int PWM_ON = 0b110;

const int WHITE_THRESHOLD = 1800; //qrd values below this are considered to be on the line 
const int BLACK_THRESHOLD = 2400; //qrd values above this are considered to be off the line 
const int LOOSE_BLACK_THRESHOLD = 2300;
const int LOOSE_WHITE_THRESHOLD = 2300;
const int STRICT_BLACK_THRESHOLD = 2600;
const int STRICT_WHITE_THRESHOLD = 1600;
const int TURNING_BLACK_THRESHOLD = 2000;

const int BALL_COLOR_THRESHOLD = 2500; //still need refining probably, initial guess 2500
const int PHOTO_DIODE_THRESHOLD = 1500;

const int MAX_SERVO_ANGLE = 90;
const int MIN_SATELLITE_ANGLE = 45;
const int MIN_SERVO_ANGLE = 18;

const int DIST_BEFORE_SAMPLE_COLLECTION = 15;
const int SAMPLE_COLLECT_SERVO_ANGLE = 40;
const int DIST_TO_SAMPLE_COLLECTION = 400;
const int DIST_TO_SATELLITE = 25;
const int SATELLITE_BUFFER_DIST = 20;

const int LINE_WIDTH = 25;
const int DIST_AXLE_TO_QRDS = 36; // how far in front of the axle the qrd sensors are
//45 was too far

const int IR_SATELITE_THRESH = 3000; //Bucket servo will stop when this is hit while in landing zone
const int LAND_STEPS_MM = 300; // The distance needed to get into the landing zone

//Line following
const float CANYON_WHEEL_VELOCITY = 900.0;
const float BASE_WHEEL_VELOCITY = 1200.0; //fast
const float SLOW_WHEEL_VELOCITY = 800.0;
const float KP = 1.0; //proportional error coefficient for PID line control
const float KI = 0.0; //integral error coefficient for PID line control
const float KD = 0.5; //derivative error coefficient for PID line control
const float SLOW_DOWN_COEFFICIENT = 0.2; //what portion of correction factor is applied to slow down the robot while turning
                                        //the sharper the robot is turning, the slower it will go
const float RAMP_UP_SPEED = 10; //slope of ramp up function. Higher value is more 
                             //responsive, lower value is less likely to skip steps



#endif	/* XC_HEADER_TEMPLATE_H */

