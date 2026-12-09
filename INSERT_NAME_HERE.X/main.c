#include "xc.h"
#include "global_variables.h" //includes all global vaariables defined in the header file with this name
#include "ISR_functions.h" //includes all interrupt service routine function definitions in the header file with this name
#include "driving.h" //all functions related to motion of the robot
#include "pin_config.h" //configure pin settings
#include "state.h" //defines state struct and flag struct and functions to initialize them
#include "AD_Config.h" //configure analog to digital conversions
#include "PWM_config.h"
#include "bucket_servo.h"
#include "LEDs.h"
#include "wait.h"
#include "ball_collection.h"
#include "task_integration.h"

//Oscillator setup
#pragma config FNOSC = FRC //F_osc = 8MHz, F_cy = 4MHz 
#pragma config OSCIOFNC = OFF //makes pin 8 not output the clock so we can use it as input
#pragma config SOSCSRC = DIG //allows us to use pins 9 and 10 as output

int correction = 0;

void stateMachine(){
    switch(state.state_num){
        case 0: //line following
            if (flags.ad_conversions_finished){
                flags.ad_conversions_finished = 0;
                followLine();
            }
            
            if(allQrdsWhite()){//check if the robot ran into a T in the line
                //only look for all white in line following when leaving the lander or re-entering it
                if(state.left_landing_area == 0 || state.all_tasks_finished == 1){
                    state.left_landing_area = 1;
                    driveDistanceBlocking(DIST_AXLE_TO_QRDS + LINE_WIDTH, SLOW_WHEEL_VELOCITY);
                    state.state_num = 2;
                }
            }else if (allQrdsBlack()){ //check if the robot entered the canyon
                resetWheelsState();
                driveDistanceBlocking(10, BASE_WHEEL_VELOCITY); // drive straight a few steps and check if qrds are still black. 
                                            //This prevents false positives when crossing between tiles

                if(allQrdsBlack()){
                    if(state.finished_canyon == 0){
                        state.state_num = 10;
                    } else if (state.all_tasks_finished){
                        driveDistanceBlocking(SATELLITE_BUFFER_DIST, SLOW_WHEEL_VELOCITY); //get away from the line a little
                        resetWheelsState();          // cancel the current forward move
                        state.in_landing_area = 1;
                        setLeftWheelVelocity(-SLOW_WHEEL_VELOCITY);
                        setRightWheelVelocity(SLOW_WHEEL_VELOCITY);
                        state.state_num = 3;
                    }
                }else{
                    initializeLineFollowing();
                    state.state_num = 0;
                }
            }

            //transition to sample collection
            //only if ball hasn't been collected yet
            if (state.collected_sample == 0 && center_qrd_value < WHITE_THRESHOLD && sample_collection_value < PHOTO_DIODE_THRESHOLD){
                blinkLED1(3);
                driveDistanceBlocking(DIST_BEFORE_SAMPLE_COLLECTION, BASE_WHEEL_VELOCITY);
                turn90DegreesBlocking(1);
                setServoAngle(SAMPLE_COLLECT_SERVO_ANGLE);                         //ANGLE NEEDS ADJUSTING FOR BALL PICKUP
                driveDistanceBlocking(DIST_TO_SAMPLE_COLLECTION-20, BASE_WHEEL_VELOCITY);
                driveDistanceBlocking(20, SLOW_WHEEL_VELOCITY);                //needs adjusting for distance to ball dispenser
                waitMsBlocking(1000);
                setServoAngle(50); //increase servo angle to keep ball in 
                waitMsBlocking(200);
                setServoAngle(60);
                waitMsBlocking(200);
                setServoAngle(80);
                resetWheelsState();
                setLeftWheelVelocity(-SLOW_WHEEL_VELOCITY);
                setRightWheelVelocity(-SLOW_WHEEL_VELOCITY);
                state.collected_sample = 1;
                state.state_num = 30;
            }

            if (state.collected_sample == 1 && state.deposited_sample == 0 && center_qrd_value < WHITE_THRESHOLD && left_sharp_value > LEFT_SHARP_DEPOSIT_DIST && right_sharp_value > RIGHT_SHARP_DEPOSIT_DIST){
                blinkLED2(3); //correction value if needed to get to the center of the bin after turning
                depositSample();
                state.deposited_sample = 1;
                state.state_num = 30;  
            }
            break;
            
        case (2): //both wheels are on the line, this state will turn the robot to prepare for line following
            ; //this prevents a compiler error due to a declaration following a label
            int turn_left = -1; //default to left turn
            if (state.turneddirection != -1){ //this means we are returning from ball deposition
                if (state.turneddirection == 1){  //If hit the line and had previously turned left
                    turn_left = -1;
                    state.turneddirection = -1;
                }
                
                else if (state.turneddirection == 0){  //If hit the line and had previously turned left
                    turn_left = 1;
                    state.turneddirection = -1;
                }
                
            //if we are exiting the canyon
            }else if (state.exiting_canyon == 1){
               if (right_sharp_value < 2 * left_sharp_value){
                    turn_left = 1;
                    state.exiting_canyon = 0;
                }
            }
                        
            setLeftWheelVelocity(-turn_left * SLOW_WHEEL_VELOCITY);
            setRightWheelVelocity(turn_left * SLOW_WHEEL_VELOCITY);
            state.state_num = 3;
            break;
            
        case 3: 
            if(onLine()){
                if (state.in_landing_area){
                    driveDistanceBlocking(DIST_TO_SATELLITE + SATELLITE_BUFFER_DIST, SLOW_WHEEL_VELOCITY);
                    setServoAngle(MIN_SATELLITE_ANGLE);
                    waitMsBlocking(200);
                    state.state_num = 24;
                }else{
                    resetWheelsState();
                    initializeLineFollowing();
                    if (state.deposited_sample && state.finished_canyon){
                        state.all_tasks_finished = 1;
                    }
                    state.state_num = 0;
                }
            }
            break;
            
        case 10: //Canyon Forward
            
            if(state.num_canyon_tiles_finished >= 4){
                state.state_num = 11;//exit canyon
                
            }else{
                driveDistanceBlocking(TILE_WIDTH, CANYON_WHEEL_VELOCITY);
                
                char wall_detected = 0;
                while (wall_detected == 0){ //wait until a wall is detected
                    //right detects a wall, left doesnt
                    if (right_sharp_value > RIGHT_SHARP_THRESH_DIST && left_sharp_value < LEFT_SHARP_THRESH_DIST){
                        turn90DegreesBlocking(0);
                        wall_detected = 1;

                    //right doesnt detect a wall, left does
                    } else if (right_sharp_value < RIGHT_SHARP_THRESH_DIST && left_sharp_value > LEFT_SHARP_THRESH_DIST){
                        turn90DegreesBlocking(1);
                        wall_detected = 1;
                        
                    } else if (right_sharp_value > RIGHT_SHARP_THRESH_DIST && left_sharp_value > LEFT_SHARP_THRESH_DIST)  {
                        wall_detected = 1;

                    } 
                }
                
                state.num_canyon_tiles_finished++;
                 
            }
            break;
            
        case 11: //exit canyon
            if (right_sharp_value < RIGHT_SHARP_MIN_DIST && left_sharp_value < LEFT_SHARP_MIN_DIST){
                //no wall detected, do nothing
                setLeftWheelVelocity(SLOW_WHEEL_VELOCITY);
                setRightWheelVelocity(SLOW_WHEEL_VELOCITY);

            } else {
                //right detects a wall, left doesnt
                if (right_sharp_value > RIGHT_SHARP_MIN_DIST ){
                    setLeftWheelVelocity(SLOW_WHEEL_VELOCITY);
                    setRightWheelVelocity(SLOW_WHEEL_VELOCITY+80);

                //right doesnt detect a wall, left does
                } else if (left_sharp_value > LEFT_SHARP_MIN_DIST){
                    setLeftWheelVelocity(SLOW_WHEEL_VELOCITY+80);
                    setRightWheelVelocity(SLOW_WHEEL_VELOCITY);
                }    
            }
            
            if (twoQrdsWhite()){
                waitMsBlocking(20);
                setLeftWheelVelocity(SLOW_WHEEL_VELOCITY);
                setRightWheelVelocity(SLOW_WHEEL_VELOCITY);
                state.finished_canyon = 1;
                state.exiting_canyon = 1;
                state.state_num = 30;
            }
            
            break;
            
        case 24: //Landing Zone
            ;
            static int best_servo_angle = 0;
            static int highest_sensor_value = 0;
            static float servo_angle = 45;
            
            if (servo_angle < MAX_SERVO_ANGLE){
                                
                setServoAngle((int)servo_angle);
                waitMsBlocking(40);
                
                if(satellite_sensor_value > highest_sensor_value){
                    if (satellite_sensor_value > 3900){
                        led_2_state = 1;
                    }
                    highest_sensor_value = satellite_sensor_value;
                    best_servo_angle = servo_angle;
                }
                
                servo_angle = servo_angle + 1;
                
                
            } else{
                
                setServoAngle(best_servo_angle+((MAX_SERVO_ANGLE-best_servo_angle)*.2));
                waitMsBlocking(500); //allow servo time to reach best_servo_angle
                laser_state = 1;
                state.state_num = 25;
            }
            break;
            
        case 25: //Laser State
            //Do nothing
            break;
            
        case 30: // BACK TO LINE FOLLOWING FROM PERDENDICULAR
            if (twoQrdsWhite()){
                driveDistanceBlocking(DIST_AXLE_TO_QRDS+25, SLOW_WHEEL_VELOCITY);
                state.state_num = 2;
                blinkLED2(3);
            }
            break;
        
        default:
            break;
    }
}

