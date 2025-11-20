//------------------------------------------------------------------------------
/* motors.c
 * Description: Contains functions to run motors
 * Created on:      1/31/2024 Code Composer Version 12.5.0.00007
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "ports.h"
#include "macros.h"
#include "functions.h"

//------------------------------------------------------------------------------
// Description: turns of forward and backward movement
//------------------------------------------------------------------------------
void motorsOff(void)
{
    Forward_Off();
    Reverse_Off();
}

//------------------------------------------------------------------------------
// Description: Makes motor turn on forward movement
//------------------------------------------------------------------------------
void Forward_On(void) {
    RIGHT_REVERSE_SPEED = WHEEL_OFF;
    LEFT_REVERSE_SPEED = WHEEL_OFF;

    RIGHT_FORWARD_SPEED = SLOW_50_LESS;
    LEFT_FORWARD_SPEED = SLOW_50;
}


//------------------------------------------------------------------------------
// Description: Turns off forward movement
//------------------------------------------------------------------------------
void Forward_Off(void){
//    P6OUT &= ~L_REVERSE;
//    P6OUT &= ~R_REVERSE;

//    P6OUT &= ~L_FORWARD;
//    P6OUT &= ~R_FORWARD;

    RIGHT_FORWARD_SPEED = WHEEL_OFF;
    LEFT_FORWARD_SPEED = WHEEL_OFF;
}

//------------------------------------------------------------------------------
// Description: Turns off backwards movement
//------------------------------------------------------------------------------
void Reverse_Off(void){
          RIGHT_REVERSE_SPEED = WHEEL_OFF;
          LEFT_REVERSE_SPEED = WHEEL_OFF;

//        P6OUT &= ~L_REVERSE;
//        P6OUT &= ~R_REVERSE;
}

//------------------------------------------------------------------------------
// Description: Makes motor turn on backward movement
//------------------------------------------------------------------------------
void reverseMotors(void) {
//    P6OUT &= ~L_FORWARD;
//    P6OUT &= ~R_FORWARD;

//    P6OUT |= L_REVERSE;
//    P6OUT |= R_REVERSE;

    RIGHT_REVERSE_SPEED = SLOW_50_LESS;
    LEFT_REVERSE_SPEED = SLOW_50;
}

//------------------------------------------------------------------------------
// Description: Makes car turn clockwise
//------------------------------------------------------------------------------
void clockwiseOn(void){
//    P6OUT |= L_FORWARD;
//    P6OUT |= R_REVERSE;
    LEFT_FORWARD_SPEED = SLOW;
    RIGHT_REVERSE_SPEED = SLOW;
}

//------------------------------------------------------------------------------
// Description: Makes car turn counter clockwise
//------------------------------------------------------------------------------
void c_clockwiseOn(void){
//    P6OUT |= R_FORWARD;
//    P6OUT |= L_REVERSE;
    RIGHT_FORWARD_SPEED = SLOW;
    LEFT_REVERSE_SPEED = SLOW;

}
