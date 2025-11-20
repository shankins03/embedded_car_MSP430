//------------------------------------------------------------------------------
/* initialize_timers.c
 * Description: initializes B0, B1, B3 and interrupts in timers.c
 * Created on:      4/11/2024 Code Composer Version 12.6.0.00008
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"
#include "timers.h"

//------------------------------------------------------------------------------
// Description: Calls initialization functions of timers B0, B1, and B3
//------------------------------------------------------------------------------
void Init_Timers(void)
{
    Init_Timer_B0();
    Init_Timer_B1();
    Init_Timer_B3();
    Init_Serial_UCA0(0); // Initialize Serial Port for USB
    Init_Serial_UCA1(0);
}

//------------------------------------------------------------------------------
// Description: Timer B0 inititalization sets up both B0_0, B0_1-B0_2 and overflow
//------------------------------------------------------------------------------
void Init_Timer_B0(void)
{
    TB0CTL = TBSSEL__SMCLK; // SMCLK source
    TB0CTL |= TBCLR; // Resets TB0R, clock divider, count direction
    TB0CTL |= MC__CONTINOUS; // Continuous up
    TB0CTL |= ID__8; // Divide clock by 8

    TB0EX0 = TBIDEX__8; // Divide clock by an additional 8


    TB0CCR0 = TB0CCR0_INTERVAL; // CCR0
    TB0CCTL0 |= CCIE; // CCR0 enable interrupt

    TB0CCR1 = TB0CCR1_INTERVAL; // CCR1
    TB0CCTL1 &= ~CCIE; // CCR1 enable interrupt

    TB0CCR2 = TB0CCR2_INTERVAL; // CCR2
    TB0CCTL2 &= ~CCIE; // CCR2 enable interrupt

    TB0CTL |= TBIE; // Enables Overflow Interrupt, Default is off, overflow is used for DAC controls as of 3/6
    TB0CTL &= ~TBIFG; // Clear Overflow Interrupt flag

}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Description: Timer B1 inititalization sets up B1_0
//------------------------------------------------------------------------------
void Init_Timer_B1(void)
{
    TB1CTL = TBSSEL__SMCLK; // SMCLK source
    TB1CTL |= TBCLR; // Resets TB0R, clock divider, count direction
    TB1CTL |= MC__CONTINOUS; // Continuous up
    TB1CTL |= ID__2; // Divide clock by 8

    TB1EX0 = TBIDEX__8; // Divide clock by an additional 8


    TB1CCR0 = TB1CCR0_INTERVAL; // CCR0
    TB1CCTL0 |= CCIE; // CCR0 enable interrupt
//
//    TB1CTL &= ~TBIE; // Enables Overflow Interrupt, Default is off, overflow is used for DAC controls as of 3/6
//    TB1CTL &= ~TBIFG; // Clear Overflow Interrupt flag

}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Description: Timer B3 inititalization for PWM
//------------------------------------------------------------------------------
void Init_Timer_B3(void)
{
    TB3CTL = TBSSEL__SMCLK;
    TB3CTL |= MC__UP;
    TB3CTL |= TBCLR;

    PWM_PERIOD = WHEEL_PERIOD;

    TB3CCTL1 = OUTMOD_7;
    LCD_BACKLITE_DIMING = PERCENT_70;

    TB3CCTL2 = OUTMOD_7;
    RIGHT_FORWARD_SPEED = WHEEL_OFF;

    TB3CCTL3 = OUTMOD_7;
    RIGHT_REVERSE_SPEED = WHEEL_OFF;

    TB3CCTL4 = OUTMOD_7;
    LEFT_FORWARD_SPEED = WHEEL_OFF;

    TB3CCTL5 = OUTMOD_7;
    LEFT_REVERSE_SPEED = WHEEL_OFF;
}
//------------------------------------------------------------------------------

