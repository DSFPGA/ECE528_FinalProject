# ECE 528/L - Robotics and Embedded Systems Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Project Overview

Title: Barcode Scanner

Author: Dominic Sanqui

Date: 12/18/2026

For this project, the problem this project aimed to solve was how can a robot take one of several different paths to complete a maze? To solve this issue, this project focused on accomplishing two goals. The first goal was to integrate a barcode scanner into the robot. The second goal was to program the robot to have a method to navigate through the maze. To accomplish these goals, this project would use the following components: MSP432 Launchpad, 8 Channel QRTX Sensor Array, Sparkfun Barcode Reader, Polulu Gearmotor and Encoder, and TI-RSLK MAX Chassis. The block diagram in Figure 1 displays how these different components connect to each other at the top level.

In the block diagram, the 8 Channel QRTX Sensor Array or the reflectance sensor transmit and receive data to and from the Launchpad via the 40-pin headers. The same can be applied to the barcode scanner. On the real robot, there are jumper cables that connect to a breadboard attached to the robot. Then additional jumper cables go from the breadboard to either the barcode scanner or the Launchpad to avoid direct connection that could cause potential damage the components. The 48 MHz clock transmits data directly to the Launchpad. The user LEDs receive data from the Launchpad directly. The push buttons and the Launchpad transmit and receive data to and from each other directly. Lastly, communication with the Polulu motors or DC motors is done by using the chassis motor board as the proxy. An analysis of how these components communicate in greater detail will be reserved for the following sections.

Figure 1: Block Diagram

![Figure 1](/Images/Block_Diagram.png)

## System Architecture

For this section, it will focus on the general details about the functions of the components external to the Launchpad listed in the block diagram as well as the design philosophy that was used for these components. The analysis of how the Launchpad is programmed to interface with these components will be reserved for the Interfaces and Peripherals Used Section. 

Before looking at the components, it is important to understand the environment the robot must perform in and the scenarios it must complete. The maze is a white cardboard poster which has black tape placed onto it into certain patterns to create a maze. Figure 2 displays a diagram on how the maze is arranged and the three separate paths that the robot must be able to follow to complete the maze from start to finish without assistance. Each of the paths are identified by the corresponding colors of red, yellow, or green. For the robot to determine what path to follow, it relies on the barcode scanner.

Figure 2: Maze Paths Identified by Color

![Figure 2](/Images/Maze_Colors.png)

For the robot to understand what path to take, the robot will utilize a barcode scanner to scan a barcode data packet that instructs the robot on what path to take. Figure 3 shows the three different barcodes that were generated for this project. Each of the barcodes is a data packet that contains a string that specifies a color: red, yellow, or green. These colors correspond to the paths depicted in Figure 2. If the red barcode in Figure 3 was scanned for example, the robot will then follow the path colored in red shown in Figure 2. When a barcode is scanned, the data packet will then be transmitted to the Launchpad to be processed [1]. 

Figure 3: Barcodes to Determine Path to Follow

![Figure 3](/Images/Barcodes.png)

The next external component after the barcode scanner is the reflectance sensor. Just like in labs 2-3, the reflectance sensor will scan the floor. When the sensor detects the black tape of a maze, it reads it as a value which is then sent back to the Launchpad. This value is used to orient the robot to where it is in the maze, so the robot knows if it needs to move forward, turn, or readjust its position [2].

The final external component that was used for this project are the Polulu motors. These motors turn the wheels installed into the TI-RSLK MAX chassis which allows the robot to move through the maze. These motors are only capable of moving the wheels forward and backward, but the combination of directions of the motors provide the robot with the ability to move forward, backward, or turn [3, 4].

## Interfaces and Peripherals Used

For this section, it will focus on the following: breakdown of the components used, breakdown of the peripherals used, and the algorithm that defines how the robot works. First, Table I describes all the different external components and Launchpad peripherals that were used to develop this project. The description column indicates what the functionality of that pin should be. The MSP432 column indicates what pin on the Launchpad is used for that function. If the pin needs to connect to an external component, the pin for that device is listed in the device peripheral column. For example, P2.7 on the Launchpad is connected to the TI DRV8838 Motor Driver ENABLE signal. The Launchpad sends a PWM signal to P2.7 which is then sent to the motor driver.

Table I: List of Components and Pinouts [1-6]

