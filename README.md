# Embedded Control: Double Parallel Linear Axis Position Tracking

This project implements a high-precision position tracking system, where a controlled object follows a target placed on an identical parallel linear axis. The system is based on the **STM32 NUCLEO-F446RE** development board.

## 🚀 Project Overview
The system uses two NEMA 17 stepper motors managed by A4988 drivers. The target's movement is controlled manually via an analog joystick, while the main object automatically tracks the target's position using a **PID controller** and a **VL53L0X** distance sensor for feedback.

## 🛠 Technical Requirements
* **IDE**: STM32Cube IDE (v1.15.0 or later).
* **Configuration**: The project requires specific peripheral settings as detailed in the technical report. Ensure that the clock configuration (HSE), ADC (DMA mode), I2C (Fast Mode), and Timers (PWM/Slave mode) are configured in accordance with the documentation.

## ⚙️ Operating Instructions
1. **Initialization**: Power on the system and place both the target and the pointer at the desired "zero" position.
2. **Calibration**: After power-up, wait a few moments to allow the VL53L0X ToF sensor to calibrate correctly.
3. **Operation**: Once calibrated, use the analog joystick to move the target; the system will automatically track its position.
4. **Reset**: In case of errors or for a new start, press the blue push-button (B1) on the NUCLEO board. The system will perform an automatic reset; wait for it to return to the zero position before resuming operation.

## 📄 Documentation
For further details regarding hardware connections, firmware architecture, and PID controller tuning, please refer to the complete attached report:

[**Download Project Report (PDF)**](./Embedded_Control_Project_Report___DANZA___LOMUSCIO.pdf)

---

*Project developed by Paolo Danza and Vincenzo Lomuscio for the Embedded Control course (Politecnico di Bari, A.Y. 2023/2024).*