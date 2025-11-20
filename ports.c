//------------------------------------------------------------------------------
/* ports.c
 * Description: Contains functions for initializing each port in the system
 * Created on:      1/25/2024 Code Composer Version 12.5.0.00007
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "ports.h"
#include "macros.h"
#include "functions.h"

//------------------------------------------------------------------------------
// Description: Provides function calls to initialize each port's pins
//  Init_Port1() - Configures port 1 pins
//  Init_Port2() - Configures port 2 pins
//  Init_Port3(speed) - Configures port 3 pins
//  Init_Port4() - Configures port 4 pins
//  Init_Port5() - Configures port 5 pins
//  Init_Port6() - Configures port 6 pins
//------------------------------------------------------------------------------
void Init_Ports(void)
{
    Init_Port1();
    Init_Port2();
//    Init_Port3(USE_SMCLK);
    Init_Port3(USE_GPIO);
    Init_Port4();
    Init_Port5();
    Init_Port6();
}


//------------------------------------------------------------------------------
// Description: Configures Port 1 pins
//------------------------------------------------------------------------------
void Init_Port1(void){
    /*----------------------------------------------------------------------
     *
     * */
    P1OUT = 0x00;   //P1 set low
    P1DIR = 0x00;   // Set P1 direction to output

    // 1.0 RED LED 0
    P1SEL0 &= ~RED_LED;
    P1SEL1 &= ~RED_LED;
    P1OUT &= ~RED_LED;
    P1DIR &= ~RED_LED;

    // 1.1 A1_SEEED
    P1SELC |= V_A1_SEEED;   // ADC Input for A1_SEEED

    // 1.2 V_DETECT_L
    P1SELC |= V_DETECT_L;   // ADC Input for V_DETECT_L

    // 1.3 V_DETECT_R
    P1SELC |= V_DETECT_R;   // ADC Input for V_DETECT_R

    // 1.4 A4_SEEED
    P1SELC |= V_A4_SEEED;   // ADC Input for V_A4_SEEED

    // 1.5 V_THUMB
    P1SELC |= V_THUMB;      // ADC Input for V_THUMB

    // 1.6 Back Channel UCA0RXD
    P1SEL0 |= UCA0RXD;
    P1SEL1 &= ~UCA0RXD;

    // 1.7 Back Channel UCA0TXD
    P1SEL0 |= UCA0TXD;
    P1SEL1 &= ~UCA0TXD;

    // ---------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Description: Configures Port 2 pins
