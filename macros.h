//------------------------------------------------------------------------------
/* macros.h
 * Description: Contains the #include and #define values used throughout system
 * Created on:      1/25/2024 Code Copmoser Version 12.5.0.00007
 * Last updated:    4/11/2024 Code Composer Version 12.6.0.00008
 * Built by Sean Hankins
 */
//------------------------------------------------------------------------------
#include  "msp430.h"
#include  <string.h>
#include  "functions.h"
#include  "LCD.h"
#include  "ports.h"
#include  "globals.h"

// Definitions from main.c
#define ALWAYS                  (1)
#define RESET_STATE             (0)
#define RED_LED              (0x01) // RED LED 0
#define GRN_LED              (0x40) // GREEN LED 1
#define TEST_PROBE           (0x01) // 0 TEST PROBE
#define TRUE                 (0x01) //
#define FALSE                (0x00)

#define V_DETECT_L          (0x04) // Pin 2 A2
#define V_DETECT_R          (0x08) // Pin 3 A3
#define V_THUMB             (0x20) // Pin 5 A5

// Numbers
#define ZERO                (0)
#define ONE                 (1)
#define TWO                 (2)
#define THREE               (3)
#define FOUR                (4)
#define FIVE                (5)
#define SIX                 (6)
#define SEVEN               (7)
#define EIGHT               (8)
#define NINE                (9)
#define TEN                 (10)
#define ELEVEN              (11)
#define TWELVE              (12)
#define FOURTEEN            (14)
#define SIXTEEN             (16)
#define TWENTY              (20)
#define THIRTY_TWO          (32)
//#define FOURTY_EIGHT        (48)
#define FIFTY              (50)
#define NINETY_NINE         (99)
#define ONE_HUNDRED         (100)
#define ONE_TWENTY_FIVE     (125)
#define ONE_TWENTY_EIGHT    (128)
#define TWO_FORTY_THREE     (243)
#define TWO_FIFTY_SIX       (256)
#define NINE_NINETY_NINE    (999)
#define ONE_THOUSAND        (1000)

// Display lines
#define LINE_1              (0)
#define LINE_2              (1)
#define LINE_3              (2)
#define LINE_4              (3)

// States from Project 4
#define NONE                  ('N')
#define STRAIGHT              ('L')
#define CIRCLE                ('C')
#define FIG8                  ('F')
#define TRIANGLE              ('T')

#define WAIT                  ('W')
#define START                 ('S')
#define RUN                   ('R')
#define RUN2                  ('X')
#define END                   ('E')

#define WHEEL_COUNT_TIME        (50)
#define RIGHT_COUNT_TIME        (30) // adjust right wheel difference
#define LEFT_COUNT_TIME         (26) // adjust left wheel difference
#define TRAVEL_DISTANCE         (2) // # segments to run
#define WAITING2START           (5)

// Circle
#define CIRCLE_DISTANCE         (36)
#define CIRCLE2_DISTANCE        (36)
#define CIRCLE_R_COUNT          (5)
#define CIRCLE_L_COUNT          (45)

// FIG8
#define FIG8_DISTANCE           (38)
#define FIG8_R_COUNT            (48)
#define FIG8_L_COUNT            (5)


// TRIANGLE
#define TURN_DIST               (1)
//#define TURN_L_COUNT            (31)
//#define TURN_R_COUNT            (1)
#define TURN_L_COUNT            (34)
#define TURN_R_COUNT            (0)

// clocks.c
#define MCLK_FREQ_MHZ           (8) // MCLK = 8MHz
#define CLEAR_REGISTER     (0X0000)

//#define TBIDEX__8               (8)
//#define TBIE

// DAC data value
#define DAC_ONE_POINT_FIVE      (4000)

// HW5
#define P4PUD (P4OUT)
#define P2PUD (P2OUT)

#define FIFTY_MS_COUNT      (10)

// Switches
#define DEBOUNCE            (500)
#define DEBOUNCE_RESTART    (0)
#define PRESSED             (0)
#define RELEASED            (1)
#define READY               (1)
#define NOT_READY           (0)

// PWM
#define PWM_PERIOD                  (TB3CCR0)
#define LCD_BACKLITE_DIMING         (TB3CCR1)
#define RIGHT_FORWARD_SPEED         (TB3CCR2)
#define LEFT_FORWARD_SPEED          (TB3CCR3)
#define RIGHT_REVERSE_SPEED         (TB3CCR4)
#define LEFT_REVERSE_SPEED          (TB3CCR5)
// PWM
#define WHEEL_OFF                   (0)
#define WHEEL_PERIOD                (50005)
#define SLOW                        (15000)
#define SLOW_LEFT                   (13200)
#define SLOW1                       (10000)
#define SLOW1_RIGHT                 (11364)
#define SLOW_50                     (25000)
#define SLOW_50_LESS                (20275)
#define FAST                        (50000)
#define PERCENT_100                 (50000)
#define PERCENT_70                  (35000)

// Proj 7
#define STOP                        (1)
#define SLIGHT_LEFT                 (2)
#define SLIGHT_RIGHT                (3)
#define GO                          (4)
#define DETECT_400                  (400)

// Proj 8
#define BAUD_19200_BRW      (26)
#define BAUD_19200_MCTLW    (0x5601)
#define BAUD_115200_BRW     (4)
#define BAUD_115200_MCTLW   (0x5551)

// Proj 9
#define SEEN_ONCE           (1)
#define ON                  (1)
#define OFF                 (0)
// #defines
#define RESPONSE            (1)
#define LINE_FEED           (0x0A)

// Proj 10
#define CALIBRATION         (0)
#define WAIT_STEP           (1)
#define IOT_COURSE          (2)
#define AUTO_COURSE         (3)
#define FIND_LINE           (4)
#define ON_LINE             (5)
#define BL_TURN             (6)
#define FOLLOW_LINE         (7)
#define EXITING             (9)
#define COMPLETED           (14)

// Turning/Distance differences for timed movement
#define DEGREES_45          (1)
#define DEGREES_45_TIME     (23)
#define DEGREES_90_TIME     (26)
#define DEGREES_90          (0)
#define ONE_FOOT_FORWARD    (28)

#define AUTO_FORWARD_LONG        (1)
#define AUTO_FORWARD_SHORT       (4)
#define AUTO_TURN_90_RIGHT       (6)
#define AUTO_BEGIN_LINE_SEARCH   (8)

// Times for timer TB0
#define TB0_3_SEC                   (600)
#define TB0_STARTUP_COM_TIME        (150)
#define TB0_200MS                   (40)

// Times for timer TB1
#define TB1_1_SEC                   (20)
#define TB1_2_SEC                   (40)
#define TB1_3_SEC                   (60)
#define TB1_4_SEC                   (80)
#define TB1_8_SEC                   (160)
#define TB1_10_SEC                  (200)
#define TB1_15_SEC                  (300)
#define TB1_16_SEC                  (320)


// ADC Adjustment
#define ADJUST_BY_10                (10)
#define ADJUST_BY_20                (20)
#define ADJUST_BY_45                (45)
#define ADJUST_BY_50                (50)
#define ADJUST_BY_125               (125)
#define ADJUST_200                  (200)
#define ADJUST_500                  (500)
#define BLACK_LINE_ADJUST           (180)
#define DEFAULT_ADC_READING         (0x30)

