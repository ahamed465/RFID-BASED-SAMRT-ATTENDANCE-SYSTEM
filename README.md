# RFID Based Smart Attendance System with Present Count Using LPC2129

## Project Overview

The **RFID Based Smart Attendance System** is an embedded systems project developed using the LPC2129 ARM7 microcontroller.

The system automatically records attendance using RFID tags. Each registered person is assigned a unique RFID tag. When a tag is scanned, the RFID reader sends its identification data to the LPC2129 through UART0.

The microcontroller validates the received ID and updates the attendance status. A 16×2 LCD displays the employee name and attendance information, while LEDs and a buzzer provide status indications.

## Features

- Automatic attendance marking using RFID technology.
- UART0-based RFID data reception.
- Identification of three registered RFID tags.
- Duplicate attendance detection.
- Invalid RFID tag detection.
- 16×2 LCD interfaced in 4-bit mode.
- Present and absent count display.
- Green LED indication for valid attendance.
- Red LED indication for invalid tags.
- Buzzer for audio feedback.
- External interrupt-based attendance count display.
- New session reset functionality.

## Hardware Requirements

| Component | Description |
|---|---|
| LPC2129 | ARM7 microcontroller |
| RFID Reader | Reads RFID tag identification |
| RFID Tags | Three registered tags |
| 16×2 LCD | Displays attendance information |
| Green LED | Valid attendance indication |
| Red LED | Invalid tag indication |
| Buzzer | Audio indication |
| Push Buttons | Count display and session reset |

## Software Requirements

- Embedded C
- Keil µVision IDE
- Flash Magic
- LPC21xx Device Header File
- UART0
- GPIO
- External Interrupts (EINT0 and EINT1)

## Pin Configuration

| LPC2129 Pin | Function |
|---|---|
| P0.0 / TXD0 | UART0 Transmit |
| P0.1 / RXD0 | RFID Data Reception |
| P0.3 | Green LED |
| P0.4 | Red LED |
| P0.5 | Buzzer |
| P0.14 / EINT1 | New Session Reset |
| P0.16 / EINT0 | Attendance Count Display |
| P0.18 | LCD RS |
| P0.19 | LCD Enable |
| P0.21 – P0.24 | LCD D4 – D7 |

## Working Principle

1. The RFID reader reads the identification number from the RFID tag.
2. The RFID reader transmits the 12-character ID to the LPC2129 through UART0.
3. The UART0 receive interrupt collects the incoming characters.
4. The received RFID ID is compared with the three predefined IDs.
5. The system checks whether the attendance has already been marked.

### Attendance Conditions

| Condition | LCD Output | Indication |
|---|---|---|
| Valid RFID tag | Employee Name - PRESENT | Green LED + Buzzer |
| Invalid RFID tag | INVALID TAG | Red LED + Buzzer |
| Duplicate RFID tag | ALREADY MARKED | Green LED + Buzzer |

## External Interrupt Functions

### EINT0 – Attendance Count Display

When the EINT0 switch is pressed, the LCD displays:
- Total present count.
- Total absent count.

### EINT1 – New Session Reset

When the EINT1 switch is pressed:
- Previous attendance records are cleared.
- Present count is reset to 0.
- Absent count is reset to 3.
- A new attendance session begins.

## Project Structure

```text
RFID-Smart-Attendance-LPC2129/
│
├── 4bRFID.c
├── 4bLCD.h
└── README.md
```

## How to Run

1. Clone or download this repository.
2. Open Keil µVision IDE.
3. Create an LPC2129 project.
4. Add `4bRFID.c` to the project.
5. Add `4bLCD.h` to the project directory.
6. Ensure the header filename matches the include statement in the source code.
7. Configure the appropriate LPC2129 device and clock settings.
8. Compile the project and generate the HEX file.
9. Connect the LPC2129 board to the hardware components.
10. Upload the HEX file using Flash Magic.
11. Scan the registered RFID tags and observe the attendance status.

## Important Notes

- The project is configured for three registered RFID tags.
- The RFID reader must transmit the expected 12-character identification data.
- UART baud rate must be verified according to the actual peripheral clock frequency.
- Verify the LCD GPIO direction configuration before hardware deployment. The current GPIO direction configuration in `main()` does not match the LCD pins defined in `4bLCD.h` and needs correction.
- Confirm the actual hardware connections and voltage compatibility before powering the circuit.

## Concepts Implemented

This project demonstrates practical implementation of:

- ARM7 LPC2129 microcontroller programming.
- UART serial communication.
- UART receive interrupts.
- GPIO configuration.
- 4-bit LCD interfacing.
- External interrupts.
- String comparison using `strcmp()`.
- Arrays and character buffers.
- Embedded C programming.

## Author

**Ahamed Abdullah**

Electronics and Communication Engineering

## License

This project is available for educational and learning purposes. Feel free to explore and modify the implementation.
