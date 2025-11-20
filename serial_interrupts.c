//------------------------------------------------------------------------------
/* serial_interrupts.c
 * Description: Contains interrupts for Serial Communication A0 and A1
 * Created on:      4/5/2024
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include "macros.h"
#include "globals.h"

//------------------------------------------------------------------------------
// Interrupt name: eUSCI_A0_ISR
// Description: This interrupt transmits and receives through UCA0
//------------------------------------------------------------------------------
#pragma vector=EUSCI_A0_VECTOR
__interrupt void eUSCI_A0_ISR(void)
{
    switch(__even_in_range(UCA0IV,0x08))
    {
    case ZERO: // Vector 0 - no interrupt
        break;

    case TWO: // Vector 2 – RXIFG
        // code for Receive
        temp = iot_rx_wr++;
        IOT_2_PC[temp] = UCA0RXBUF; // RX -> USB_Char_Rx character

        temp_hold = UCA0RXBUF;
        UCA1TXBUF = IOT_2_PC[temp];


        // Places IP address in ip_address array
        if( (quote_count == SEEN_ONCE) && (UCA0RXBUF != '\"'))
        {
            ip_address[address_iterator] = UCA0RXBUF;
            address_iterator++;
        }
        if(UCA0RXBUF == '\"') quote_count++;

        // Explained in Ring buffers slides
        if (iot_rx_wr >= (sizeof(IOT_2_PC)))
        {
            iot_rx_wr = BEGINNING; // Circular buffer back to beginning
        }

        break;

    case FOUR: // Vector 4 – TXIFG

        UCA0TXBUF = PC_2_IOT[direct_iot];

        PC_2_IOT[direct_iot++] = 0x00;

        if(PC_2_IOT[direct_iot] == 0x00)
        {
            UCA0IE &= ~UCTXIE;
        }
        if (direct_iot >= (sizeof(PC_2_IOT))){
            direct_iot = BEGINNING;
        }
        if (direct_iot == usb_rx_wr) {
            UCA0IE &= ~UCTXIE;
        }

        break;


    default:
        break;
    }
//------------------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Interrupt name: eUSCI_A1_ISR
// Description: This interrupt transmits and receives through UCA1
//------------------------------------------------------------------------------
#pragma vector=EUSCI_A1_VECTOR
__interrupt void eUSCI_A1_ISR(void){ //This interrupt is the interrupt relating to serial communication port UCA1
     switch(__even_in_range(UCA1IV,0x08))
     {
         case ZERO: break; //Vector 0 - no interrupt

         case TWO: { // Vector 2 - Rx1IFG
             temp = usb_rx_wr++;
             PC_2_IOT[temp] = UCA1RXBUF;

             if(PC_2_IOT[temp] != '^') turn_on_serial = TRUE;

             if(turn_on_serial == TRUE)
             {
                 temp_hold = UCA1RXBUF;
                 UCA0TXBUF = temp_hold;
             }

             if(usb_rx_wr >= sizeof(PC_2_IOT))
             {
                 usb_rx_wr = BEGINNING;
             }

             }
             break;

         case FOUR: { // Vector 4 - TX1IFG
             UCA1TXBUF = IOT_2_PC[direct_usb++];
             IOT_2_PC[direct_usb++] = 0;

             if(direct_usb >= sizeof(IOT_2_PC))
             {
                 direct_usb = BEGINNING;
             }


             if(iot_rx_wr == direct_iot){
                 UCA1IE &= ~UCTXIE;
             }
             if(PC_2_IOT[direct_iot] == 0x00)
             {
                 UCA0IE &= ~UCTXIE;
             }
         }
             break;

         default:
             break;
     }
 //------------------------------------------------------------------------------
}

//------------------------------------------------------------------------------
// Description: Places received commands to IOT into a 4x32 2D array
//------------------------------------------------------------------------------
void IOT_Process(void){ // Process IOT messages

    unsigned int iot_rx_wr_temp;
    iot_rx_wr_temp = iot_rx_wr;

    if(iot_rx_wr_temp != iot_rx_rd) // Determine if IOT is available
    {
         process_buffer[line][character++] = IOT_2_PC[iot_rx_rd++];

         if(iot_rx_rd >= sizeof(IOT_2_PC))
         {
             iot_rx_rd = BEGINNING;
         }

         if(process_buffer[line][character - ONE] == '^')
         {
             check_command = TRUE;
             location_carrot = character - ONE; // Where the command starts
         }

         if((process_buffer[line][character - ONE] == LINE_FEED)) // 0x0A is line feed
         {
             process_buffer[line][character - ONE] = '\0';
             process_buffer[line][character - TWO] = '\0';

             character = ZERO;
             command_line_value = line++;
             if(line >= FOUR)
             {
                 line = ZERO;
             }

            for(clear = ZERO; clear < LARGE_COMMAND_SIZE; clear++)
            {
              process_buffer[line][clear] = 0x00;
            }
            if(check_command == TRUE) command(); // Transmit command
         }

     }
}
//------------------------------------------------------------------------------