| Description           | MSP432 PIN | Device Peripheral              |
| --------------------- | ---------- | ------------------------------ |
| LED1                  | P1.0       | N/A                            |
| RGB LED RED           | P2.0       | N/A                            |
| RGB LED GREEN         | P2.1       | N/A                            |
| RGB LED BLUE          | P2.2       | N/A                            |
| PUSH BUTTON 1         | P1.1       | N/A                            |
| PUSH BUTTON 2         | P1.4       | N/A                            |
| SENSOR OUTPUT 0       | P7.0       | QTRX SENSOR ARRAY 0            |
| SENSOR OUTPUT 1       | P7.1       | QTRX SENSOR ARRAY 1            |
| SENSOR OUTPUT 2       | P7.2       | QTRX SENSOR ARRAY 2            |
| SENSOR OUTPUT 3       | P7.3       | QTRX SENSOR ARRAY 3            |
| SENSOR OUTPUT 4       | P7.4       | QTRX SENSOR ARRAY 4            |
| SENSOR OUTPUT 5       | P7.5       | QTRX SENSOR ARRAY 5            |
| SENSOR OUTPUT 6       | P7.6       | QTRX SENSOR ARRAY 6            |
| SENSOR OUTPUT 7       | P7.7       | QTRX SENSOR ARRAY 7            |
| SENSOR CONTROL EVEN   | P5.3       | QTRX SENSOR ARRAY EVEN         |
| SENSOR CONTROL ODD    | P9.2       | QTRX SENSOR ARRAY ODD          |
| RIGHT MOTOR DIRECTION | P5.5       | TI DRV8838 MOTOR DRIVER PH     |
| RIGHT MOTOR nSLEEP    | P3.6       | TI DRV8838 MOTOR DRIVER nSLEEP |
| RIGHT MOTOR PWM       | P2.6       | TI DRV8838 MOTOR DRIVER EN     |
| LEFT MOTOR DIRECTION  | P5.4       | TI DRV8838 MOTOR DRIVER PH     |
| LEFT MOTOR nSLEEP     | P3.7       | TI DRV8838 MOTOR DRIVER nSLEEP |
| LEFT MOTOR PWM        | P2.7       | TI DRV8838 MOTOR DRIVER EN     |
| TIMER_A0              | P2.4-P2.7  | N/A                            |
| TIMER_A1              | P7.3-P7.7  | N/A                            |
| UART TX               | P3.2       | SPARKFUN SCANNER RXD           |
| UART RX               | P3.3       | SPARKFUN SCANNER TXD           |
| UART 3.3V             | 3V3        | SPARKFUN SCANNER 3.3V          |
| UART GND              | GND        | SPARKFUN SCANNER GND           |

To guide the deep analysis on how the robot functions, the flowchart shown in Figure 4 depicts the algorithm that the robot follows. At the moment the robot is powered on, it waits for the barcode data packet. The communication between the barcode scanner and the Launchpad is performed via UART. The EUSCI_A2 module of the Launchpad is configured into UART mode. The configuration of the peripheral was based off of lab 4 and the barcode scanner lab that was provided by the professor. The EUSCI_A2 module was configured to not use a parity bit check, sends the least significant bit (LSB) first, uses one stop bit, uses a 12 MHz clock, and has a baud rate of 115200 [5-8].

Figure 4: Algorithm Flowchart

![Figure 4](/Images/Algorithm_Flowchart.png)

When the robot is powered on, the Launchpad is continuously waiting for the receive interrupt flag from the EUSCI_A2 module to be set to indicate that the barcode scanner has transmitted the barcode data packet to the Launchpad. To scan the barcode, the user must move the robot with the barcode scanner and align the camera of the scanner to the barcode. The entire robot must be moved, since the scanner was physically integrated into a breadboard that was connected to the TI-RSLK MAX chassis. The user will then hold the trigger button to initiate scanning mode. While holding the trigger button, the user will need to sweep the camera until the scanner has detected the barcode. Once this occurs, the Launchpad will store the data packet into a buffer to be processed [7-8].

Looking back at Figure 3, the barcode consists of the '!' character, a string that specifies a color, and the ',' character. Looking back to the algorithm flowchart of Figure 4, this is where the Launchpad verifies that the data packet is valid. The '!' character indicates that this is the start of the data packet. UART is unable to send the entire string at one time. Instead, it can only send one character at a time. To accomodate this restriction, each character within the string is stored in a character array that acts as a buffer. Once the ',' has been received, the Launchpad will stop storing data to the buffer. Then, the Launchpad reads the buffer, combines the characters into a string, and checks the color that is described in the string. If the string does not say "GREEN", "RED", or "YELLOW", then the data packet is invalid.  Otherwise, the Launchpad fills another array as a direction buffer with all of the directions that the robot needs to complete the path. Additionally, both LED1 and the RGB LED will light up. The RGB LED will display the color green, red, or yellow based on the color scanned from the barcode. The loading of the directions into a buffer is tied to the step "load directions into a buffer" in the algorithm displayed in Figure 4. [9-11].

