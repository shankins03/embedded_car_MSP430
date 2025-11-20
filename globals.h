//------------------------------------------------------------------------------
/* globals.h
 * Description: Contains globals that are used throughout the system
 * Created on:      2/x/2024
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */

//------------------------------------------------------------------------------
//Some definitions for globals
//------------------------------------------------------------------------------
#define BEGINNING                   (0)
#define SMALL_RING_SIZE             (16)
#define MAX_ADDRESS_SIZE            (20)
#define LARGE_COMMAND_SIZE          (32)
//------------------------------------------------------------------------------

// Global Variables
volatile char slow_input_down;
extern char display_line[4][11];
extern char *display[4];
unsigned char display_mode;
extern volatile unsigned char display_changed;
extern volatile unsigned char update_display;
//extern volatile unsigned int update_display_count;
//extern volatile unsigned int TimeSequence;
//extern volatile char one_time;

// Extra movement variables
unsigned int wheel_move;
char forward;
unsigned int moving;
char start_moving;



// Project 4 values
unsigned int Last_Time_Sequence;
unsigned int cycle_time;
unsigned int time_change;

unsigned int delay_start;
unsigned int left_motor_count;
unsigned int right_motor_count;
unsigned int segment_count;

//unsigned int backlite_val;
//char stop_light;
//unsigned int blink_count;

//switches.c values
char SW1_ready;
char SW1_position;
unsigned int volatile SW1_debounce_count;
char SW2_ready;
char SW2_position;
unsigned int volatile SW2_debounce_count;
//unsigned int volatile SW1_count;
//unsigned int volatile SW2_count;

// timer values
unsigned int updating_timer;

// Proj 5
char SW1_verify;
char SW2_verify;
char state;             // movement state
char event;             // movement style

// Proj 6 globals
volatile char adc_char[4];
volatile unsigned int sec_delay;
volatile unsigned int quick_check_timer;
volatile unsigned int line_crossed;
volatile unsigned int ADC_Left_Detect;
volatile unsigned int ADC_Right_Detect;
volatile unsigned int ADC_Channel;
volatile unsigned int ADC_Thumb;
volatile unsigned int new_state;

volatile unsigned int blink_count;

// DAC
volatile unsigned int DAC_data;
// project 7
volatile char move_stage;
volatile unsigned int capture_left;
volatile unsigned int capture_right;
volatile char start_sequence;

volatile char calibration_step;
volatile unsigned int W_left_calibration;
volatile unsigned int W_right_calibration;
volatile unsigned int B_left_calibration;
volatile unsigned int B_right_calibration;
volatile unsigned int real_timer;

// Homework 8
//volatile baud_rate;



// Serial
volatile unsigned char IOT_2_PC[LARGE_COMMAND_SIZE];
volatile unsigned int iot_rx_wr;
unsigned int iot_rx_rd;     // Only used in Main
unsigned int direct_iot;    // Only used it Interrupt

volatile unsigned char PC_2_IOT[LARGE_COMMAND_SIZE];
volatile unsigned int usb_rx_wr;
unsigned int usb_rx_rd;     // Only used in Main
unsigned int direct_usb;    // Only used it Interrupt

char process_buffer[4][LARGE_COMMAND_SIZE]; // Size for appropriate Command Length
char pb_index; // Index for process_buffer

volatile unsigned int usb_rx_ring_wr;
//volatile char USB_Char_Rx[SMALL_RING_SIZE] ;
//volatile char IOT_Ring_Rx[SMALL_RING_SIZE] ;
//volatile char USB_Ring_Rx[SMALL_RING_SIZE] ;
volatile char flag_transmit;

// IOT_Process(void)
volatile unsigned int character;
volatile unsigned int line;
volatile unsigned int nextline;
volatile unsigned int temp;

volatile char transmit_it;

//volatile char Process_Buffer[2][10];

//Project 8
volatile char baud_state;
volatile unsigned int index;

// Project 9
volatile char temp_hold;
volatile char turn_on_serial;
volatile char command_in;

int address_iterator;
volatile char ip_address[MAX_ADDRESS_SIZE];
char start_IP;
char quote_count;

int thru_Array;
int correct_Line;
int first_IP;
int second_IP;
char check_command; // incoming command
int location_carrot;
char command_line_value;

int clear; // used to clear array


char timed_movement_state;
unsigned int movement_timer;    // Timer 1 in timers.c used for timing movement
char command_state_forward;
char command_state_reverse;
char command_state_left;
char command_state_right;
char command_number;

// Project 10
char start_black_line;
char course_step;
char turn_on_IR;
char course_step_counter;
char start_course_counter;
char reset_timer;
char sample_counter;
char SW1_presses;
char begin_BCD;
char print_BCD_display;

char auto_course_step;
unsigned int auto_course_timer;
char angle_left;
char angle_right;
char forward_time;
char start_auto_commands;
unsigned get_to_line;
char restart_case;
unsigned int auto_time;
char seen_white;

char start_prepare_switch;
char step_of_prepare;