//------------------------------------------------------------------------------
void Init_Port2(void){
    /*----------------------------------------------------------------------
     *
     * */
    P2OUT = 0x00;   // P2 Set low
    P2DIR = 0x00;   // Set P2 direction to output

    P2SEL0 &= ~SLOW_CLK;    // SLOW_CLK GPIO operation
    P2SEL1 &= ~SLOW_CLK;    // SLOW_CLK GPIO operation
    P2OUT &= ~SLOW_CLK;   // Initial value = Low / Off
    P2DIR |= SLOW_CLK;    // Direction = output

    P2SEL0 &= ~CHECK_BAT;    // CHECK_BAT GPIO operation
    P2SEL1 &= ~CHECK_BAT;   // CHECK_BAT GPIO operation
    P2OUT &= ~CHECK_BAT;    // Initial value = Low / Off
    P2DIR |= CHECK_BAT;     // Direction = output

    P2SEL0 &= ~IR_LED;      // P2_2 GPIO operation
    P2SEL1 &= ~IR_LED;      // P2_2 GPIO operation
    P2OUT &= ~IR_LED;     // Initial Value = Low / Off
    P2DIR |= IR_LED;      // Direction = input

//    P2SEL0 &= ~SW2;         // SW2 Operation
//    P2SEL1 &= ~SW2;         // SW2 Operation
//    P2OUT |= SW2;         // Configure pullup resistor
//    P2DIR &= ~SW2;        // Direction = input
//    P2REN |= SW2;         // Enable pullup resistor

    P2SEL0 &= ~SW2; // SW2 Operation
    P2SEL1 &= ~SW2; // SW2 Operation
    //P2OUT |= SW2; // Configure pullup resistor
    P2DIR &= ~SW2; // Direction = input
    P2REN |= SW2; // Enable pullup resistor
    P2IFG &= ~SW2;
    P2IE |= SW2;
    P2IES |= SW2;
    P2PUD |= SW2;

    P2SEL0 &= ~IOT_RUN_RED; // IOT_RUN_CPU GPIO operation
    P2SEL1 &= ~IOT_RUN_RED; // IOT_RUN_CPU GPIO operation
    P2OUT &= ~IOT_RUN_RED;  // Initial Value = Low / Off
    P2DIR |= IOT_RUN_RED;   // Direction = output

    P2SEL0 &= ~DAC_ENB;     // DAC_ENB GPIO operation
    P2SEL1 &= ~DAC_ENB;     // DAC_ENB GPIO operation
    P2OUT |= DAC_ENB;       // Initial Value = High
    P2DIR |= DAC_ENB;       // Direction = output, 0 = DAC off, 1 = DAC on

    P2SEL0 &= ~LFXOUT;      // LFXOUT Clock operation
    P2SEL1 |= LFXOUT;       // LFXOUT Clock operation

    P2SEL0 &= ~LFXIN;       // LFXIN Clock operation
    P2SEL1 |= LFXIN;       // LFXIN Clock operation

    //----------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Description: Configures Port 3 pins
//------------------------------------------------------------------------------
void Init_Port3(char input) {
    /*----------------------------------------------------------------------
     *
     * */

    P3OUT = 0x00; // P3 set Low
    P3DIR = 0x00; // Set P3 direction to output

    // Pin 3.0 Test Probe
    P3SEL0 &= ~TEST_PROBE;
    P3SEL1 &= ~TEST_PROBE;
    P3OUT &= ~TEST_PROBE;
    P3DIR &= ~TEST_PROBE;

    // Pin 3.1 OA2O
    P3SEL0 &= ~OA2O;
    P3SEL1 &= ~OA2O;
    P3OUT &= ~OA2O;
    P3DIR &= ~OA2O;

    // Pin 3.2 Photodiode Circuit
    P3SEL0 &= ~OA2N;
    P3SEL1 &= ~OA2N;
    P3OUT &= ~OA2N;
    P3DIR &= ~OA2N;

    // Pin 3.3 Photodiode Circuit
    P3SEL0 &= ~OA2P;
    P3SEL1 &= ~OA2P;
    P3OUT &= ~OA2P;
    P3DIR &= ~OA2P;

    // Pin 3.4 SMCLK
    // If-else statement created for HW5
    if(input){
        P3SEL0 |= SMCLK_OUT;
        P3SEL1 &= ~SMCLK_OUT;
        P3OUT &= ~SMCLK_OUT;
        P3DIR |= SMCLK_OUT;
    } else {
        P3SEL0 &= ~SMCLK_OUT;
        P3SEL1 &= ~SMCLK_OUT;
        P3OUT &= ~SMCLK_OUT;
        P3DIR &= ~SMCLK_OUT;
    }


    // Pin 3.5 DAC_CNTL
    P3SEL0 &= ~DAC_CNTL;
    P3SEL1 &= ~DAC_CNTL;
    P3OUT &= ~DAC_CNTL;
    P3DIR &= ~DAC_CNTL;

    // Pin 3.6 IOT_LINK_GRN
    P3SEL0 &= ~IOT_LINK_GRN;
    P3SEL1 &= ~IOT_LINK_GRN;
    P3OUT &= ~IOT_LINK_GRN;
    P3DIR |= IOT_LINK_GRN;

    // Pin 3.7 IOT_EN
    P3SEL0 &= ~IOT_EN;
    P3SEL1 &= ~IOT_EN;
    P3OUT &= ~IOT_EN;
    P3DIR |= IOT_EN;

    // ---------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Description: Configures port 4 pins
//------------------------------------------------------------------------------
void Init_Port4(void) {
    /*----------------------------------------------------------------------
     *
     * */

    P4OUT = 0x00;           // P4 set Low
    P4DIR = 0x00;           // Set P4 direction to output

    P4SEL0 &= ~RESET_LCD;   // RESET_LCD GPIO operation
    P4SEL1 &= ~RESET_LCD;   // RESET_LCD GPIO operation
    P4OUT &= ~RESET_LCD;    // Initial Value = Low / Off
    P4DIR |= RESET_LCD;     // Direction = output

//    P4SEL0 &= ~SW1;         // SW1 GPIO operation
//    P4SEL1 &= ~SW1;         // SW1 GPIO operation
//    P4OUT |= SW1;           // Configure pullup resistor
//    P4DIR &= ~SW1;          // Direction = input
//    P4REN |= SW1;           // Enable pullup resistor

    P4SEL0 &= ~SW1;
    P4SEL1 &= ~SW1;
    //P4OUT |= SW1;
    P4DIR &= ~SW1;
    P4REN |= SW1;
    P4IFG &= ~SW1;
    P4IE |= SW1;
    P4IES |= SW1;
    P4PUD |= SW1;

    P4SEL0 |= UCA1TXD;      // USCI_A1 UART operation
    P4SEL1 &= ~UCA1TXD;     // USCI_A1 UART operation

    P4SEL0 |= UCA1RXD;      // USCI_A1 UART operation
    P4SEL1 &= ~UCA1RXD;     // USCI_A1 UART operation

    P4SEL0 &= ~UCB1_CS_LCD; // UCB1_CS_LCD GPIO operation
    P4SEL1 &= ~UCB1_CS_LCD; // UCB1_CS_LCD GPIO operation
    P4OUT |= UCB1_CS_LCD;   // Set SPI_CS_LCD Off [High]
    P4DIR |= UCB1_CS_LCD;   // Set SPI_CS_LCD direction to output

    P4SEL0 |= UCB1CLK;      // UCB1CLK SPI BUS operation
    P4SEL1 &= ~UCB1CLK;     // UCB1CLK SPI BUS operation

    P4SEL0 |= UCB1SIMO;     // UCB1SIMO SPI BUS operation
    P4SEL1 &= ~UCB1SIMO;    // UCB1SIMO SPI BUS operation

    P4SEL0 |= UCB1SOMI;     // UCB1SOMI SPI BUS operation
    P4SEL1 &= ~UCB1SOMI;    // UCB1SOMI SPI BUS operation
    // ---------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Description: Configures port 5 pins
//------------------------------------------------------------------------------
void Init_Port5(void){
    /*----------------------------------------------------------------------
     *
     * */

    P5OUT = 0x00; // P5 set Low
    P5DIR = 0x00; // Set P5 direction to output

    // Port 5.1 V_BAT
    P5SELC |= V_BAT;

    // Port 5.0 V_5_0
    P5SELC |= V_5_0;

    // Port 5.2 V_DAC
    P5SELC |= V_DAC;

    // Port 5.3 V_3_3
    P5SELC |= V_3_3;

    // Port 5.4 IOT_BOOT
    P5SEL0 &= ~IOT_BOOT;
    P5SEL1 &= ~IOT_BOOT;
    P5OUT |= IOT_BOOT;
    P5DIR |= IOT_BOOT;
    // ---------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Description: Configures port 6 pins
//------------------------------------------------------------------------------
void Init_Port6(void){
    /*----------------------------------------------------------------------
     *
     * */

    P6OUT = 0x00; // P6 set Low
    P6DIR = 0x00; // Set P6 direction to output

    // Port 6.4 - LCD Backlight
    P6SEL0 |= LCD_BACKLITE;
    P6SEL1 &= ~LCD_BACKLITE;
    P6OUT |= LCD_BACKLITE;
    P6DIR |= LCD_BACKLITE;

    // Port 6.0 P6_0_PWM
    P6SEL0 |= R_FORWARD;
    P6SEL1 &= ~R_FORWARD;
    P6OUT &= ~R_FORWARD;
    P6DIR |= R_FORWARD;

    // Port 6.2 P6_1_PWM
    P6SEL0 |= L_FORWARD;
    P6SEL1 &= ~L_FORWARD;
    P6OUT &= ~L_FORWARD;
    P6DIR |= L_FORWARD;

    // Port 6.1 P6_2_PWM
    P6SEL0 |= R_REVERSE;
    P6SEL1 &= ~R_REVERSE;
    P6OUT &= ~R_REVERSE;
    P6DIR |= R_REVERSE;

    // Port 6.3 P6_3_PWM
    P6SEL0 |= L_REVERSE;
    P6SEL1 &= ~L_REVERSE;
    P6OUT &= ~L_REVERSE;
    P6DIR |= L_REVERSE;

    // Port 6.5
    P6SEL0 &= ~P6_5;
    P6SEL1 &= ~P6_5;
    P6OUT &= ~P6_5;
    P6DIR &= ~P6_5;

    // Port 6.6 GREEN LED
    P6SEL0 &= ~GRN_LED;
    P6SEL1 &= ~GRN_LED;
    P6OUT &= ~GRN_LED;
    P6DIR |= GRN_LED;

    // ---------------------------------------------------------------------
}
