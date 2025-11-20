//------------------------------------------------------------------------------
/* left_turn_timer.c
 * Description: Follows the Proj 7 circle until told to stop
 * Created on:      3/6/2024
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"
//------------------------------------------------------------------------------
// Description: Turns left until timer reaches value of 625 ms
//------------------------------------------------------------------------------
void turn_left_time(void)
{
    if(quick_check_timer > ONE_TWENTY_FIVE)
    {
        Reverse_Off();
        Forward_Off();
        real_timer = 0;
        course_step = FOLLOW_LINE;
    }
    else {
        RIGHT_REVERSE_SPEED = SLOW;
    }
}
