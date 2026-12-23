# ARM-Microcontroller-Based-Secure-RFID-Employee-Attendance-and-Access-Management-System

Project Overview

The ARM Microcontroller-Based Secure RFID Employee Attendance and Access Management System is an embedded systems project developed using the LPC2129 ARM7 microcontroller. The system uses an EM-18 RFID reader to identify employees through their unique RFID card IDs. The LPC2129 microcontroller receives the RFID card data through UART0 using an interrupt-based communication mechanism and verifies the card ID against predefined authorized IDs. A DS3231 RTC (Real-Time Clock) module maintains the current date and time whenever an authorized RFID card is detected. The attendance information, including employee card ID, date and time, is transmitted to a Linux-based PC through UART serial communication. The Linux C program checks the received card ID against the employee database and automatically records IN-TIME and OUT-TIME in a log file. An LED indication is provided for unauthorized card detection. The project combines ARM7 microcontroller programming, RFID authentication, UART communication, I2C communication and Linux file handling to provide an automated employee attendance management system.

Components Used

LPC2129 ARM7 Microcontroller
EM-18 RFID Reader (125 kHz)
RFID Cards/Tags
DS3231 RTC Module
RhydoLABZ Development Board
LED for Unauthorized Access Indication
USB-to-TTL Serial Converter
Host PC (Linux System)
Software Used

Embedded C
Keil µVision IDE
Flash Magic
Linux Operating System (Ubuntu)
GCC Compiler
Serial Terminal (PuTTY)
Linux Terminal
Build and Run

Embedded System (LPC2129)

Open the project in Keil µVision.
Select the LPC2129 microcontroller.
Add all required .c files.
Include the required header files.
Build the project and generate the HEX file.
Program the LPC2129 using Flash Magic.
Connect the RFID reader and DS3231 RTC module to the development board.
Test RFID card detection and authentication.
Linux System

Connect the LPC2129 board to the Linux PC through UART serial communication.
Create the employee database file (data.txt).
Compile the Linux C program using GCC.
Run the generated executable file.
Scan the RFID cards and observe the attendance records.
Check the generated attendance log file (p1) for IN-TIME and OUT-TIME entries.
Features

RFID-based employee identification.
Unique RFID card ID verification.
UART0 interrupt-based RFID data reception.
RTC-based date and time tracking using DS3231.
I2C communication between LPC2129 and RTC.
UART serial communication between LPC2129 and Linux PC.
Employee database verification.
Automatic IN-TIME and OUT-TIME recording.
Attendance log file generation.
Unauthorized card detection with LED indication.
Linux-based attendance management.
Modular Embedded C driver implementation.

Project Objective

The main objective of this project is to develop an automated and secure employee attendance management system using the LPC2129 ARM7 microcontroller. The system aims to eliminate manual attendance marking, reduce proxy attendance, improve attendance accuracy and maintain employee attendance records with real-time date and time information. It also provides RFID-based authentication and Linux-based attendance record management.

Team Members

Busireddy Thrisha V25BE11B8 
G S Satheesh V25BE11G6
K. Bhavitha V25BE11K11