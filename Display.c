//------------------------------------------------------------------------------
/* Display.c
 * Description: Contains functions for refreshing the LCD display
 * Created on:      1/26/2024 Code Composer Version 12.5.0.00007
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "macros.h"

//------------------------------------------------------------------------------
// Description: Updates the display
//------------------------------------------------------------------------------
void Display_Process(void)
{
  if(update_display){
    update_display = 0;
    if(display_changed){
      display_changed = 0;
      Display_Update(0,0,0,0);
    }
  }
}
