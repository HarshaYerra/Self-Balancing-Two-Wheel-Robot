# Self-Balancing Two-Wheel Robot

A two-wheel robotics project exploring how a microcontroller can keep an unstable platform upright using motion sensing and feedback control. This repository contains a snapshot of Arduino-based firmware derived from [Mahowik’s BalancingWii](https://github.com/mahowik/BalancingWii), which extends MultiWii 2.3.

## My contribution

I used Mahowik’s BalancingWii as the firmware baseline. I personally tuned the PID gains on the two-wheel prototype using **MultiWii EZ-GUI** to adjust how the robot responded when it tilted.

## How it balances

A two-wheel robot behaves like an inverted pendulum. When the chassis starts to lean, the controller drives the wheels in the direction of the lean to bring the base back under the robot’s center of mass. The cycle repeats as the IMU measures the resulting motion.

```text
IMU readings → Tilt estimate → PID controller → Motor drivers → Wheels
     ↑                                                           │
     └─────────────────── Chassis motion ────────────────────────┘
```

## Firmware reference hardware

This is the hardware described by the original BalancingWii notes, not a verified parts list for every build.

| Component | Role |
| --- | --- |
| Arduino Nano (ATmega328P) | Runs the balance controller |
| MPU6050 (GY-521) | Measures acceleration and angular velocity |
| A4988 drivers and NEMA 17 stepper motors | Drive the two wheels |
| HC-05 Bluetooth module or compatible RC receiver | Optional steering input |

## Where to look in the code

| File | What it does |
| --- | --- |
| [`BalancingWii.cpp`](BalancingWii.cpp) | Main firmware and balance control logic |
| [`IMU.cpp`](IMU.cpp) and [`Sensors.cpp`](Sensors.cpp) | Motion sensing and attitude estimation |
| [`Output.cpp`](Output.cpp) | Motor output |
| [`RX.cpp`](RX.cpp) and [`Serial.cpp`](Serial.cpp) | Receiver and serial interfaces |

## Configuration and build status

[`config.h`](config.h) is the upstream BalancingWii reference configuration. It is not a record of the prototype’s EZ-GUI PID settings. This repository is a project and firmware reference, not a standalone Arduino sketch: it does not include the `BalancingWii.ino` entry point. Use the [upstream BalancingWii project](https://github.com/mahowik/BalancingWii) for the complete sketch and setup instructions.

## Credits and reference notes

BalancingWii was developed by **Mahowik**, based on **Alexandre Dubus’s MultiWii 2.3**. The upstream firmware is distributed under the [GNU General Public License, version 3 or later](https://www.gnu.org/licenses/gpl-3.0.html). The [upstream repository](https://github.com/mahowik/BalancingWii) has the original setup notes and demos. The demos below are from the upstream project.

<details>
<summary>Original BalancingWii release notes and pinout</summary>

===================================
BalancingWii rev 1.0 
===================================

Autumn... More time to keep soldering iron and do something cool! So let's continue! :)

This is stable 1.0 release of balancing robot (based on modified/extended MultiWii 2.3 firmware).

New features:
 - Fall down?! New auto rise (stand up) function! (can be activated via box in GUI). 
   Now it's also possible to stand up manually when it's fall down.
 - Position hold (can be activated via box in GUI). 
   Try to play, how it returns when  you are pushing/kicking the robot.
 - Possibility to control/steer from Android device by MultiWii EZ-GUI tool (go to Config -> Advanced -> Model control New) 
 - More stability and speed accordingly (see in video!)
 - Predefined PIDs
 - Simple mode for newcomers
 - Set of code refactorings and cleaning.

Apps:
- https://play.google.com/store/apps/details?id=ru.shokurov.mspcontrol
- https://play.google.com/store/apps/details?id=com.ezio.multiwii

New video: 
- http://youtu.be/038e2j9nE3M

Here are a few more great examples of project implementation:
- https://www.instructables.com/DIY-Self-Balancing-Robot
- https://github.com/ArduJimmy/Mahowik_BalancingWii_With_NRF24L01

Blogs:
- https://rcopen.com/blogs/83206/19661
- http://www.multiwii.com/forum/viewtopic.php?f=7&t=4787

Enjoy! ;)  

[![Donate](https://www.paypalobjects.com/en_US/i/btn/btn_donate_LG.gif)](https://paypal.me/arhutich)


===================================
BalancingWii rev 0.1 
===================================

Hi all! 

This is the balancing robot based on modified/extended MultiWii 2.3 firmware.

Video: 
http://youtu.be/U8bBna9iWCU

Blogs:
- http://forum.rcdesign.ru/blogs/83206/blog18515.html
- http://www.multiwii.com/forum/viewtopic.php?f=7&t=4787


Hardware:
- Arduino nano (atmega328p)
- mpu6050 gyro-accelerometer (GY_521)
- any RC receiver with CPPM (ppmsum) output OR serial Bluetooth module like HC-05
- A4988 motor drivers with 1/8 microstepping configuration (see http://www.pololu.com/product/1182/ for details)
- Nema 17 stepper motors
- 1/8 Buggy Wheels
- Buzzer 


Pinout for Arduino nano (atmega328p):

- A0 - V_BATPIN: after the resistor divisor we should get [0V;5V]->[0;1023] on analogue V_BATPIN with R1=33k and R2=51k, 
     i.e. (+12v)~51k~(A0 pin)~33k~(GND)
- A2 - BUZZERPIN

I2C:
- A4 - SDA
- A5 - SCL

RC control:
- D2 - CPPM (PPM_SUM)

Motor driver pins:
- D5 - STEP1 (PORTD 5)
- D6 - STEP2 (PORTD 6)
- D7 - DIR1 (PORTD 7)
- D8 - DIR2 (PORTB 0)
- D4 - ENABLE (for both)

If you look to the tail of the robot:
- right motor = STEP1 & DIR1
- left motor  = STEP2 & DIR2

   
Also see for new defines added with this project for robot setup:
    
  #define CURRENT_AXIS    PITCH       // possible to choose ROLL or PITCH axis as current.
  
  //#define INVERT_CURRENT_AXIS       // invert current axis sign, i.e. instead of turning sensor board
  
  //#define REVERSE_MOTORS_DIRECTION  // reverse both motors direction

  #define MAX_SPEED           400  // should be <= 500
  #define MAX_TARGET_ANGLE    120  // where 10 = 1 degree, should be <= 15 degree (i.e. <= 150) 
  #define MAX_STEERING        90   // should be <= 100 
  
  
  //#define GY_521_INVERTED_BY_Z  // Chinese 6  DOF with  MPU6050, LLC, inverted/reversed by Z
   

Big thanks for the projects:
- MultiWii - my favourite to start robotics and become in love with this!  :)
- B-Robot https://github.com/JJulio/b-robot    
   

Enjoy! ;)

</details>
