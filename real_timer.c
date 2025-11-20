//------------------------------------------------------------------------------
/* real_timer.c
 * Description: reads a clock to the second line of the LCD display
 * Created on:      3/7/2024
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"

//------------------------------------------------------------------------------
// Description: Counts up in seconds
//------------------------------------------------------------------------------
void time_display(void)
{
    if (start_sequence)
    {
        HEXtoBCD(real_timer);
        adc_line(FOUR, SIX);
    }

}
//------------------------------------------------------------------------------

