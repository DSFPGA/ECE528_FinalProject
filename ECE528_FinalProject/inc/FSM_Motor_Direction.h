/**
 * @file Motor.h
 * @brief Header file for the Motor driver.
 *
 * This file contains the function definitions for controlling the DC motors using Pulse Width Modulation (PWM).
 * It provides functions for initializing the motor driver, controlling motor movement in various directions,
 * adjusting motor speed with PWM, and stopping the motors.
 *
 * @author Aaron Nanas
 *
 */

#ifndef INC_FSM_MOTOR_DIRECTION_H_
#define INC_FSM_MOTOR_DIRECTION_H_

#include <stdio.h>
#include <stdint.h>
#include "msp.h"
#include "../inc/GPIO.h"
#include "../inc/Motor.h"

// Initialize constant PWM duty cycle values for the motors
#define PWM_SUPER_FAST 6000
#define PWM_NOMINAL 2500
#define PWM_FAST 2000
#define PWM_SLOW 1500
#define PWM_SUPER_SLOW 1000

//Contains all the states/directions the motors need to know

typedef enum {
    CENTER = 0x3C,
    CENTER_LEFT = 0x30,
    CENTER_RIGHT = 0x0C,
    SLIGHTLY_LEFT = 0x0C,
    SOMEWHAT_LEFT = 0x06,
    FAR_LEFT = 0x01,
    SLIGHTLY_RIGHT = 0x30,

    SOMEWHAT_RIGHT = 0x60,

    FAR_RIGHT = 0x80,
    LEFT_TURN = 0xF8,
    LEFT_TURN_2 = 0x78,
    LEFT_TURN_3 = 0xF0,
    RIGHT_TURN = 0x1F,
    RIGHT_TURN_2 = 0x3F,
    //RIGHT_TURN_2 = 0x1E,
    RIGHT_TURN_3 = 0x0F,
    T_INTERSECTION = 0xFF,
    DEAD_END = 0x00
} enum_Line_Position;

typedef enum
{
    START_OF_MAZE = 0x00,
    FORWARD = 0x01,
    LEFT = 0x02,
    RIGHT = 0x03,
    IGNORE_LEFT = 0x04,
    IGNORE_RIGHT = 0x05,
    T_INTERSECTION_LEFT = 0x06,
    T_INTERSECTION_RIGHT = 0x07,
    END_OF_MAZE = 0x08
} enum_QR_Direction;

/**
 * @brief Set the color of the LEDs based on the value of the reflectance sensor
 *
 * The reflectance sensor underneath the robot will generate a 8 bit integer value that represents the position
 * of the robot within the maze. If a bit is 1, then it detects the black tape. If a bit is 0, then it detects the white paper.
 * Based on the reading from the sensor, the robot will set the RGB LED to a specific color to indicate what position it is in
 *
 * @param reflactance_sensor_data - Value of the sensor
 *
 * @return None
 */
uint8_t Check_Position(enum_QR_Direction enum_Direction, uint8_t Reflectance_sensor_data, uint8_t uint8_button_status);

uint8_t Check_QR_Instructions(enum_QR_Direction enum_Current_Direction[], uint8_t Reflectance_Sensor_Data, int int_direction_index);





#endif /* INC_FSM_MOTOR_DIRECTION_H_ */
