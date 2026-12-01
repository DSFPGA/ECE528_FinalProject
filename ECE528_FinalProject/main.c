/**
 * @file main.c
 *
 * @brief Main source code for the Line_Follower program.
 *
 * This file contains the main entry point for the Line_Follower program.
 * The main controller demonstrates a Line Follower robot without using an advanced algorithm.
 *
 * It interfaces the following peripherals using GPIO to demonstrate line following:
 *  - 8-Channel QTRX Sensor Array module
 *
 * Timers are used in this lab:
 *  - SysTick:  Used to generate periodic interrupts at a specified rate (1 kHz)
 *  - Timer A0: Used to generate PWM signals that will be used to drive the DC motors
 *  - Timer A1: Used to generate periodic interrupts at a specified rate (1 kHz)
 *
 * @note For more information regarding the 8-Channel QTRX Sensor Array module,
 * refer to the product page: https://www.pololu.com/product/3672
 *
 * @author
 *
 */

#include "msp.h"
#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/GPIO.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/Motor.h"
#include "inc/Timer_A1_Interrupt.h"
#include "inc/SysTick_Interrupt.h"
#include "inc/Reflectance_Sensor.h"
#include "inc/FSM_Motor_Direction.h"
#include "inc/Barcode_Scanner.h"



// Initialize a global variable for Timer A1 to keep track of elapsed time in milliseconds
static uint32_t Timer_A1_ms_elapsed = 0;

// Create global variables to check if robot is in the process of turning
uint8_t uint8_global_change_direction = 0;
int int_global_direction_index = 0;
enum_QR_Direction enum_Current_Direction[BUFFER_LENGTH];


void Timer_A1_Periodic_Task(void)
{
    //Increment Timer_A1_ms_elapsed by 1 every time the Timer A1 periodic interrupt occurs
    Timer_A1_ms_elapsed++;

    // Start the process of reading the reflectance sensor array every 10 ms (i.e. 10, 20, 30...)
    if ((Timer_A1_ms_elapsed % 10) == 0)
    {
        Reflectance_Sensor_Start();
    }

    // Finish reading the reflectance sensor array after 1 ms (i.e. 11, 21, 31, ...)
    if ((Timer_A1_ms_elapsed % 10) == 1)
    {
        uint8_t Reflectance_Sensor_Data = Reflectance_Sensor_End();

        int_global_direction_index = Check_QR_Instructions(enum_Current_Direction, Reflectance_Sensor_Data, int_global_direction_index);
    }
}

/**
 * @Converts the barcode into instructions for the robot to follow
 *
 * There are 3 types of barcode commands: YELLOW, GREEN, and RED.
 * This function checks the command that was received.
 * Then, the array of instructions for the robot to follow is filled out
 * based on the command received. The list of the steps for the robot to
 * follow is shown in the presentation
 *
 * @param N/A
 *
 * @return length = This is the length of the buffer that holds
 * the instructions for the robot to follow
 */

int Process_Barcode_Scanner_Command(char Barcode_Scanner_Buffer[], enum_QR_Direction enum_Current_Direction[], int string_size)
{
    int length = 0;


    for (int i = 0; i < string_size; i++)
    {
        if (Barcode_Scanner_Buffer[i] == '!')
        {
            continue;
        }

        else if (Barcode_Scanner_Buffer[i] == ',')
        {
            continue;
        }

        else
        {
            if (Check_Barcode_Scanner_Command(Barcode_Scanner_Buffer, "YELLOW"))
            {
                LED1_Output(RED_LED_ON);
                LED2_Output(RGB_LED_YELLOW);

                enum_Current_Direction[length] = START_OF_MAZE;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = T_INTERSECTION_LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = T_INTERSECTION_LEFT;
                length++;

                enum_Current_Direction[length] = IGNORE_LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = IGNORE_RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = T_INTERSECTION_RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = END_OF_MAZE;
                length++;
            }

            else if (Check_Barcode_Scanner_Command(Barcode_Scanner_Buffer, "GREEN"))
            {
                LED1_Output(RED_LED_ON);
                LED2_Output(RGB_LED_GREEN);

                enum_Current_Direction[length] = START_OF_MAZE;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = T_INTERSECTION_RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = T_INTERSECTION_LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = RIGHT;
                length++;

                enum_Current_Direction[length] = IGNORE_RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = END_OF_MAZE;
                length++;

            }

            else if (Check_Barcode_Scanner_Command(Barcode_Scanner_Buffer, "RED")){
                LED1_Output(RED_LED_ON);
                LED2_Output(RGB_LED_RED);

                enum_Current_Direction[length] = START_OF_MAZE;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = T_INTERSECTION_RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = T_INTERSECTION_RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = LEFT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = RIGHT;
                length++;

                enum_Current_Direction[length] = FORWARD;
                length++;

                enum_Current_Direction[length] = END_OF_MAZE;
                length++;
            }
        }
    }
return length;
}

