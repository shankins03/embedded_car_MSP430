//------------------------------------------------------------------------------
/* serial_transmit.c
 * Description: transmit functions for UCA0 and UCA1
 * Created on:      4/5/2024
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"
//------------------------------------------------------------------------------
// Description: Transmit Function for USCI_A0
//------------------------------------------------------------------------------
void USCI_A0_transmit(void)
{
    // Transmit Function for USCI_A0
    // Contents must be in process_buffer
    // End of Transmission is identified by NULL character in process_buffer
    // process_buffer includes Carriage Return and Line Feed
    direct_iot = 0; // Set Array index to first location
    UCA0IE |= UCTXIE; // Enable TX interrupt
}
//------------------------------------------------------------------------------
// Description: Transmit Functions for USCI_A1
//------------------------------------------------------------------------------
void USCI_A1_transmit(void)
{
    direct_usb = 0;
    UCA1IE |= UCTXIE;
}