The directions loaded into the buffer are tied to the finite state machine (FSM) that controls how the robot navigates the maze as noted in the algorithm in Figure 4 starting at the point the robot waits for the user buttons all the way to the end of the algorithm. The directions are a part of an enumerated list which lists all the possible states the robot can be in which are START_OF_MAZE, FORWARD, LEFT, RIGHT, IGNORE_LEFT, IGNORE_RIGHT, T_INTERSECTION_LEFT, T_INTERSECTION_RIGHT, and END_OF_MAZE. The FSM ensures that the Launchpad understands all the scenarios it can encounter as it navigates through the maze and what to do in each scenario. Compared to using if-else statements, this method is more organized as the multiple if statements can make it unclear what action the robot is doing as it runs through the maze. Additionally, this method makes it clear the specific conditions that are needed for the Launchpad needs to transition between states. Each state displays a color at the RGB LED to indicate what state the robot is in for debugging purposes [12].

The START_OF_MAZE and END_OF_MAZE are linked to the start and end parts of the algorithm shown in Figure 4. When the robot is in the START_OF_MAZE state, the robot waits for both push buttons 1 and 2 to be pressed before continuing. In pratice, this would allow the user time to scan the barcode then position the robot on the maze. Additionally, it will display the color of the barcode that was scanned at the RGB LED to confirm to the user what color path the robot will follow. For the END_OF_MAZE state, the robot will forever remain in this state to indicate that the robot has successfully navigated through the maze. Additionally, the robot will display the color white at the RGB LED to indicate to the user that it is has reached the end of the maze. 

To explain the remainder of the states, it is necessary to describe the functionality of the timers, interrupts, and reflectance sensor. The robot uses the SysTick, Timer_A0, and Timer_A1 timers. Timer_A0 is used to generate the PWM signal to drive the motors. The FSM will provide a duty cycle to the motors based on the current state to move the motor in the correct direction with the correct speed. The duty cycle values are defined within the FSM_Motor_Direction.h file. These duty cycle values are small to allow the robot time to navigate the maze while scanning the maze as accurately as possible. The SysTick and Timer_A1 timers generate an interrupt every 10 ms to activate the reflectance sensor. During these interrupts, the reflectance sensor uses infrared (IR) emitters and phototransistors to scan the ground and records the reflected scan as a value. If the sensor detects that the ground is the white cardboard poster, the sensor reads a value of 0. If the sensor detects that the ground is the black tape of the maze, the sensor reads a value of 1. Combining all of the reflected values from the eight emitters, they can be combined to create an 8 bit value. This value is used to indicate to the robot where the maze is, orient the robot to the line, and determines whether the robot should remain in the same state or change to the next state [2-3, 5-6].

Returning to the FSM, the robot has three states which are used to move the robot forward: FORWARD, IGNORE_LEFT, and IGNORE_RIGHT. In the FORWARD state, the robot will display the color green at the RGB LED and move forward until it detects a turn or intersection. In the IGNORE_LEFT and IGNORE_RIGHT states, the robot will display the color yellow and move forward until it detects the turn that it must ignore. Without these states, the robot will turn every time a turn is encountered. This allows the robot to skip a turn as needed. Afterwards, the robot will change to the standard FORWARD state to allow it to check for an upcoming turn or intersection. For all three states, the robot checks the sensor value to determine if the robot is centrally aligned to the tape. If it is not, the robot will continue to move forward but turn slightly towards the maze to become centrally aligned [2]. 

After the states to move the robot forward, the remainder of the states are LEFT, RIGHT, T_INTERSECTION_LEFT, and T_INTERSECTION_RIGHT. Per the algorithm in Figure 4, the intersection states have been simplified to T LEFT and T RIGHT to reduce space used in the flowchart. For the LEFT and RIGHT states, the robot only reaches this state if the robot detects the turn on one side only. The robot will display the color blue at the RGB LED and turn in that direction until it detects the center line. For the T_INTERSECTION_LEFT and T_iNTERSECTION_RIGHT, these states are reached only when the robot detects turns on both sides at the same time. Just like the other turn states, the robot will turn in that direction until it detects the center line as well as display the color pink at the RGB LED. The purpose of these states is to prevent confusion. If the robot reaches a single turn, it knows exactly how to turn. If it reaches an intersection, it will not understand what direction to turn in, so these states exist to instruct the robot on how to turn.

