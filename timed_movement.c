//------------------------------------------------------------------------------
/* timed_movement.c
 * Description: Functions that allow movement for small amounts of time
 * Created on:      4/5/2024
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "macros.h"
//------------------------------------------------------------------------------
// Description: Function moves the car forward for 2 seconds
//------------------------------------------------------------------------------
void forward_2sec(void)
{
    switch(movement_timer)
    {
    case ZERO: // Ensure motors are off
        Forward_Off();
        Reverse_Off();
        break;

    case TB1_1_SEC: // Turn on motor after 1 sec
        Forward_On();
        break;

    case TB1_3_SEC: // Turn off motor after 2 sec
        Forward_Off();
        command_state_forward = FOUR;
//        command_state = 0;
        break;
    default:
        break;
    }
}

//------------------------------------------------------------------------------
// Description: Function moves the car forward 1 foot
//------------------------------------------------------------------------------
void forward_foot(void)
{
    switch(movement_timer)
    {
    case ZERO: // Ensure motors are off
        Forward_Off();
        Reverse_Off();
        break;

    case TB1_1_SEC: // Turn on motor after 1 sec
        Forward_On();
        break;

    case ONE_FOOT_FORWARD: // Turn off motor after moving 1 foot forward
        Forward_Off();
        command_state_forward = FOUR;
        forward_time = TWO;
        break;

    default:
        break;
    }
}

//------------------------------------------------------------------------------
// Description: Function moves the car backward for 1 second
//------------------------------------------------------------------------------
void reverse_sec(void)
{
    switch(movement_timer)
    {
    case ZERO: // Ensure motors are off
        Forward_Off();
        Reverse_Off();
        break;

    case TB1_1_SEC: // Turn on motor after 1 sec
        reverseMotors();
        break;

    case TB1_2_SEC: // Turn off motor after 1 sec
        Reverse_Off();
        command_state_reverse = FOUR;
        break;

    default:
        break;
    }
}

//------------------------------------------------------------------------------
// Description: Function turns the front of the car left by 45 degrees
//------------------------------------------------------------------------------
void left_45(void)
{
    switch(movement_timer)
    {
    case ZERO: // Ensure motors are off
        Forward_Off();
        Reverse_Off();
        break;

    case TB1_1_SEC: // Turn on motor after 1 sec
        clockwiseOn();
        break;

    case DEGREES_45_TIME: // Turn off motor after 2 sec
        Forward_Off();
        Reverse_Off();
        command_state_left = FOUR;
        break;

    default:
        break;
    }
}

//------------------------------------------------------------------------------
// Description: Function turns the front of the car left by 45 degrees
//------------------------------------------------------------------------------
void left_90(void)
{
    switch(movement_timer)
    {
    case ZERO: // Ensure motors are off
        Forward_Off();
        Reverse_Off();
        break;

    case TB1_1_SEC: // Turn on motor after 1 sec
        clockwiseOn();
        break;

    case DEGREES_90_TIME: // Turn off motor after 2 sec
        Forward_Off();
        Reverse_Off();
        command_state_left = FOUR;
        angle_left = DEGREES_45;
        break;

    default:
        break;
    }
}

//------------------------------------------------------------------------------
// Description: Function turns the car right by 45 degrees
//------------------------------------------------------------------------------
void right_45(void)
{
    switch(movement_timer)
    {
    case ZERO: // Ensure motors are off
        Forward_Off();
        Reverse_Off();
        break;

    case TB1_1_SEC: // Turn on motor after 1 sec
        c_clockwiseOn();
        break;

    case DEGREES_45_TIME: // Turn off motor after 45 degree turn
        Forward_Off();
        Reverse_Off();
        command_state_right = FOUR;
        break;

    default:
        break;
    }
}

//------------------------------------------------------------------------------
// Description: Function turns the car right by 90 degrees
//------------------------------------------------------------------------------
void right_90(void)
{
    switch(movement_timer)
    {
    case ZERO: // Ensure motors are off
        Forward_Off();
        Reverse_Off();
        break;

    case TB1_1_SEC: // Turn on motor after 1 sec
        c_clockwiseOn();
        break;

    case DEGREES_90_TIME: // Turn off motor after 90 degree turn
        Forward_Off();
        Reverse_Off();
        command_state_right = FOUR;
        angle_right = DEGREES_45;
        break;

    default:
        break;
    }
}