/*
void Process_Barcode_Scanner_Command(char Barcode_Scanner_Buffer[])
{

    if (Check_Barcode_Scanner_Command(Barcode_Scanner_Buffer, "RGB LED GREEN"))
    {
        LED2_Output(RGB_LED_GREEN);
    }

    else if (Check_Barcode_Scanner_Command(Barcode_Scanner_Buffer, "RGB LED BLUE"))
    {
        LED2_Output(RGB_LED_BLUE);
    }

    else if (Check_Barcode_Scanner_Command(Barcode_Scanner_Buffer, "RGB LED RED"))
    {
        LED2_Output(RGB_LED_RED);
    }

    else if (Check_Barcode_Scanner_Command(Barcode_Scanner_Buffer, "RGB LED OFF"))
    {
        LED2_Output(RGB_LED_OFF);
    }

    else
    {
        printf("Barcode Scanner Command Invalid!\n");
    }

}
*/


int main(void)
{
    //Ensure the interrupts are disabled during initalization
    DisableInterrupts();

    // Initialize the 48 MHz Clock
    Clock_Init48MHz();

    // Initialize the built-in red LED and the RGB LED on the MSP432 microcontroller
    LED1_Init();
    LED2_Init();

    // Initialize the motors
    Motor_Init(PWM_NOMINAL);

    // Initialize the EUSCI_A0_UART module
    EUSCI_A0_UART_Init_Printf();

    // Initialize the 8-Channel QTRX Reflectance Sensor Array Module
    Reflectance_Sensor_Init();

    // Initialize the Barcode Scanner module which uses the EUSCI_A2 module in UART mode
    Barcode_Scanner_Init();

    // Initialize a buffer to store the received UART data from the Barcode Scanner module
    char Barcode_Scanner_Buffer[BARCODE_SCANNER_BUFFER_SIZE] = {0};

    // Reads the barcode
    int string_size = Barcode_Scanner_Read(Barcode_Scanner_Buffer, BARCODE_SCANNER_BUFFER_SIZE);

    // Used for debugging purposes to verify that the barcode scanner read the command correctly
    printf("Barcode Scanner Command: ");
    for (int i = 0; i < string_size; i++)
    {

        printf("%c", Barcode_Scanner_Buffer[i]);

    }
    printf("\n");

    // Converts the barcode command into instructions for the robot
    int int_direction_length = Process_Barcode_Scanner_Command(Barcode_Scanner_Buffer, enum_Current_Direction, string_size);

    // Used for debugging purposes to verify that the array for instructions
    // has been populated correctly
    printf("Direction List Element: \n");
    for (int i = 0; i < int_direction_length; i++)
    {
        if (enum_Current_Direction[i] == START_OF_MAZE)
        {
            printf("START OF MAZE, ");
        }

        else if (enum_Current_Direction[i] == FORWARD)
        {
            printf("FORWARD, ");
        }

        else if (enum_Current_Direction[i] == LEFT)
        {
            printf("LEFT, ");
        }

        else if (enum_Current_Direction[i] == RIGHT)
        {
            printf("RIGHT, ");
        }

        else if (enum_Current_Direction[i] == IGNORE_LEFT)
        {
            printf("IGNORE LEFT, ");
        }

        else if (enum_Current_Direction[i] == IGNORE_RIGHT)
        {
            printf("IGNORE RIGHT, ");
        }

        else if (enum_Current_Direction[i] == T_INTERSECTION_LEFT)
        {
            printf("T INTERSECTION LEFT, ");
        }

        else if (enum_Current_Direction[i] == T_INTERSECTION_RIGHT)
        {
            printf("T INTERSECTION RIGHT, ");
        }

        else if (enum_Current_Direction[i] == END_OF_MAZE)
        {
            printf("END OF MAZE");
            break;
        }

        else
        {
            printf("Incorrect direction, ");
        }
    }

    Clock_Delay1ms(2000);

    // Initialize the user buttons
    Buttons_Init();

    // Initialize the SysTick timer to generate periodic interrupts every 1 ms
    SysTick_Interrupt_Init(SYSTICK_INT_NUM_CLK_CYCLES, SYSTICK_INT_PRIORITY);

    // Initialize Timer A1 periodic interrups every 1 ms
    Timer_A1_Interrupt_Init(&Timer_A1_Periodic_Task, TIMER_A1_INT_CCR0_VALUE);

    // Enable the interrupts used by the modules
    EnableInterrupts();

    while(1)
    {
    }

    /*
    while(1)
    {
        int string_size = Barcode_Scanner_Read(Barcode_Scanner_Buffer, BARCODE_SCANNER_BUFFER_SIZE);

        printf("Barcode Scanner Command: ");
        for (int i = 0; i < string_size; i++)
        {
            printf("%c", Barcode_Scanner_Buffer[i]);
        }
        printf("\n");

        Process_Barcode_Scanner_Command(Barcode_Scanner_Buffer);
    }
    */

}

/*
void Chassis_Board_LEDs_Init(void)
{
    P8->SEL0 &= ~0xE1;
    P8->SEL1 &= ~0xE1;
    P8->OUT &= ~0xE1;
    P8->DIR |= 0xE1;3
}
*/