For all of the directional states, the robot will check if it needs to change states based on the value read from the reflectance sensor. If the condition to change states such as reading a center line or turn has been detected, the Launchpad will increment the index used to read the direction buffer to acquire the next state. Since all of the states are stored in a buffer, this index is used to read a single element in that buffer where each element is a direction. As the robot navigates through the maze, the index will continue to increment and the robot will read through all of the states of the buffer until it reaches the last state which will always be the END_OF_MAZE state. Once this state is reached, the FSM will permanently stay in this state and stop moving. 

## Verification and Testing

To verify that the robot is working correctly, several tests were needed. The first test was to check the barcode scanner. The second test was to check that the direction buffer was properly filled out. The final test was to run the robot through each of the paths and verify that it can navigate from start to finish by itself.

For the barcode scanner and direction buffer tests, the test results printed from the serial terminal are shown in Figure 5. First, the contents of the buffer are printed in the serial terminal to verify that the data packet from the barcode scanner was properly saved. Then, the contents of the direction buffer are printed to verify that all of the instructions are correct and are loaded. There are also print statements to check the value of the reflectance sensor; however, this method was ineffective at testing the sensor. It was always stuck at 0xFF or 0x00 regardless if the maze was directly underneath it. The testing of the sensor would have to be saved for the full system test.

Figure 5: Serial Terminal With Test Results

![Figure 5](/Images/Serial_Terminal_Results.png)

For the final test, the robot needed to scan the barcode and navigate through the maze using the three different paths. The video links to those tests can be found in the Project Demonstration section. One video is dedicated to demonstrating how the barcode scanner successfully reads the barcode data packet. The remaining three videos are dedicated to demonstrating how the robot navigates the maze using one of the three paths.

## Project Demonstration

Video Demonstration: Scan Barcode

https://youtube.com/shorts/JpUqNboYOmg

Video Demonstration: Red Path

https://www.youtube.com/shorts/onkHXo4ocMI

Video Demonstration: Yellow Path

https://www.youtube.com/watch?v=Mlghm9izvL8

Video Demonstration: Green Path

https://www.youtube.com/shorts/HAt5FeKAyI8

## Conclusion

At the beginning of this project, the problem this project aimed to solve was how to program a robot to take one of several different paths to reach the end of a maze. This project was able to solve this through the completion of two goals. The first goal was to integrate a barcode scanner into the robot. By configuring the EUSCI_A2 peripheral of the Launchpad in UART mode, this allowed the barcode scanner and the Launchpad to communicate with each other. When the barcode that contained the color of the path to use was scanned, the scanner was able to transfer the data packet to the Launchpad. The second goal was to program the robot to navigate through the maze which was accomplished through several different components and peripherals. The Timer_A0 peripheral generated the PWM signal necessary to drive the motors to move the robot through the maze. The Timer_A1 and SysTick peripherals generated the interrupts needed for the Launchpad to read the reflectance sensor to orient itself within the maze. The LEDs informed the user what direction the robot was moving to make it easier to debug. Lastly, The push buttons ensured that the user had the time to transition between using the robot to scan the barcode and to navigate the maze.

With all of these pieces together, the video demonstrations showed that the robot was able to successfully navigate through the maze without assistance and demonstrate that the project is complete. The last thing to note is the challenges that needed to be addressed to complete this project. For the first challenge, the barcodes originally contained all of the directions that the robot needed to follow which is shown in Figure 6. This would add an interesting challenge to the project to be able to process large data packets and convert them to something useful. Unfortunately, this design was not feasible. As more data was placed into the barcode, the width of the barcodes kept increasing. At a certain size, it was too wide for the barcode scanner to scan which made it impossible to progress through the project. To circumvent this issue, there was a design change to break up the singular barcode into multiple smaller barcodes. However, the implementation of multiple barcodes for a single path was extremely messy to maintain. Considering the length of the path, it could take between 2-4 barcodes to implement which makes it harder to maintain compared to one barcode. Due to this restriction, the final design for the barcode was to have it display only the color of the path the robot should travel [1].

Figure 6: Original Barcode Design With Direction Instructions

