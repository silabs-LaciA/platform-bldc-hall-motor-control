# Platform - Brushless DC Motor Speed Control with Hall Sensors #

![Type badge](https://img.shields.io/badge/dynamic/json?url=https://raw.githubusercontent.com/SiliconLabs/application_examples_ci/master/platform_applications/platform_bldc_motor_controller_common.json&label=Type&query=type&color=green)
![Technology badge](https://img.shields.io/badge/Technology-Platform-green)
![License badge](https://img.shields.io/badge/License-Zlib-green)
![SDK badge](https://img.shields.io/badge/SDK-v2025.6.1-green)
![Build badge](https://img.shields.io/badge/Build-passing-green)
![Flash badge](https://img.shields.io/badge/Flash-49.33%20KB-blue)
![RAM badge](https://img.shields.io/badge/RAM-8.88%20KB-blue)

## Summary

This project implements a three-phase brushless DC (BLDC) motor control solution based on a six-step (trapezoidal) commutation scheme using Hall sensors. It provides reliable speed control using a PI controller and supports both open-loop and closed-loop operation. The system leverages Hall sensor feedback for accurate speed measurement and includes real-time monitoring capabilities via RTT.  

A command-line interface (CLI) is included for runtime configuration of parameters such as speed reference, direction, and operating mode.

## SDK version ##

- [Simplicity SDK v2025.6.1](https://github.com/SiliconLabs/simplicity_sdk/releases/tag/v2025.6.1)

## Key Features
- Six-step (trapezoidal) commutation  
- Complementary PWM with dead-time insertion  
- Hall-based speed measurement (XOR of the three Hall sensor signals with input capture)  
- PI speed controller  
- Mode switching via **USER BUTTON** (open-loop / closed-loop)  
- Automatic RTT logging of duty cycle and RPM  
- CLI interface for speed, direction and mode control  

---

## Operating Modes
- **Open-loop:** Duty cycle control via potentiometer  
- **Closed-loop:** Hall sensor-based speed control  

---

## How It Works

After completing the required connections and setup, the application runs automatically in **speed control mode**.

- Connect the **driver board** to the **WSTK** using the **Mini Simplicity ports**.
- The default reference speed is **500 RPM**.
- **Open-loop duty cycle control** is available via a potentiometer after switching mode.

- The control mode can be changed:
  - Using the **USER BUTTON**
  - Via **CLI**

- The following parameters can also be adjusted via **CLI**:
  - Motor control mode (Speed control or Open-loop duty cycle control)
  - Reference speed (RPM)
  - Motor direction
  - Normal or field-weakening operation mode

- Speed limits:

  | Control mode | Motor operation mode | Speed limit |
  |---|---|---:|
  | Speed control | Normal | 5250 RPM |
  | Speed control | Field weakening | 8000 RPM |
  | Potentiometer | Normal | ~6000 RPM |
  | Potentiometer | Field weakening | ~12000 RPM |

> Operating the motor above its maximum rated speed (5250 RPM)  may cause overheating.  
> The 12000 RPM setting should only be used for short periods

The application runs automatically in **speed control mode**.

See the **Required Connection** section for CLI and button usage.


## 💻 CLI Commands
```bash
rpm  <value>   # Set motor speed reference (RPM)
dir  <0|1>     # 0 = Forward, 1 = Reverse
mode <0|1>     # 0 = Duty (open-loop), 1 = Speed (closed-loop)
fw <0|1>       # 0 = Normal operation, 1 = Field-weakening operation
help           # List all commands
```
> ℹ️ The operating mode can also be changed using the **user button**.

## Block diagram of speed control

![BLDC motor speed control block diagram](img/bldc_speed_control.png)

*Figure 1: Speed control block diagram*

## Block diagram of open-loop duty cycle control using a potentiometer

![Open-loop duty cycle control using a potentiometer block diagram](img/bldc_pot_control.png)

*Figure 2: Open-loop duty cycle control using a potentiometer block diagram*

## Hardware Required

![Motor control setup](img/board.jpg)

*Figure 3: Motor control setup*

---


| Hardware                | Type                                                     |
|------------------------|-----------------------------------------------------------------|
| MCU                    | Silicon Labs EFR32 series microcontroller                       |
| Motor Control Interface| Interface board for connecting EFR32 radio boards to the motor driver |
| Gate Driver            | TI BOOSTXL-DRV8305EVM 3-phase gate driver                       |
| Motor                  | DF45M024053-A2 (24 V, 5262 RPM BLDC motor)                      |
| DC Power Supply        | Adjustable DC power supply (≥24 V)                              |


## BLDC Motor control application Notes ##
- [AN794](https://www.silabs.com/documents/public/application-notes/AN794.pdf)
- [AN0816](https://www.silabs.com/documents/public/application-notes/an0816-efm32-brushless-dc-motor-control.pdf)

## Software Required ##
- [Simplicity Studio 6](https://www.silabs.com/software-and-tools/simplicity-studio?tab=getting-started)
- [Simplicity Studio 5](https://www.silabs.com/software-and-tools/simplicity-studio/simplicity-studio-version-5)


## Supported Silicon Labs EFR32 MCUs for the motor control application

The motor control interface board supports the following MCU groups.  
The motor control demo application works only on **tested boards** (marked below).

Boards marked with ❌ are **hardware-compatible**, but the demo application does not run on them.  
This is due to the requirement for a **32-bit timer**, while these devices only provide a **16-bit timer**.

---

## MCU Groups for Motor Control Interface Board
1. FG23 (QFN48 / M48)  
2. MG24 (QFN48 / M48)  
3. MG26 (QFN48 / M48)  
4. MG26 (QFN68 / M68)  
5. MG26 (BGA136)  
6. FG28 (QFN68 / M68)  

---

## Legend
- ✅ **Tested (fully supported)**
- ⚠️ **Supported, not tested**
- ❌ **Demo not supported (requires a 32-bit timer). However, it can be supported by configuring two 16-bit timers in cascade mode to form a 32-bit timer.**
---

## Supported Boards

### 🔹 FG23 (QFN48 / M48) 
- [BRD4210A-A01](https://www.silabs.com/development-tools/wireless/xg23-rb4210a-efr32xg23-868-915-mhz-20-dbm-radio-board?tab=overview) — ❌
- [BRD4265B-A01](https://www.silabs.com/development-tools/wireless/proprietary/fg23-rb4265b-efr32fg23-433-mhz-10-dbm-radio-board?tab=overview) — ❌ 
- [BRD4204D-A01](https://www.silabs.com/development-tools/wireless/xg23-rb4204d-efr32xg23-868-915-mhz-14-dbm-radio-board?tab=overview) — ❌

---

### 🔹 MG24 (QFN48 / M48) 
- [BRD4186C-A01](https://www.silabs.com/development-tools/wireless/xg24-rb4186c-efr32xg24-wireless-gecko-radio-board?tab=overview) — ✅
- [BRD4187C-A01](https://www.silabs.com/documents/public/reference-manuals/brd4187c-rm.pdf) — ✅
- [BRD4188A-A03](https://www.silabs.com/development-tools/wireless/xg24-rb4188a-efr32xg24-wireless-gecko-radio-board?tab=overview) — ⚠️

---

### 🔹 MG26 (QFN48 / M48) 
- BRD4116A-A04 — ⚠️
- BRD4117A-A01 — ⚠️ 

---

### 🔹 MG26 (QFN68 / M68)    
- [BRD4120A-A05](https://www.silabs.com/development-tools/wireless/xg26-rb4120a-efr32xg26-wireless-10-dbm-radio-board?tab=overview) — ✅ 

---

### 🔹 MG26 (BGA136) 
- [BRD4118A-A03](https://www.silabs.com/development-tools/wireless/xg26-rb4118a-efr32xg26-wireless-10-dbm-bga136-radio-board?tab=overview) — ✅ 

---

### 🔹 FG28 (QFN68 / M68)
- [BRD4400C-A01](https://www.silabs.com/development-tools/wireless/xg28-rb4400c-efr32xg28-2-4-ghz-ble-and-14-dbm-radio-board?tab=overview) — ❌ 
- [BRD4401C-A01](https://www.silabs.com/development-tools/wireless/xg28-rb4401c-efr32xg28-2-4-ghz-ble-and-20-dbm-radio-board?tab=overview) — ❌

---

## Connections Required

- The Silicon Labs Motor Control Interface Board is currently an internal-only design.
- EFR32 MCUs communicate with the Motor Control Interface Board via the **Simplicity Mini Connector**.
- Select the **VCC_HALL** jumper.  
If **3V3 VMCU** is selected as well, the board can operate without the WSTK.
- Required GPIOs are indicated in the **Required** column (❌ / ✅).
  - Defined in `motor_pin_config.h` and the `.slcp` file.


The following external connections are required to enable CLI and user button functionality:

> ⚠️ **Mandatory jumper connections for USER BUTTON and CLI operation**
>
> - P0 (**VCOM_TX**) → F16 (SPI_MOSI conguired for USART EXP TX)  
> - P2 (**VCOM_RX**) → F18 (SPI_MISO conguired for USART EXP RX)  
> - P22 (**USER_BUTTON**) → P44 (SPI_CS_IM configured for BUTTON INPUT REG)  
>

## User Header

![User header pins](img/user_header.png)

*Figure 4: Motor control interface user header schematic*

---
| Nr | Name                  | Net Name | FG23 pin | MG24/MG26 (M48) | MG26 (M68) | MG26 (BGA) | FG28 (M68) | Required |
|----|-----------------------|----------|----------|------------------|------------|------------|------------|----------|
| 1  | TMS_SWDIO             | F0       | PA02     | PA02             | PA02       | PA02       | PA02       | ❌ |
| 2  | TCK_SWCLK             | F1       | PA01     | PA01             | PA01       | PA01       | PA01       | ❌ |
| 3  | TDO_SWO               | F2       | PA03     | PA03             | PA03       | PA03       | PA03       | ❌ |
| 4  | EN_GATE               | F3       | PA04     | PA04             | PA04       | PA04       | PA04       | ✅ |
| 5  | RESETn                | F4       | RESET    | RESET            | RESET      | RESET      | RESET      | ❌ |
| 6  | PWMHA                 | F5       | PB00     | PB00             | PB00       | PB00       | PB00       | ✅ |
| 7  | PWMLA                 | F6       | PA08     | PA08             | PA08       | PA08       | PA08       | ✅ |
| 8  | PWMHB                 | F7       | PA09     | PA09             | PA09       | PA09       | PA09       | ✅ |
| 9  | PWMLB                 | F8       | PA10     | PB05             | PA10       | PA10       | PA10       | ✅ |
| 10 | PWMHC                 | F9       | PA00     | PA00             | PA00       | PA00       | PA00       | ✅ |
| 11 | PWMLC                 | F10      | PB02     | PB02             | PB02       | PB02       | PB02       | ✅ |
| 12 | HALLA                 | F11      | PD03     | PB04             | PB04       | PB04       | PB04       | ✅ |
| 13 | HALLB                 | F12      | PB01     | PB01             | PB01       | PB01       | PB01       | ✅ |
| 14 | HALLC                 | F13      | PB03     | PB03             | PB03       | PB03       | PB03       | ✅ |
| 15 | ISENA                 | F14      | PC09     | PC09             | PC09       | PC09       | PC09       | ❌ |
| 16 | ISENB                 | F19      | PD05     | PD05             | PD05       | PD05       | PD05       | ❌ |
| 17 | ISENC                 | F20      | PD04     | PD04             | PD04       | PD04       | PD04       | ❌ |
| 18 | SPI_MOSI              | F16      | PC01     | PC01             | PC02       | PC02       | PC02       | ✅ |
| 19 | SPI_MISO              | F18      | PC06     | PC06             | PC06       | PC06       | PC06       | ✅ |
| 20 | SPI_SCK               | F15      | PC03     | PC03             | PC03       | PC03       | PC03       | ✅ |
| 21 | SPI_CS_MOTOR          | F17      | PC08     | PC08             | PC08       | PC08       | PC08       | ✅ |
| 25 | nFAULT                | P43      | PA05     | PA05             | PA05       | PA05       | PA05       | ❌ |
| 26 | SPI_CS_IMU            | P44      | PA06     | PA06             | PA06       | PA06       | PA06       | ✅ |
| 27 | USER_LED              | P45      | PA07     | PA07             | PA07       | PA07       | PA07       | ✅ |
| 28 | VPOT                  | P7       | PC00     | PC00             | PD10       | PD10       | PD10       | ✅ |
| 29 | VSENA                 | P3       | PC02     | PC02             | PD08       | PD08       | PD08       | ✅ |
| 30 | VSENB                 | P12      | PC05     | PC05             | PC05       | PC05       | PC05       | ✅ |
| 31 | VSENC                 | P13      | PC07     | PC07             | PC07       | PC07       | PC07       | ✅ |
| 32 | VSENPVDD              | P6       | PD02     | PD02             | PB08       | PB08       | PB08       | ❌ |
| 33 | I2S_DX                | P37      | —        | PD03             | PC10       | PC10       | PC10       | ❌ |
| 34 | I2S_SCLK / Slave SCK  | P4       | —        | —                | PB06       | PB06       | PB06       | ❌ |
| 35 | I2S_WS / Audio SDA    | P8       | —        | —                | PD02       | PD02       | PD02       | ❌ |
| 36 | USER_BUTTON           | P22      | —        | —                | PB15       | PB15       | PB15       | ❌ |
| 37 | FREE (VCOM_TX)        | P0       | —        | —                | PB05       | PB05       | PB05       | ❌ |
| 38 | FREE (VCOM_RX)        | P2       | —        | —                | PB07       | PB07       | PB07       | ❌ |

## Setup

To test this application, either:

- **Create a project based on an example** project, or  
- Start with an **Empty C Project** for your target hardware  

### 💻 Option 1: Start with an Empty C Project (Simplicity Studio 6)

#### 1. Create an Empty C Project

- In **Simplicity Studio 5**, use **Simplicity SDK v2025.6.2**  
- In **Simplicity Studio 6**, use **Simplicity SDK v2025.12.1**  
- Select your target hardware

---

#### 2. Copy Configuration Files

- Navigate to the `inc/` folder  
- Select the subfolder matching your board and copy `motor_pin_config.h`  
- Copy all other `.h` files into the project root  

---

#### 3. Copy Source Files

- Copy all `.c` files from the `src/` folder into the project root  

---

#### 4. Install Required Software Components

- Open the `.slcp` file  
- Navigate to the **SOFTWARE COMPONENTS** tab  
- Install the following components:

### Platform
- Peripheral → EMLIB → **IADC**

### Services

- **Clock Manager**
- **Timers**
  - Sleep Timer
- **IO Stream**
  - **IO Stream : USART**
    - Instance name: `EXP`
    - **Pin Configuration**
      - **BRD4186C / BRD4187C / BRD4188A**
        - TX: `PC1`
        - RX: `PC6`
      - **BRD4118A / BRD4120A**
        - TX: `PC2`
        - RX: `PC6`
  - **IO Stream : RTT**
- **Command Line Interface**
  - CLI Instance(s)
    - Instance name: `CLI_VCOM`
    
  **Third Party (SEGGER)**
  - SEGGER → RTT → **SEGGER RTT**  
  - SEGGER → RTT → **SEGGER RTT printf**  

---


#### 6. Modify CMakeLists.txt

Add the following source files to the executable target in `cmake_gcc/CMakeLists.txt`:

```cmake
add_executable(<your_project_name>
    ../cli.c
    ../gpio.c
    ../hall.c
    ../iadc.c
    ../pid.c
    ../prs.c
    ../pwm.c
    ../speed.c
    ../timers.c
)
```
If you create `inc/` and `src/` folders for your project files, place the header files in `inc/` and the source files in `src/`. Keep `app.h` and `app.c` in the project root.

Then update `cmake_gcc/CMakeLists.txt` as follows:

```cmake
include_directories("${CMAKE_CURRENT_LIST_DIR}/../inc")

add_executable(<your_project_name>
    ../src/cli.c
    ../src/gpio.c
    ../src/hall.c
    ../src/iadc.c
    ../src/pid.c
    ../src/prs.c
    ../src/pwm.c
    ../src/speed.c
    ../src/timers.c
)
```

---

#### 6. Build and Flash

- Build the project  
- Flash it to your board  

> ⚠️ Ensure **Debug Mode** is set to `MINI` before flashing when using the Mini Simplicity Connector with the Motor Control Interface.

> **Note:** The required components are also listed in the project file:  
> `SimplicityStudio/platform_bldc_hall_motor_control_series2.slcp`

---
### 💻 Option 2: Create a Project from an Example (only for Simplicity Studio 5)

#### 1. Add the repository
- Go to **Preferences → Simplicity Studio → External Repos**
- Add this repository

#### 2. Add your device
- In **Launcher Home**, add your device to **My Products**

#### 3. Open example projects
- Select your product
- Open the **EXAMPLE PROJECTS & DEMOS** tab

#### 4. Locate the example
- Filter for **"Hall"**
- Select:  
  **Platform - Brushless DC Motor Speed Control with Hall Sensors**

#### 5. Create the project
- Click **Create**
- In the dialog, click **Create and Finish**

#### 6. Build and flash
- Build the project
- Flash it to your board
- > ⚠️ Ensure **Debug Mode** is set to `MINI` before flashing when using the Mini Simplicity Connector with the Motor Control Interface.


## Measurement and Signals

### Hall sensor signals

![Hall sensor signals](img/hall.png)

*Figure 5: Hall sensor signals*

| Channel | Color | Signal |
|--------|------|--------|
| D0 | ⚪ | HALL A |
| D1 | 🟤 | HALL B |
| D2 | 🔴 | HALL C |
| D3 | 🟠 | (HALL A) XOR (HALL B) XOR (HALL C)|

Hall sensors provide rotor position feedback for commutation.  
Each electrical cycle consists of 6 sectors, defined by the Hall signal transitions.

Using the XOR of the Hall signals increases the edge rate, enabling more accurate and responsive speed measurement compared to using a single Hall signal.

---

### PWM signals 

![PWM signals](img/pwm.png)

*Figure 6: PWM signals*

| Channel | Color | Signal |
|--------|------|--------|
| D6 | 🔵 | HALL B |
| D7 | 🟣 | (HALL A) XOR (HALL B) XOR (HALL C) |
| D0 | ⚪ | PWMHA |
| D2 | 🔴 | PWMHB |
| D4 | 🟡 | PWMHC |
| D1 | 🟤 | PWMLA |
| D3 | 🟠 | PWMLB |
| D5 | 🟢 | PWMLC |

The PWM signals drive the three-phase inverter, generating the required phase voltages for motor commutation.

---

### Complementary PWM with dead-time insertion

![Complementary PWM waveforms](img/cpwm.png)

*Figure 7: Complementary PWM waveforms*

| Channel | Color | Signal |
|--------|------|--------|
| D0 | ⚪ | PWMHA |
| D1 | 🟤 | PWMLA |

Complementary PWM is used to minimize conduction losses during current recirculation from the motor inductances.  
During the dead-time interval, the recirculating current flows through the body diode. After dead time, the current flows through the MOSFET channel, which has lower conduction losses.

This improves efficiency because the diode conducts only during dead time, while for the remaining interval the current flows through the MOSFET.

**The conduction losses can be approximated as:**

- **Diode:** P ≈ V_f · I  
  → linear, typically ~0.7–1.5 V drop  

- **MOSFET:** P ≈ I² · R_DS(on)  
  → very small if R_DS(on) is low  

**Where:**

- **P** — power loss (W)  
- **V_f** — diode forward voltage (V)  
- **I** — current through the device (A)  
- **R_DS(on)** — MOSFET on-resistance (Ω)  

The fixed PWM frequency (~30.8 kHz) and actual duty cycle (~20.35%) are shown.

---

### Phase voltages

![Phase voltages](img/voltages_3000rpm.png)

*Figure 8: Phase voltages in Normal operation mode without RC filtering*

![Phase voltages](img/voltages.png)

*Figure 9: Phase voltages in Field-Weakening operation mode with RC filtering*

| Channel | Color | Signal |
|--------|------|--------|
| D3 | 🟠 | HALL A |
| A1 | ⚪ | VSENA |
| A2 | 🟤 | VSENB |
| A3 | 🔴 | VSENC |

The phase voltages follow the six-step commutation sequence defined by the Hall signals.

The measured speed (via RTT) is approximately **2000 RPM**.  
The actual speed can be calculated from the electrical period, which is approximately **3.65114 ms**.

---

### Speed Calculation

**Given:**
- Electrical period: T = 3.65114 ms = 0.00365114 s  
- Pole pairs: p = 8  

**Formula:**
RPM = 60 / (T × p) = 7.5 / T  

**Calculation:**
RPM = 7.5 / 0.00365114 ≈ 2054  

**Result:**

👉 **Motor speed ≈ 2054 RPM**