#include "../inc/FSM_Motor_Direction.h"

/* Before robot moves, this function is called to check the position of the robot
 * If position of robot is correct, return 0 and continue moving
 * Otherwise, return 1 and it must correct itself
 *
 */

uint8_t Check_Position(enum_QR_Direction enum_Direction, uint8_t Reflectance_sensor_data, uint8_t uint8_button_status)
{
    uint8_t uint8_Change_Direction = 0;
    uint8_t uint8_adjust_robot = Reflectance_sensor_data;


    printf("Sensor Data = %02X\n", Reflectance_sensor_data);

    switch (enum_Direction)
    {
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

        case IGNORE_LEFT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_YELLOW);
            uint8_Change_Direction = 0;
            uint8_adjust_robot &= ~CENTER;

            if (Reflectance_sensor_data == LEFT_TURN)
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

        case IGNORE_RIGHT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_YELLOW);
            uint8_Change_Direction = 0;
            uint8_adjust_robot &= ~CENTER;


            if ((Reflectance_sensor_data == RIGHT_TURN) | (Reflectance_sensor_data == RIGHT_TURN_2))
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

        case T_INTERSECTION_RIGHT:
        {
            LED1_Output(RED_LED_OFF);
            LED2_Output(RGB_LED_PINK);

            Motor_Right(PWM_FAST, PWM_SLOW);
            uint8_Change_Direction = 0;

            //if ((Reflectance_sensor_data == CENTER) | (Reflectance_sensor_data == CENTER_LEFT) | (Reflectance_sensor_data == CENTER_RIGHT))
            if ((Reflectance_sensor_data == CENTER) | (Reflectance_sensor_data == CENTER_LEFT))
            {
                Motor_Stop();
                uint8_Change_Direction = 1;

            }
        }
        break;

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

/* When robot is not in position, this function will be called
 * to help it get back into position
 * This function should be used only when the robot was correctly placed
 * into the maze. Should not be used for extreme displacement
 *
 */
/*
void Correct_Robot_Position(uint8_t Current_State, uint8_t Reflectance_sensor_data, uint8_t uint8_position_correction_index)
{

    switch (Current_State)
    {
        case FORWARD:
        {
            LED1_Output(RED_LED_ON);
            LED2_Output(RGB_LED_RED);
            Motor_Backward(PWM_SUPER_SLOW, PWM_SUPER_SLOW);

            if (Reflectance_sensor_data == CENTER)
            {
                return uint8_position_correction_index + 1;
            }

            else if (Reflectance_sensor_data == SLIGHTLY_LEFT)
            {
                return uint8_position_correction_index + 1;
            }

            else if (Reflectance_sensor_data == SLIGHTLY_RIGHT)
            {
                return uint8_position_correction_index + 1;
            }

            else if (Reflectance_sensor_data == FAR_LEFT)
            {
                return uint8_position_correction_index + 1;
            }

            else if (Reflectance_sensor_data == FAR_LEFT)
            {
                return uint8_position_correction_index + 1;
            }

            else
            {
                return uint8_position_correction_index;
            }
        }
        break;


        case LEFT:
        {
            Motor_

        }
        break;

        case RIGHT:
        {
            if (Reflectance_sensor_data != CENTER)
            {
                LED1_Output(RED_LED_ON);
                LED2_Output(RGB_LED_SKY_BLUE);
                Motor_Right(PWM_SLOW, PWM_SUPER_SLOW);
                uint8_Change_Direction = 0;
            }

            else
            {
                uint8_Change_Direction = 1;
            }
        }
        break;

        case IGNORE_LEFT:
        {
            if (Reflectance_sensor_data == CENTER)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_GREEN);
                Motor_Forward(PWM_SLOW, PWM_SLOW);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == SLIGHTLY_LEFT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_YELLOW);
                Motor_Forward(PWM_SLOW, PWM_SUPER_SLOW);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == SLIGHTLY_RIGHT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_PINK);
                Motor_Forward(PWM_SUPER_SLOW, PWM_SLOW);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == FAR_LEFT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_WHITE);
                Motor_Forward(PWM_SLOW, PWM_FAST);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == FAR_LEFT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_SKY_BLUE);
                Motor_Forward(PWM_FAST, PWM_SLOW);
                uint8_Change_Direction = 0;
            }

            else
            {
                if (Reflectance_sensor_data == CENTER)
                {
                    uint8_Change_Direction = 1;
                }

                else
                {
                    LED1_Output(RED_LED_OFF);
                    LED2_Output(RGB_LED_GREEN);
                    Motor_Forward(PWM_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }
            }
        }
        break;

        case IGNORE_RIGHT:
        {
            if (Reflectance_sensor_data == CENTER)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_GREEN);
                Motor_Forward(PWM_SLOW, PWM_SLOW);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == SLIGHTLY_LEFT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_YELLOW);
                Motor_Forward(PWM_SLOW, PWM_SUPER_SLOW);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == SLIGHTLY_RIGHT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_PINK);
                Motor_Forward(PWM_SUPER_SLOW, PWM_SLOW);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == FAR_LEFT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_WHITE);
                Motor_Forward(PWM_SLOW, PWM_FAST);
                uint8_Change_Direction = 0;
            }

            else if (Reflectance_sensor_data == FAR_LEFT)
            {
                LED1_Output(RED_LED_OFF);
                LED2_Output(RGB_LED_SKY_BLUE);
                Motor_Forward(PWM_FAST, PWM_SLOW);
                uint8_Change_Direction = 0;
            }

            else
            {
                if (Reflectance_sensor_data == CENTER)
                {
                    uint8_Change_Direction = 1;
                }

                    else
                    {
                        LED1_Output(RED_LED_OFF);
                        LED2_Output(RGB_LED_GREEN);
                        Motor_Forward(PWM_SLOW, PWM_SLOW);
                        uint8_Change_Direction = 1;
                    }
                }
            }
            break;

            case T_INTERSECTION_LEFT:
            {
                if (Reflectance_sensor_data != CENTER)
                {
                    LED1_Output(RED_LED_ON);
                    LED2_Output(RGB_LED_WHITE);
                    Motor_Left(PWM_SUPER_SLOW, PWM_SLOW);
                    uint8_Change_Direction = 0;
                }

                else
                {
                    uint8_Change_Direction = 1;
                }

            }
            break;

            case T_INTERSECTION_RIGHT:
            {
                if (Reflectance_sensor_data != CENTER)
                {
                    LED1_Output(RED_LED_ON);
                    LED2_Output(RGB_LED_SKY_BLUE);
                    Motor_Right(PWM_SLOW, PWM_SUPER_SLOW);
                    uint8_Change_Direction = 0;
                }

                else
                {
                    uint8_Change_Direction = 1;
                }
            }
            break;

            case END_OF_MAZE:
            {
                LED1_Output(RED_LED_ON);
                LED2_Output(RGB_LED_GREEN);
                Motor_Stop();
                uint8_Change_Direction = 0;
            }
            break;
        }

    }

}
*/

