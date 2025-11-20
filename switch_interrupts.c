//------------------------------------------------------------------------------
/* switch_interrupts.c
 * Description: contains the interrupts for SW1 and SW2
 * Created on:      2/21/2024
 * Last updated:    4/x/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"
#include "timers.h"
//------------------------------------------------------------------------------
// Description: SW1 Interrupt
//------------------------------------------------------------------------------
#pragma vector=PORT4_VECTOR
__interrupt void switch1_interrupt(void)
{
    // Switch 1
    if ((P4IFG & SW1) && (SW1_ready)) //
    {

        SW1_ready = NOT_READY; // sets to 0

        P4IFG &= ~SW1;  // P4.1 SW1 cleared
        P4IE &= ~SW1;    // P4.1 SW1 interrupt

        SW1_position = PRESSED;

        if(SW1_presses++ == TWO) {
            transmit_it = TRUE;
        }
        else {
            print_BCD_display = TRUE;
            begin_BCD = TRUE;
            display_changed = TRUE;
        }

        quick_check_timer = 0;

        TB0CCR1 = TB0R + TB0CCR1_INTERVAL;
        TB0CCTL1 |= CCIE; // CCR1 enable interrupt
    }
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Description: SW2 Interrupt
//------------------------------------------------------------------------------
#pragma vector=PORT2_VECTOR
__interrupt void switch2_interrupt(void)
{
    // Switch 2
    if ((P2IFG & SW2) && (SW2_ready))
    {
        SW2_ready = NOT_READY;

        P2IFG &= ~SW2;  // P4.1 SW1 cleared
        P2IE &= ~SW2;    // P4.1 SW1 interrupt

        SW2_position = PRESSED;
//        start_sequence = FALSE;

        calibration_step++;

        if(calibration_step == TWO)
        {
            B_left_calibration = ADC_Left_Detect;
            B_right_calibration = ADC_Right_Detect;
            calibration_step = 0;

            HEXtoBCD(B_left_calibration);
            adc_line(TWO, ONE);
            HEXtoBCD(B_right_calibration);
            adc_line(TWO, SIX);
        }
        else
        {
            W_left_calibration = ADC_Left_Detect;
            W_right_calibration = ADC_Right_Detect;

            HEXtoBCD(W_left_calibration);
            adc_line(ONE, ONE);
            HEXtoBCD(W_right_calibration);
            adc_line(ONE, SIX);
            display_changed = TRUE;

        }

        TB0CCR2 = TB0R + TB0CCR2_INTERVAL;
        TB0CCTL2 |= CCIE;
    }
}
//------------------------------------------------------------------------------
