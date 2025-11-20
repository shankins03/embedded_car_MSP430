//------------------------------------------------------------------------------
/* follow.c
 * Description: Follows a black line based on IR detector values
 * Created on:      3/6/2024 Code Composer Version 12.5.0.00007
 * Last updated:    4/27/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "macros.h"

//------------------------------------------------------------------------------
// Description: Follows the black line based off left and right IR detector values
// EXPECTS IR EMITTER TO BE ON
//------------------------------------------------------------------------------
void followLine(void)
{

    if( (ADC_Right_Detect > (W_right_calibration + ADJUST_BY_10))
            && (ADC_Left_Detect > (W_left_calibration + ADJUST_BY_10)))
    {
        LEFT_REVERSE_SPEED = WHEEL_OFF;
        RIGHT_REVERSE_SPEED = WHEEL_OFF;

        LEFT_FORWARD_SPEED = SLOW1;
        RIGHT_FORWARD_SPEED = SLOW1;
    }

    else if ((ADC_Left_Detect < (W_left_calibration + ADJUST_BY_125))
            && (ADC_Right_Detect > (B_right_calibration - ADJUST_500)))
    {
        LEFT_FORWARD_SPEED = WHEEL_OFF;
        RIGHT_FORWARD_SPEED = WHEEL_OFF;
        RIGHT_REVERSE_SPEED = WHEEL_OFF;

//        LEFT_REVERSE_SPEED = SLOW1_RIGHT;
//        RIGHT_FORWARD_SPEED = SLOW1;
        LEFT_REVERSE_SPEED = SLOW1;
    }

    else if ((( ADC_Right_Detect < (W_right_calibration + ADJUST_BY_45) ))
            || ( (ADC_Left_Detect > (W_left_calibration + ADJUST_200)) && (ADC_Right_Detect < (W_right_calibration + ADJUST_BY_50))) )
    {
        // Defensive
        RIGHT_FORWARD_SPEED = WHEEL_OFF;
        LEFT_FORWARD_SPEED = WHEEL_OFF;
        LEFT_REVERSE_SPEED = WHEEL_OFF;

        RIGHT_REVERSE_SPEED = SLOW1;
//        LEFT_FORWARD_SPEED = SLOW1_RIGHT;
    }

    else {
        Reverse_Off();
        Forward_Off();
    }
}