![Figure 6](/Images/Original_Barcode_Design.png)

An additional challenge that was not encountered until after the program was ready to be tested on the maze is that it takes approximately 10-12 inches of space after a turn before the robot is ready for the next turn. The original design of the maze is shown in Figure 7. In the original design, the intention was that the robot would make a turn, have up to 6 inches of space, then take another turn. The problem with this design was that the robot did not have enough space to re-orient itself in time to perform the turn. This would mean the robot would miss the turn. Through testing, it was confirmed that 10-12 inches of space was the minimum amount of time after a turn that the robot needed to re-orient itself. Initially, this would mean that the solution would be to just extend the size of the maze. Unfortunately, this issue would be compounded with the limitation of the size of the poster. Considering that the poster is 36 inches long and 48 inches wide, making a path 10 inches long would drastically consume a lot of space on the poster board. To resolve both issues, the maze was redesigned to be simplier to reduce the amount of turns that could be performed.

Figure 7: Original Maze Design

![Figure 7](/Images/Original_Maze_Design.png)

The final challenge that was encountered was from the hardware itself which consists of three issues. The first issue is that the battery case was loose which caused the batteries to slide in and out of position easily. This meant that transporting the robot after scanning the robot could result in the robot turning itself off which requires the user to rescan the barcode. The second issue was that the barcode scanner would not reliabily turn on after the robot was powered on. To resolve this issue, rebooting the robot several times was needed until it was able to scan the barcode. The final issue was that the sensor was not aligned to the center of the chassis. Since the sensor was skewed to the right, the robot would believe that it reached the center line when turning right much sooner then it should have. This would result in the robot completely skipping over the line as it moves forward. The solution to this issue was to tell the sensor that it needs to wait longer when the robot turns right until the robot has actually reached the center line. Despite these challenges, this project was completed and it was possible to program the robot to navigate the maze with different paths.

## References

[1] “Free online barcode generator: Create barcodes for free!,” TEC-IT, https://barcode.tec-it.com/en (accessed Dec. 6, 2026). 

[2] “Pololu - 8-channel QTRX sensor array for ROMI/TI-RSLK max (through-hole pins soldered),” Pololu Robotics & Electronics, https://www.pololu.com/product/3672 (accessed Dec. 6, 2026). 

[3] “DRV883x low-voltage H-bridge driver datasheet (rev. F),” Texas Instruments, https://www.ti.com/lit/ds/symlink/drv8838.pdf (accessed Dec. 7, 2026). 

[4] “Robot Systems Learning Kit (TI-RSLK) User Guide,” Texas Instruments, https://www.ti.com/lit/ml/sekp166/sekp166.pdf (accessed Dec. 7, 2026). 

[5] “MSP432 Technical Reference Manual,” Texas Instruments, https://www.ti.com/lit/ds/slas826e/slas826e.pdf (accessed Dec. 7, 2026). 

[6] “MSP432 Datasheet,” Texas Instruments, https://www.ti.com/lit/ds/slas826e/slas826e.pdf (accessed Dec. 7, 2026).

[7] “2D Barcode Scanner Setting Manual,” Dyscan, https://www.mouser.com/pdfDocs/DY_Scan_Setting_Manual-DE2120.pdf (accessed Dec. 7, 2026). 

[8] “2D Scan Engine DE2120 Specification,” Dyscan, https://www.mouser.com/datasheet/2/813/DY_SCAN_Specification_DE2120_1___2_-1901308.pdf (accessed Dec. 7, 2026). 

[9] J. Hopkins, “I2C vs SPI VS UART – introduction and comparison of their similarities and differences,” Total Phase Blog, https://www.totalphase.com/blog/2021/12/i2c-vs-spi-vs-uart-introduction-and-comparison-similarities-differences/ (accessed Dec. 7, 2026). 

[10] yida, “SPI - introduction to serial peripheral interface,” Seed Studio, https://www.seeedstudio.com/blog/2019/11/22/spi-introduction-to-serial-peripheral-interface/ (accessed Dec. 7, 2026). 

[11] yida, “Uart vs I2C VS SPI – Communication Protocols and uses,” Seed Studio, https://www.seeedstudio.com/blog/2019/09/25/uart-vs-i2c-vs-spi-communication-protocols-and-uses/ (accessed Dec. 7, 2026). 

[12] “Finite-State Machine,” Wikipedia, https://en.wikipedia.org/wiki/Finite-state_machine (accessed Dec. 6, 2026). 


