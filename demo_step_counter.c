//------------------------------------------------------------------------------
/* demo_step_counter.c
 * Description: Lists the step of the course on demo day
 * Created on:      4/22/2024 Code Copmoser Version 12.5.0.00007
 * Last updated:    4/27/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"
//------------------------------------------------------------------------------
// Description: Updates demo day display for "Arrived 0X"
//------------------------------------------------------------------------------
void demo_day_step(void)
{
    switch(course_step_counter)
    {
    case ZERO:
        strcpy(display_line[ZERO], "ARRIVED 00");
        strcpy(display_line[ONE], "SEAN      ");
        strcpy(display_line[TWO], "HANKINS   ");
        strcpy(display_line[THREE], "          ");
        display_changed = TRUE;

        break;

    case ONE:
        strcpy(display_line[ZERO], "ARRIVED 01");
        display_changed = TRUE;
        break;

    case TWO:
        strcpy(display_line[ZERO], "ARRIVED 02");
        display_changed = TRUE;
        break;

    case THREE:
        strcpy(display_line[ZERO], "ARRIVED 03");
        display_changed = TRUE;
        break;

    case FOUR:
        strcpy(display_line[ZERO], "ARRIVED 04");
        display_changed = TRUE;
        break;

    case FIVE:
        strcpy(display_line[ZERO], "ARRIVED 05");
        display_changed = TRUE;
        break;

    case SIX:
        strcpy(display_line[ZERO], "ARRIVED 06");
        display_changed = TRUE;
        break;

    case SEVEN:
        strcpy(display_line[ZERO], "ARRIVED 07");
        display_changed = TRUE;
        P3OUT |= IOT_LINK_GRN;
        break;

    case EIGHT:
        strcpy(display_line[ZERO], "ARRIVED 08");
        display_changed = TRUE;
        reset_timer = TRUE;
        course_step_counter = NINE;
        break;

    case NINE:
        if(reset_timer == TRUE)
        {
            start_sequence = TRUE;
            real_timer = 0;
            reset_timer = FALSE;
        }

        P2OUT |= IR_LED;
//        movement_timer = ZERO;
        course_step = AUTO_COURSE;
        break;

    case TEN:
        strcpy(display_line[ZERO], " BL START ");
        display_changed = TRUE;
        break;

    case ELEVEN:
        strcpy(display_line[0], "INTERCEPT ");
        display_changed = TRUE;

        break;

    case TWELVE:
        strcpy(display_line[ZERO], " BL  TURN ");
        display_changed = TRUE;

        break;

    case COMPLETED:
        strcpy(display_line[ZERO], "COMPLETED ");
        strcpy(display_line[THREE], "Time:     ");
        display_changed = TRUE;
        break;

    default: break;
    }
}


