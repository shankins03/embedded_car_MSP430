//------------------------------------------------------------------------------
/* timers.c
 * Description: contains the timers B0, B1, B3 and interrupts
 * Created on:      2/19/2024
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "macros.h"
#include "timers.h"

//------------------------------------------------------------------------------
// Description: Timer 0 B0 Interrupt Service Routine
//------------------------------------------------------------------------------
#pragma vector=TIMER0_B0_VECTOR
__interrupt void Timer0_B0_ISR(void)
{
    TB0CCR0 += TB0CCR0_INTERVAL; // Add offset to TBCCR0

    if (quick_check_timer++ > TB0_3_SEC)
    {
        quick_check_timer = ZERO;
    }
    else if (quick_check_timer == TB0_STARTUP_COM_TIME )
    {
        P3OUT |= IOT_EN;                                // Enables IoT device
        if(command_number < TWENTY) startup_commands();     // Runs IoT startup commands
        else
        {
            strcpy(PC_2_IOT, "AT+PING=\"www.google.com\"\r\n");
            USCI_A0_transmit();
        }
    }

    if (updating_timer++ >= TB0_200MS) // Updates display every 200ms
    {
        update_display= TRUE;
        updating_timer = ZERO;
    }

    TB0CCTL0 &= ~CCIFG; // Turns off ISR flag

    ADCCTL0 |= ADCSC; // Ready to take a new sample
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Description: Timer 0 B1 Interrupt Service Routine
//------------------------------------------------------------------------------
#pragma vector=TIMER0_B1_VECTOR
__interrupt void TIMER0_B1_ISR(void)
{
    switch(__even_in_range(TB0IV, 14))
    {
        case ZERO: break;  // No interrupt
        case TWO:
            P4IFG &= ~SW1;  // P4.1 SW1 cleared

            if (SW1_debounce_count++ >= FOUR)
            {
               SW1_debounce_count = DEBOUNCE_RESTART;
               SW1_ready = READY;
               SW1_position = RELEASED;
               P4IE |= SW1;
               TB0CCTL1 &= ~CCIE;
            }

            break;
        case FOUR:
            P2IFG &= ~SW2;
            if (SW2_debounce_count++ >= FOUR) {
                SW2_debounce_count = DEBOUNCE_RESTART;
                SW2_ready = READY;
                SW2_position = RELEASED;
                P2IE |= SW2;
                TB0CCTL2 &= ~CCIE;
            }

            break;

        case FOURTEEN:    // overflow
            DAC_data = DAC_data - FIFTY; // 2000 ~4V, 4000 ~1.5V
            SAC3DAT = DAC_data;
            if (DAC_data <= DAC_ONE_POINT_FIVE)
            {
                DAC_data = DAC_ONE_POINT_FIVE;
                TB0CTL &= ~TBIE;
            }

            break;
        default: break;
    }
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Description: Timer 1 B0 Interrupt Service Routine
//------------------------------------------------------------------------------
#pragma vector=TIMER1_B0_VECTOR
__interrupt void Timer1_B0_ISR(void)
{

    TB1CCR0 += TB1CCR0_INTERVAL; // Add offset to TBCCR0

    movement_timer++;

    if(movement_timer > TB1_15_SEC) movement_timer = 0;

    auto_course_timer++;

    if(get_to_line++ == TB1_2_SEC) {
        get_to_line = 0;
        real_timer++;
    }

    TB1CCTL0 &= ~CCIFG; // Turns off ISR flag

}
//------------------------------------------------------------------------------


