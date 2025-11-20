//------------------------------------------------------------------------------
/* ip_address.c
 * Description: Prints the IP Address to first/second and 'NCSU' to third/fourth lines of LCD
 * Created on:      4/12/2024 Code Composer Version 12.6.0.00008
 * Last updated:    4/12/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"

//------------------------------------------------------------------------------
// Description: Prints IP (dynamic) and Network (static) on display
//------------------------------------------------------------------------------
void print_IP_Address(void)
{
    // Print IP address to screen
    if(start_IP == TRUE)
    {
        for(thru_Array = ZERO; thru_Array < TEN; thru_Array++ )
        {
            display_line[ZERO][thru_Array] = ip_address[thru_Array];
        }

        for(thru_Array = ZERO; thru_Array < FOUR; thru_Array++ )
        {
            display_line[ONE][thru_Array] = ip_address[thru_Array + TEN];
        }

        strcpy(display_line[LINE_3], "   NCSU   ");    // Network 'NCSU' is static on third line
        strcpy(display_line[LINE_4], "          ");  // Clears LCD bottom line
        display_changed = TRUE;
        start_IP = FALSE;
    }
}