int main(void) {
    //configure setup
    configurePins();
    configureAD();
    configurePWM();
    
    T1CONbits.TON = 1;
    T1CONbits.TCS = 0;
    T1CONbits.TCKPS = 0;
    TMR1 = 0;
    
    setServoAngle(40);
    
    //initialize a struct to hold the states of each custom flag
    flags = initializeFlags();
    
    //initialize a struct to hold the variables that define the state of the robot
    state = initializeState();
    
//    state.state_num = 0;
//    state.finished_canyon = 1;
//    state.all_tasks_finished = 1;
//    state.collected_sample = 1;
//    state.deposited_sample = 1;
//    state.in_landing_area = 0;
    
    initializeLineFollowing();
    
    while(1){ 
        if (state.state_num != 0){
           updateWheelVelocity();
        }
        stateMachine();
        
        if (right_sharp_value < 2 * left_sharp_value){
            led_1_state = 1;
            led_2_state = 0;
        } else {
            led_1_state = 0;
            led_2_state = 1;
        }
        
//        
//        if (ball_qrd_value < WHITE_THRESHOLD){
//            led_1_state = 1;
//        } else{
//            led_1_state = 0;
//        }
//        
//        if (left_sharp_value > LEFT_SHARP_THRESH_DIST){
//            led_1_state = 1;
//        } else{
//            led_1_state = 0;
//        }
//        if (right_sharp_value > RIGHT_SHARP_THRESH_DIST){
//            led_2_state = 1;
//        } else{
//            led_2_state = 0;
//        }
        
    }
    return 0;
}


