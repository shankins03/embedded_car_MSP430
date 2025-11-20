//------------------------------------------------------------------------------
/* main.c
 * Description: This file contains the Main Routine - "While" Operating System
 * Created on:      1/x/2023 Code Composer Version: CCS12.4.0.00007_win64
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 *
 * Copy of project 10c, working IOT course project
 */
//------------------------------------------------------------------------------
#include "macros.h"
#include "globals.h"
#include "timers.h"
//------------------------------------------------------------------------------

// Function Prototypes
void main(void);
void Init_Conditions(void);
void Display_Process(void);
void Init_LEDs(void);
void Init_REF(void);
void Init_DAC(void);

//------------------------------------------------------------------------------
void main(void)
{
//    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer

//------------------------------------------------------------------------------
// Main Program
// This is the main routine for the program. Execution of code starts here.
// The operating system is Back Ground Fore Ground.
//
//------------------------------------------------------------------------------
  PM5CTL0 &= ~LOCKLPM5;
// Disable the GPIO power-on default high-impedance mode to activate
// previously configured port settings

  Init_Ports();                        // Initialize Ports
  Init_Clocks();                       // Initialize Clock System
  Init_Conditions();                   // Initialize Variables and Initial Conditions
  Init_Timers();                       // Initialize Timers
  Init_REF();
  Init_DAC();
  Init_LCD();                          // Initialize LCD
  Init_ADC();

  SW1_ready = READY;
  SW2_ready = READY;
  SW1_position = RELEASED;
  SW2_position = RELEASED;

  P6OUT |= LCD_BACKLITE;
//  P2OUT |= IR_LED;
  strcpy(display_line[0], " WAITING  ");
  strcpy(display_line[1], "          ");
  strcpy(display_line[2], "          ");
  strcpy(display_line[3], "          ");
  display_changed = TRUE;
  update_display = TRUE;


  RIGHT_FORWARD_SPEED = WHEEL_OFF;
  RIGHT_REVERSE_SPEED = WHEEL_OFF;
  LEFT_FORWARD_SPEED = WHEEL_OFF;
  LEFT_REVERSE_SPEED = WHEEL_OFF;

  P1OUT &= ~RED_LED;
  LCD_BACKLITE_DIMING = PERCENT_70;

//------------------------------------------------------------------------------
// Begining of the "While" Operating System
//------------------------------------------------------------------------------
  while(ALWAYS) // Can the Operating system run
  {
    IOT_Process();          // Writes commands into process buffer
    Display_Process();      // Refreshes display

    // Checks if wheels are forward/backward at the same time
    if( ((RIGHT_FORWARD_SPEED != 0) && (RIGHT_REVERSE_SPEED != 0))
            || ((LEFT_FORWARD_SPEED != 0) && (LEFT_REVERSE_SPEED != 0)) )
    {
        RIGHT_FORWARD_SPEED = WHEEL_OFF;
        RIGHT_REVERSE_SPEED = WHEEL_OFF;
        LEFT_FORWARD_SPEED = WHEEL_OFF;
        LEFT_REVERSE_SPEED = WHEEL_OFF;
        P1OUT |= RED_LED;
    }

    if(print_BCD_display) print_BCD_menu();
    movement_Command();     // Checks state machine for a movement command
    print_IP_Address();     // Prints IP address to screen
    if (start_course_counter) demo_day_step();        // Prints the demo day step on the screen

//------------------------------------------------------------------------------
// Course Navigation Switch statement
//------------------------------------------------------------------------------
    switch(course_step)
    {
    case CALIBRATION:
        P2OUT |= IR_LED;

        if (begin_BCD == TRUE)
        {
            displayBCD();
        }
        if(transmit_it == TRUE)
        {
            P2OUT &= ~IR_LED;
            strcpy(display_line[ZERO],      " WAITING  ");
            strcpy(display_line[ONE],       "FOR INPUT ");
            strcpy(display_line[TWO],       "SN HANKINS");
            strcpy(display_line[THREE],     "          ");
            display_changed = TRUE;
            course_step = WAIT_STEP;
        }

        break;
// -----------------------------------------------------
    case WAIT_STEP:
        if (start_prepare_switch) // Do sharp right angle at end of IOT course to prepare for black line following
        {
            switch(real_timer)
            {
            case ONE:
                command_state_forward = TWO;
                break;

            case FOUR:
                angle_right = DEGREES_90;
                command_state_right = TWO;
                start_prepare_switch = FALSE;
                break;
            default: break;
            }
        }
        break;
// -----------------------------------------------------
// Car heads straight, turns right, then tries to intercept black line course
    case AUTO_COURSE:
        P2OUT |= IR_LED;
        switch(real_timer)
        {
        case AUTO_FORWARD_LONG:
            forward_time = TWO;
            command_state_forward = TWO;
            break;

        case AUTO_FORWARD_SHORT:
            forward_time = ONE;
            command_state_forward = TWO;
            break;

        case AUTO_TURN_90_RIGHT:
            angle_right = DEGREES_90;
            command_state_right = TWO;
            break;

        case AUTO_BEGIN_LINE_SEARCH:
            course_step_counter = TEN;
            course_step = FIND_LINE;

        default: break;
        }

        break;

// -----------------------------------------------------
// Searches for white, then black to intercept black line
    case FIND_LINE:
        course_step_counter = TEN;
        if(ADC_Right_Detect < (W_right_calibration + TEN)) seen_white = TRUE;

        if ((ADC_Right_Detect > (B_right_calibration - BLACK_LINE_ADJUST) ))
//                && (ADC_Left_Detect > (B_left_calibration - 180) ) )
        {
            if(seen_white)
            {
                Forward_Off();
                Reverse_Off();
                course_step = ON_LINE;
                course_step_counter = ELEVEN;
                auto_course_timer = 0;

            }
        }
        else
        {
            LEFT_FORWARD_SPEED = SLOW1_RIGHT;
            RIGHT_FORWARD_SPEED = SLOW1;
        }

        break;
// -----------------------------------------------------
    case ON_LINE:
//        course_step_counter++;
        if(auto_course_timer > TB1_10_SEC)
        {
            auto_course_timer = 0;
            angle_left = DEGREES_90;
//            command_state_left = TWO;
            course_step = BL_TURN;
            course_step_counter = TWELVE;
        }
        break;
// -----------------------------------------------------
    case BL_TURN:
//        course_step_counter = TWELVE;
        if(auto_course_timer > TB1_2_SEC)
        {
            turn_left_time();
//            command_state_left = TWO;
            auto_course_timer = 0;
//            course_step = FOLLOW_LINE;
        }
        break;
// -----------------------------------------------------
    case FOLLOW_LINE:
        if(auto_course_timer > TB1_8_SEC)
        {
            strcpy(display_line[0], "BL CIRCLE ");
            display_changed = TRUE;
            followLine();
        }
        else if (auto_course_timer > TB1_2_SEC)
        {
            strcpy(display_line[0], "BL TRAVEL ");
            display_changed = TRUE;
            followLine();
        }
        break;

    case EXITING:
        strcpy(display_line[0], "BL EXIT   ");
        display_changed = TRUE;
        motorsOff();
        command_state_forward = TWO;
        auto_course_timer = 0;
        course_step = COMPLETED;
        break;

    case COMPLETED:
        if (auto_course_timer > TB1_4_SEC) {
            strcpy(display_line[0], "BL STOP   ");
            display_changed = TRUE;
        }
        break;

    default:
        break;


    }


//------------------------------------------------------------------------------


//------------------------------------------------------------------------------

  }
}

