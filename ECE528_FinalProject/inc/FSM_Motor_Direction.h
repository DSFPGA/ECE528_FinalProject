/**
 * @file Motor.h
 * @brief Header file for the Motor driver.
 *
 * This file contains the function definitions for controlling the DC motors using Pulse Width Modulation (PWM).
 * It provides functions for initializing the motor driver, controlling motor movement in various directions,
 * adjusting motor speed with PWM, and stopping the motors.
 *
 * @note derived from Aaron Nanas
 *
 * @author Dominic Sanqui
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


/* @brief Enumeration that contains all the necessary reflectance sensor values
 *
 * Each state represents a reflectance sensor value that can cause a change in the robot's position
 *
 * An additional RIGHT_TURN_2 state is needed, because the reflectance sensor leans more heavily
 * into the right side of the chassis compared to the left and needs additional leeway
 *
 */
typedef enum {
    CENTER = 0x3C,
    CENTER_LEFT = 0x30,
    CENTER_RIGHT = 0x0C,
    FAR_RIGHT = 0x80,
    LEFT_TURN = 0xF8,
    RIGHT_TURN = 0x1F,
    RIGHT_TURN_2 = 0x3F,
    T_INTERSECTION = 0xFF,
    DEAD_END = 0x00
} enum_Line_Position;

/* @brief Enumeration that contains all of the instructions the robot should follow
 *
 * When the barcode is read, the Process_Barcode_Scanner_Command will fill a buffer
 * with these instructions in a specific order based on the barcode.
 * The START_OF_MAZE and END_OF_MAZE instructions must be at the start and end
 * of the buffer respectively to indicate to the robot when to start or stop
 *
 * @param FORWARD - Robot continues to move forward until it reaches a turn or intersection.
 * Otherwise if not centered, the robot will adjust its position to be as center as possible
 * @param LEFT/RIGHT - Robot continues to turn left until it detects the center
 * @param IGNORE_LEFT/RIGHT - Robot will move forward and adjust its position until it
 * reaches a turn that it must ignore. The robot should continue moving forward after
 * ignoring the turn
 * @param T_INTERSECTION_LEFT/RIGHT - At an intersection, robot will turn until it detects the center
 * @param START/END_OF_MAZE - Indicates the beginning or end of maze. At start, will not
 * move until buttons on the sides are pressed simultaneously
 */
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
 * @brief Instructs the robot on how to move based on the given direction
 *
 * The function dictates how the robot should move based on the given direction
 * If the sensor data determines that the robot has reached a new segment of the maze,
 * this function will return a 1 to indicate that a new instruction is needed. Otherwise,
 * the robot will continue to move in the same direction as specified
 *
 * When moving in the forward direction, the robot has some capability of readjusting itself
 * back towards the center
 *
 * @param enum_Direction - Current direction the robot must travel in
 * @param Reflectance_Sensor_Data - Value of the sensor
 * @param uint8_button_status - When the current direction is START_OF_MAZE,
 * robot will wait to move until it reads that both side buttons have been pressed
 *
 * @return uint8_Change_Direction - Will return a 0 to indicate the robot
 * should remain moving in the same direction or return a 1 to indicate the
 * robot needs to change direction
 */
uint8_t Check_Position(enum_QR_Direction enum_Direction, uint8_t Reflectance_sensor_data, uint8_t uint8_button_status);

/* @brief Determines what direction the robot needs to move in
 *
 * This function takes the buffer that contains the entire set of directions that the
 * robot needs to move in and selects one direction within the buffer to follow.
 * This direction is fed into the Check_Position() function along with the sensor
 * and button status to move the robot. If the Check_Position() function returns a 1,
 * this function will increment int_direction_index to read the next element.
 * Delays between position changes are needed as testing revealead that the robot
 * will encounter many false positives when changing position and stop turning
 * prematurely since it accidentally encountered the right value
 *
 * @param enum_Current_Direction[] - Buffer that contains the entire set of instructions
 * the robot must follow
 * @param Reflectance_Sensor_Data - Value of the sensor
 * @param int_direction_index - Indicates which element within the enum_Current_Direction
 * buffer must be read
 *
 * @return int_direction_index - Indicates which element within the enum_Current_Direction
 * buffer must be read
 */
uint8_t Check_QR_Instructions(enum_QR_Direction enum_Current_Direction[], uint8_t Reflectance_Sensor_Data, int int_direction_index);

#endif /* INC_FSM_MOTOR_DIRECTION_H_ */
