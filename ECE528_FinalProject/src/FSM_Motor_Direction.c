#include "../inc/FSM_Motor_Direction.h"

uint8_t Check_Position(enum_QR_Direction enum_Direction, uint8_t Reflectance_sensor_data, uint8_t uint8_button_status)
{
    // Used to indicate if the robot stays in the same state or should change states
    uint8_t uint8_Change_Direction = 0;

    // Used to prevent modification of the reflectance sensor data
    uint8_t uint8_adjust_robot = Reflectance_sensor_data;

    // Used for debugging to check if sensor is reading correctly
    printf("Sensor Data = %02X\n", Reflectance_sensor_data);

    switch (enum_Direction)
    {

        // Robot will continue to move forward until it detects a turn
        case FORWARD:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_GREEN);
            uint8_Change_Direction = 0;
            uint8_adjust_robot &= ~CENTER;

            if ((Reflectance_sensor_data == LEFT_TURN) | (Reflectance_sensor_data == RIGHT_TURN) | (Reflectance_sensor_data == T_INTERSECTION) | (Reflectance_sensor_data == RIGHT_TURN_2))
            {
                Motor_Forward(PWM_SLOW, PWM_SLOW);
                uint8_Change_Direction = 1;
            }

            else
            {
                if (uint8_adjust_robot < 0x18)
                {
                    Motor_Forward(PWM_SLOW, PWM_SUPER_SLOW);
                    uint8_Change_Direction = 0;
                }

                else if (uint8_adjust_robot > 0x18)
                {
                    Motor_Forward(PWM_SUPER_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }

                else
                {
                    Motor_Forward(PWM_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }
            }

        }
        break;

        // Robot will turn left until it detects the center line to move forward
        case LEFT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_BLUE);
            Motor_Left(PWM_SLOW, PWM_FAST);
            uint8_Change_Direction = 0;

            if ((Reflectance_sensor_data == CENTER) | (Reflectance_sensor_data == CENTER_LEFT) | (Reflectance_sensor_data == CENTER_RIGHT))
            {
                Motor_Stop();
                uint8_Change_Direction = 1;

            }
        }
        break;

        // Robot will turn right until it detects the center line to move forward
        case RIGHT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_BLUE);
            Motor_Right(PWM_FAST, PWM_SLOW);
            uint8_Change_Direction = 0;

            if ((Reflectance_sensor_data == CENTER) | (Reflectance_sensor_data == CENTER_LEFT) | (Reflectance_sensor_data == CENTER_RIGHT))
            {
                Motor_Stop();
                uint8_Change_Direction = 1;

            }
        }
        break;

        // Robot will move forward until it detects a left turn.
        // The robot will ignore the left turn and then change state to prepare
        // for the next turn
        case IGNORE_LEFT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_YELLOW);
            uint8_Change_Direction = 0;
            uint8_adjust_robot &= ~CENTER;

            if (Reflectance_sensor_data == LEFT_TURN)
            {
                Motor_Forward(PWM_SLOW, PWM_SLOW);
                Clock_Delay1ms(500);
                uint8_Change_Direction = 1;
            }

            else
            {
                if (uint8_adjust_robot < 0x18)
                {
                    Motor_Forward(PWM_SLOW, PWM_SUPER_SLOW);
                    uint8_Change_Direction = 0;
                }

                else if (uint8_adjust_robot > 0x18)
                {
                    Motor_Forward(PWM_SUPER_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }

                else
                {
                    Motor_Forward(PWM_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }
            }
        }
        break;

        // Robot will move forward until it detects a right turn.
        // The robot will ignore the right turn and then change state to prepare
        // for the next turn
        case IGNORE_RIGHT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_YELLOW);
            uint8_Change_Direction = 0;
            uint8_adjust_robot &= ~CENTER;


            if ((Reflectance_sensor_data == RIGHT_TURN) | (Reflectance_sensor_data == RIGHT_TURN_2))
            {
                Motor_Forward(PWM_SLOW, PWM_SLOW);
                Clock_Delay1ms(500);
                uint8_Change_Direction = 1;
            }

            else
            {
                if (uint8_adjust_robot < 0x18)
                {
                    Motor_Forward(PWM_SLOW, PWM_SUPER_SLOW);
                    uint8_Change_Direction = 0;
                }

                else if (uint8_adjust_robot > 0x18)
                {
                    Motor_Forward(PWM_SUPER_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }

                else
                {
                    Motor_Forward(PWM_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }
            }
        }
        break;

        // At an intersection, robot will turn left until it detects the center line
        case T_INTERSECTION_LEFT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_PINK);

            Motor_Left(PWM_SLOW, PWM_FAST);
            uint8_Change_Direction = 0;

            if ((Reflectance_sensor_data == CENTER) | (Reflectance_sensor_data == CENTER_LEFT) | (Reflectance_sensor_data == CENTER_RIGHT))
            {
                Motor_Stop();
                uint8_Change_Direction = 1;

            }
        }
        break;

        // At an intersection, robot will turn right until it detects the center line
        case T_INTERSECTION_RIGHT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_PINK);

            Motor_Right(PWM_FAST, PWM_SLOW);
            uint8_Change_Direction = 0;

            if ((Reflectance_sensor_data == CENTER) | (Reflectance_sensor_data == CENTER_LEFT))
            {
                Motor_Stop();
                uint8_Change_Direction = 1;

            }
        }
        break;

        // After barcode has been scanned, wait here until both push buttons have been pressed
        // Once pressed, begin moving
        case START_OF_MAZE:
        {
            if (uint8_button_status == 0)
            {
                uint8_Change_Direction = 1;
            }

            else
            {
                uint8_Change_Direction = 0;
            }

        }
        break;

        // Robot stays in this state to indicate it has finished
        case END_OF_MAZE:
        {
            LED1_Output(RED_LED_ON);
            LED2_Output(RGB_LED_WHITE);
            Motor_Stop();
            uint8_Change_Direction = 0;
        }
        break;
    }

    return uint8_Change_Direction;
}

uint8_t Check_QR_Instructions(enum_QR_Direction enum_Current_Direction[], uint8_t Reflectance_Sensor_Data, int int_direction_index)
{
    uint8_t uint8_change_direction = 0;
    uint8_t uint8_button_status = Get_Buttons_Status();

    enum_QR_Direction enum_Direction = enum_Current_Direction[int_direction_index];

    uint8_change_direction = Check_Position(enum_Direction, Reflectance_Sensor_Data, uint8_button_status);

    if (uint8_change_direction == 1)
    {
        int_direction_index++;
        uint8_change_direction = 0;
        Clock_Delay1ms(500);
    }

    return int_direction_index;
}
