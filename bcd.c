//------------------------------------------------------------------------------
/* bcd.c
 * Description: contains print BCD to display and hex to BCD conversion function
 * Created on:      4/11/2024 Code Composer Version 12.6.0.00008
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "macros.h"

//------------------------------------------------------------------------------
// Description: displays IR detector and thumbwheel values
//------------------------------------------------------------------------------
void displayBCD(void)
{
    HEXtoBCD(ADC_Left_Detect);  // Left ADC detector value
    adc_line(THREE, FIVE);
    HEXtoBCD(ADC_Right_Detect); // Right ADC detector value
    adc_line(FOUR, FIVE);
//    HEXtoBCD(ADC_Thumb);  // Thumb wheel potentiometer value
//    adc_line(4, 5);
//    update_display = TRUE;
    display_changed = TRUE;
}

void print_BCD_menu(void)
{
    strcpy(display_line[ZERO],  "W         ");
    strcpy(display_line[ONE],   "B         ");
    strcpy(display_line[TWO],   "L:        ");
    strcpy(display_line[THREE], "R:        ");
    display_changed = TRUE;
    print_BCD_display = FALSE;
}

//------------------------------------------------------------------------------
// Description: hexidecimal to decimal conversion
//------------------------------------------------------------------------------
void HEXtoBCD(int hex_value)
{
    int value = 0; // reset  value
    int i;
    for(i=0; i < FOUR; i++)
    {
        adc_char[i] = '0';
    }
    while (hex_value > NINE_NINETY_NINE)
    {
        hex_value = hex_value - ONE_THOUSAND;
        value++;
        adc_char[ZERO] = DEFAULT_ADC_READING + value;
    }
    value = 0;  // reset value
    while (hex_value > NINETY_NINE)
    {
        hex_value = hex_value - ONE_HUNDRED;
        value++;
        adc_char[ONE] = DEFAULT_ADC_READING + value;
    }
    value = 0;  // reset value
    while (hex_value > NINE)
    {
        hex_value = hex_value - TEN;
        value++;
        adc_char[TWO] = DEFAULT_ADC_READING + value;
    }
    adc_char[THREE] = DEFAULT_ADC_READING + hex_value;
}


//------------------------------------------------------------------------------
// Description: Take the HEX to BCD in the array adc_char and place it in the desired line of the LCD
// char line => Specifies the line 1-4
// char location => Is the location 0 thru 9 on the line
//------------------------------------------------------------------------------
void adc_line(char line, char location)
{
    int j;
    unsigned int real_line;

    real_line = line - ONE;
    for(j = 0; j < FOUR; j++)
    {
        display_line[real_line][j + location] = adc_char[j];
    }
}



