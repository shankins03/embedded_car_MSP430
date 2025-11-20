//------------------------------------------------------------------------------
/* movement_command.c
 * Description: Switch statements for timed movement
 * Created on:      4/12/2024 Code Composer Version 12.6.0.00008
 * Last updated:    4/12/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "macros.h"

//------------------------------------------------------------------------------
// Description: Runs a received IoT command for forward, reverse, left, or right movement
//------------------------------------------------------------------------------
void movement_Command(void)
{
    switch(command_state_forward)
    {
    case TWO:
        Forward_Off();
        Reverse_Off();
        movement_timer = ZERO;
        command_state_forward = THREE;
        break;
    case THREE:
        if(forward_time == ONE) forward_foot();
        else forward_2sec();
        break;
    case FOUR:
        Forward_Off();
        command_state_forward = ZERO;
        break;
    default:
        break;
    }

    switch(command_state_reverse)
    {
    case TWO:
        Forward_Off();
        Reverse_Off();
        movement_timer = ZERO;
        command_state_reverse = THREE;
        break;
    case THREE:
        reverse_sec();
        break;
    case FOUR:
        Reverse_Off();
        command_state_reverse = ZERO;
        break;
    default:
        break;
    }

    switch(command_state_left)
    {
    case TWO:
        Forward_Off();
        Reverse_Off();
        movement_timer = ZERO;
        command_state_left = THREE;
        break;

    case THREE:
        if(angle_left == DEGREES_90){
            left_90();
        }
        else left_45();
//        left_45();
        break;

    case FOUR:
        Forward_Off();
        Reverse_Off();
        command_state_left = ZERO;
        break;

    default:
        break;
    }

    switch(command_state_right)
    {
    case TWO:
        Forward_Off();
        Reverse_Off();
        movement_timer = 0;
        command_state_right = THREE;
        break;

    case THREE:
        if(angle_right == DEGREES_90) right_90();
        else right_45();
        break;

    case FOUR:
        Reverse_Off();
        Forward_Off();
        command_state_right = 0;
        break;

    default:
        break;
    }

}



