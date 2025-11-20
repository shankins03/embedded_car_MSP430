//------------------------------------------------------------------------------
/* init_serial.c
 * Description: Functions that initialize serial communication of UCA0 and UCA1
 * Called in in Init_Ports() in ports.c
 * Created on:      4/5/2024
 * Last updated:    4/5/2024
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"

//------------------------------------------------------------------------------
// Description: Initializes UCA0 serial communication interrupts
//------------------------------------------------------------------------------
void Init_Serial_UCA0(char speed)
{
//------------------------------------------------------------------------------
// TX error (%) RX error (%)
// BRCLK    Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
// 8000000  4800    1 104 2 0xD6 -0.08 0.04 -0.10 0.14
// 8000000  9600    1 52 1 0x49 -0.08 0.04 -0.10 0.14
// 8000000  19200   1 26 0 0xB6 -0.08 0.16 -0.28 0.20
// 8000000  57600   1 8 10 0xF7 -0.32 0.32 -1.00 0.36
// 8000000  115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
// 8000000  460800 0 17 0 0x4A -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
// Configure eUSCI_A0 for UART mode

     UCA0CTLW0 = 0;
     UCA0CTLW0 |= UCSWRST ; // Put eUSCI in reset
     UCA0CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
     UCA0CTLW0 &= ~UCMSB; // MSB, LSB select
     UCA0CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
     UCA0CTLW0 &= ~UCPEN; // No Parity
     UCA0CTLW0 &= ~UCSYNC;
     UCA0CTLW0 &= ~UC7BIT;
     UCA0CTLW0 |= UCMODE_0;
    // BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
    // 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
    // UCA?MCTLW = UCSx + UCFx + UCOS16

     if(speed) { //
         UCA0BRW = BAUD_19200_BRW;      // 19,200 baud
         UCA0MCTLW = BAUD_19200_MCTLW;
     }
     else {
         UCA0BRW = BAUD_115200_BRW;     // 115,200 baud
         UCA0MCTLW = BAUD_115200_MCTLW;
     }



     UCA0CTLW0 &= ~UCSWRST ; // release from reset
     UCA0TXBUF = 0x00; // Prime the Pump
     UCA0IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Description: Initializes UCA1 Serial communication interrupts
//------------------------------------------------------------------------------
void Init_Serial_UCA1(char speed)
{
//------------------------------------------------------------------------------
// TX error (%) RX error (%)
// BRCLK    Baudrate    UCOS16 UCBRx    UCFx    UCSx    neg pos neg pos
// 8000000  4800        1       104     2       0xD6    -0.08 0.04 -0.10 0.14
// 8000000  9600        1       52      1       0x49    -0.08 0.04 -0.10 0.14
// 8000000  19200       1       26      0       0xB6    -0.08 0.16 -0.28 0.20
// 8000000  57600       1       8       10      0xF7    -0.32 0.32 -1.00 0.36
// 8000000  115200      1       4       5       0x55    -0.80 0.64 -1.12 1.76
// 8000000  460800      0       17      0       0x4A    -2.72 2.56 -3.76 7.28
//------------------------------------------------------------------------------
// Configure eUSCI_A0 for UART mode

     UCA1CTLW0 = 0;
     UCA1CTLW0 |= UCSWRST ; // Put eUSCI in reset
     UCA1CTLW0 |= UCSSEL__SMCLK; // Set SMCLK as fBRCLK
     UCA1CTLW0 &= ~UCMSB; // MSB, LSB select
     UCA1CTLW0 &= ~UCSPB; // UCSPB = 0(1 stop bit) OR 1(2 stop bits)
     UCA1CTLW0 &= ~UCPEN; // No Parity
     UCA1CTLW0 &= ~UCSYNC;
     UCA1CTLW0 &= ~UC7BIT;
     UCA1CTLW0 |= UCMODE_0;
    // BRCLK Baudrate UCOS16 UCBRx UCFx UCSx neg pos neg pos
    // 8000000 115200 1 4 5 0x55 -0.80 0.64 -1.12 1.76
    // UCA?MCTLW = UCSx + UCFx + UCOS16

     turn_on_serial = OFF;

     if(speed)
     {
        UCA1BRW = BAUD_19200_BRW;      // 19,200 baud
        UCA1MCTLW = BAUD_19200_MCTLW;
      }
      else
      {
        UCA1BRW = BAUD_115200_BRW;     // 115,200 baud
        UCA1MCTLW = BAUD_115200_MCTLW;
      }

     //UCA1MCTLW = 0x4A00

     UCA1CTLW0 &= ~UCSWRST ; // release from reset
     UCA1TXBUF = 0x00; // Prime the Pump
     UCA1IE |= UCRXIE; // Enable RX interrupt
//------------------------------------------------------------------------------
}
