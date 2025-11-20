//------------------------------------------------------------------------------
/* commands.c
 * Description: contains state machine for command structure in IOT communication
 * and device startup
 * Created on:      4/5/2024
 * Last updated:    4/27/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------

#include "macros.h"

//------------------------------------------------------------------------------
// Description: Provides startup commands to car for IoT connection
//------------------------------------------------------------------------------
void startup_commands(void)
{
    command_number++;
    switch(command_number)
    {
    case ZERO:
        break;

    case THREE:
        strcpy(display_line[0], "SYSSTORE=0");
        display_changed = TRUE;
        strcpy(PC_2_IOT, "AT+SYSSTORE=0\r\n");
        USCI_A0_transmit();
        break;

    case FOUR:
        strcpy(display_line[0], "CIPMUX=1  ");
        display_changed = TRUE;
        strcpy(PC_2_IOT, "AT+CIPMUX=1\r\n");
        USCI_A0_transmit();
        break;

    case FIVE:
        strcpy(display_line[0], "P: 17377  ");
        display_changed = TRUE;
        strcpy(PC_2_IOT, "AT+CIPSERVER=1,17377\r\n");
        USCI_A0_transmit();
        break;

    case SIX:
        strcpy(PC_2_IOT, "AT+CIFSR\r\n");
        USCI_A0_transmit();
        break;

    case NINE:
        start_IP = TRUE;
        break;

    default:
        break;
    }
}

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Description: Checks the sent IoT command to determine its function
//------------------------------------------------------------------------------
void command(void)
{
    switch(process_buffer[command_line_value][location_carrot + ONE]) // Looks at the character value following '^'
        {
        case 'F':   // Forward for 1/2 seconds
            if (process_buffer[command_line_value][location_carrot + TWO] == '1'){
                strcpy(display_line[THREE], "F_1S      ");
                forward_time = 1;
            }
            else
            {
                strcpy(display_line[THREE], "F_2S      ");
                forward_time = 2;
            }
            display_changed = TRUE;

            if (process_buffer[command_line_value][location_carrot - TWO] != '^') command_state_forward = TWO;
            check_command = FALSE;
            break;

        case 'B':   // Backwards for one second
            strcpy(display_line[THREE], "B_1S      ");
            display_changed = TRUE;

            if (process_buffer[command_line_value][location_carrot - TWO] != '^') command_state_reverse = TWO;
            check_command = FALSE;
            break;

        case 'S':   // Straight forward On
            strcpy(display_line[THREE], "FORWARD   ");
            display_changed = TRUE;
            if (process_buffer[command_line_value][location_carrot - TWO] != '^') {
                Reverse_Off();
                Forward_On();
            }
            check_command = FALSE;
            break;

        case 'H':   // Halts the cars movement
            strcpy(display_line[THREE], "STOP      ");
            display_changed = TRUE;
            Forward_Off();
            Reverse_Off();
            check_command = FALSE;
            break;

        case 'L':   // Left 45 degree angle - if following char is '9', 90 degree angle
            if (process_buffer[command_line_value][location_carrot + TWO] == '9') {
                strcpy(display_line[THREE], "L90       ");
                angle_left = DEGREES_90;
            }
            else
            {
                strcpy(display_line[THREE], "L45       ");
                angle_left = DEGREES_45;
            }
            display_changed = TRUE;

            if (process_buffer[command_line_value][location_carrot - TWO] != '^') command_state_left = TWO;
            check_command = FALSE;
            break;

        case 'R':   // Right 45 degree angle - if following char is '9', 90 degree angle
            if (process_buffer[command_line_value][location_carrot + TWO] == '9') {
                strcpy(display_line[THREE], "R90       ");
                angle_right = DEGREES_90;
            }
            else
            {
                strcpy(display_line[THREE], "R45       ");
                angle_right = DEGREES_45;
            }
            display_changed = TRUE;

            if (process_buffer[command_line_value][location_carrot - TWO] != '^') command_state_right = TWO;
            check_command = FALSE;
            break;

        case 'I':   // Increment IoT course counter
            if(start_course_counter != TRUE)
            {
                start_course_counter = TRUE; // Starts displaying the course counter as 00 instead of 01
            }
            else
            {
                course_step_counter++;
            }

            strcpy(display_line[THREE], "INC       ");
            display_changed = TRUE;
            check_command = FALSE;
            break;

        case 'D':   // Decrement IoT course counter
            course_step_counter--;
            strcpy(display_line[THREE], "DEC       ");
            display_changed = TRUE;
            check_command = FALSE;
            break;

        case 'P':   // Prepare for intercept
            real_timer = 0; // reset timer value
            start_prepare_switch = TRUE;
            check_command = FALSE;
            strcpy(display_line[THREE], "PREPARE   ");
            display_changed = TRUE;
            break;

        case 'E':   // Exit command
            course_step = EXITING;
            strcpy(display_line[THREE], "EXIT      ");
            display_changed = TRUE;
            check_command = FALSE;
            break;

        default:
            break;
        }
}
//------------------------------------------------------------------------------
