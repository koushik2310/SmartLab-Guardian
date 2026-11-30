# SmartLab Guardian – Secure and Automated Laboratory Control System

**An Embedded C Project Using LPC2148 ARM7 Microcontroller**

## 1. Project Description

SmartLab Guardian is a secure and automated laboratory control system developed using the LPC2148 ARM7 microcontroller and Embedded C.

The system provides password-based authentication, RTC-based working-hour restrictions, RC5 infrared remote control, and emergency shutdown functionality.

It is designed to improve laboratory security, automate device operation, and provide convenient control through a keypad, infrared remote, and LCD interface.

## 2. Project Objectives

- Implement password-based laboratory access.
- Control laboratory devices according to predefined working hours.
- Provide wireless device control using an RC5 IR remote.
- Allow modification of RTC time, date, and laboratory working hours.
- Implement emergency shutdown using external interrupts.
- Display system information and device status through an LCD.
- Develop a modular Embedded C application using separate source and header files.

## 3. Key Features

- **Password Authentication:** Keypad-based password verification.
- **RTC-Based Scheduling:** Restricts device operation to configured working hours.
- **RTC Editing:** Allows editing of time, date, and laboratory working hours.
- **RC5 IR Remote Control:** Wireless ON/OFF control of two devices.
- **Emergency Control:** External interrupt-based emergency operation.
- **LCD Interface:** Displays SMART LAB and system information.
- **LED Indication:** Two LEDs indicate the corresponding device status.
- **Modular Programming:** Separate source and header files for individual peripherals.

## 4. Hardware Requirements

| Component                    | Purpose                              |
| ---------------------------- | ------------------------------------ |
| LPC2148 ARM7 Microcontroller | Main controller                      |
| 16×2 LCD                     | System information display           |
| 4×4 Matrix Keypad            | Password entry and RTC configuration |
| TSOP1738 IR Receiver         | Receives RC5 signals                 |
| RC5 IR Remote                | Wireless device control              |
| Active Buzzer                | Emergency alert                      |
| Two LEDs                     | Device status indication             |
| Emergency Push Button        | EINT0 emergency input                |
| RTC Editing Push Button      | EINT2 RTC configuration input        |
| Regulated Power Supply       | Circuit power                        |
| Connecting Wires             | Hardware interfacing                 |

## 5. Software Requirements

| Software / Tool        | Purpose                                          |
| ---------------------- | ------------------------------------------------ |
| Keil µVision IDE       | Embedded C development                           |
| Embedded C             | Firmware development                             |
| LPC2148 Device Support | Microcontroller configuration                    |
| Flash Magic            | Programming the LPC2148                          |
| GitHub                 | Source code management and project documentation |

## 6. Block Diagram

```mermaid
flowchart TB
    KP["4×4 Matrix Keypad<br/>Password & RTC Setup"]
    IR["RC5 IR Remote Control"]
    TSOP["TSOP1738 IR Receiver"]
    EM["Emergency Push Button<br/>EINT0"]
    RTC["RTC Editing Push Button<br/>EINT2"]

    MCU["LPC2148 ARM7 Microcontroller"]

    LCD["16×2 LCD Display<br/>SMART LAB"]

    LED1["LED 1<br/>DEVICE 1"]
    LED2["LED 2<br/>DEVICE 2"]

    PWR["Power Supply<br/>5V / 3.3V"]

    KP --> MCU
    IR --> TSOP
    TSOP --> MCU
    EM --> MCU
    RTC --> MCU

    MCU --> LCD
    MCU --> LED1
    MCU --> LED2

    PWR --> MCU
```

## 7. Hardware Pin Connections

### LCD Interface

| LCD Signal | LPC2148 Pin |
| ---------- | ----------- |
| D0–D7      | P0.8–P0.15  |
| RS         | P0.16       |
| RW         | P0.18       |
| EN         | P0.17       |

### Keypad Interface

| Keypad Signal | LPC2148 Pin |
| ------------- | ----------- |
| Rows          | P1.16–P1.19 |
| Columns       | P1.20–P1.23 |

### Other Connections

| Component                  | LPC2148 Pin |
| -------------------------- | ----------- |
| Device 1 LED               | P0.4        |
| Device 2 LED               | P0.5        |
| Buzzer                     | P0.30       |
| TSOP1738 Output            | P0.20       |
| Emergency Switch (EINT0)   | P0.1        |
| RTC Editing Switch (EINT2) | P0.7        |

**Note:** Device outputs are active-LOW in the current implementation. Use suitable driver circuitry and current-limiting resistors.

## 8. Project Workflow

1. Initialize the LPC2148 peripherals.
2. Initialize the LCD, keypad, RTC, and RC5 receiver.
3. Enter the password through the keypad.
4. Verify the entered password.
5. Allow normal system operation after successful authentication.
6. Read the RTC time and check the configured laboratory working hours.
7. Enable device operation only during permitted working hours.
8. Receive RC5 commands to control Device 1 and Device 2.
9. Use the RTC editing switch to configure time, date, and working hours.
10. Activate emergency mode when the emergency switch is pressed, turning OFF both devices and activating the buzzer.

## 9. Build and Execution Steps

1. Download or clone the GitHub repository.
2. Open the `Keil_Project` folder.
3. Open `practice.uvproj` using Keil µVision.
4. Verify all source and header file paths.
5. Select the LPC2148 target configuration.
6. Configure the output settings to generate a HEX file.
7. Build the project using **Project → Build Target**.
8. Check the build output for errors.
9. Program the generated HEX file into the LPC2148 using Flash Magic.
10. Connect the hardware and power ON the system.

## 10. Testing and Results

The following tests are part of the project verification process.

| Test Case           | Expected Result                  | Status   |
| ------------------- | -------------------------------- | -------- |
| LCD Test            | LCD displays system information  | Verified |
| Keypad Test         | Correct key detection            | Verified |
| Password Test       | Correct password authentication  | Verified |
| RTC Test            | Correct time and date updates    | Verified |
| RTC Editing Test    | Time and date modification       | Verified |
| EINT2 Test          | RTC editing interrupt activation | Verified |
| RC5 Test            | Remote command reception         | Verified |
| EINT0 Test          | Emergency interrupt activation   | Verified |
| Device Control Test | Device ON/OFF operation          | Verified |

## 11. Challenges Faced and Solutions

| Challenge                        | Solution                                                                              |
| -------------------------------- | ------------------------------------------------------------------------------------- |
| LCD integration                  | Tested LCD initialization and display functions independently before integration.     |
| Keypad scanning                  | Verified row scanning, column detection, and key mapping.                             |
| RTC register updates             | Tested RTC register updates independently before integrating the editing menu.        |
| External interrupt configuration | Configured EINT0 and EINT2 pin functions, falling-edge detection, and VIC interrupts. |
| RTC editing                      | Implemented separate functions for editing time, date, and laboratory working hours.  |
| RC5 remote decoding              | Developed and tested software-based RC5 signal decoding using the TSOP1738 receiver.  |
| Multiple peripheral integration  | Organized peripheral functions into separate source and header files.                 |

## 12. Future Enhancements

- RFID-based access authentication.
- GSM-based emergency notifications.
- IoT-based remote monitoring.
- Data logging for laboratory usage.
- Real-time monitoring through a web dashboard.
- Multiple user authentication.
- Automatic reporting of laboratory usage.

## 13. Applications

- Educational laboratories.
- Embedded systems training environments.
- Secure laboratory access systems.
- Automated equipment scheduling.
- Microcontroller-based security applications.
