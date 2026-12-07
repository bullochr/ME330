
// more than once.  
#ifndef BALL_COLLECTION
#define	BALL_COLLECTION

#include <xc.h>

#include "state.h" // include processor files - each processor file is guarded.  

void depositSample(){
    setLeftWheelVelocity(0);
    setRightWheelVelocity(0);
    waitMsBlocking(300);
    if (ball_qrd_value <= BALL_COLOR_THRESHOLD){
        state.ball_white = 1;
        led_2_state = 0;
        led_1_state = 1;
    }
    else if ((ball_qrd_value > BALL_COLOR_THRESHOLD)){
        state.ball_white = 0;
        led_1_state = 0;
        led_2_state = 1;
    }
    if(state.ball_white){
        turn90DegreesBlocking(0);
        state.turneddirection = 0; //note that we have turned LEFT
    }else{
        turn90DegreesBlocking(1);
        state.turneddirection = 1; //note that we have turned RIGHT
    }
    waitMsBlocking(250);
    driveDistanceBlocking(200, BASE_WHEEL_VELOCITY);   //ADJUST TO REACH BIN
    waitMsBlocking(100);
    setServoAngle(MIN_SERVO_ANGLE+10);
    waitMsBlocking(100);
    setServoAngle(MIN_SERVO_ANGLE);
    waitMsBlocking(200);
    setServoAngle(60);
    waitMsBlocking(600);
    setLeftWheelVelocity(-SLOW_WHEEL_VELOCITY);
    setRightWheelVelocity(-SLOW_WHEEL_VELOCITY);
}

#endif	/* XC_HEADER_TEMPLATE_H */

