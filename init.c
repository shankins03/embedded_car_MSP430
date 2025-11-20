//------------------------------------------------------------------------------
/* init.c
 * Description: Initializes the display conditions
 * Created on:      1/25/2024 Code Composer Version 12.5.0.00007
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"
//------------------------------------------------------------------------------
// Description: Initializes display conditions
//------------------------------------------------------------------------------
void Init_Conditions(void){
//------------------------------------------------------------------------------

  int i;
  for(i=0;i<ELEVEN;i++){
    display_line[LINE_1][i] = RESET_STATE;
    display_line[LINE_2][i] = RESET_STATE;
    display_line[LINE_3][i] = RESET_STATE;
    display_line[LINE_4][i] = RESET_STATE;
  }
  display_line[LINE_1][TEN] = 0;
  display_line[LINE_2][TEN] = 0;
  display_line[LINE_3][TEN] = 0;
  display_line[LINE_4][TEN] = 0;

  display[ZERO] = &display_line[0][0];
  display[ONE] = &display_line[1][0];
  display[TWO] = &display_line[2][0];
  display[THREE] = &display_line[3][0];
  update_display = 0;


// Interrupts are disabled by default, enable them.
  _enable_interrupts();
//------------------------------------------------------------------------------
}
