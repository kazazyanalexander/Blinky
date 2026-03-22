# Blinky - LED Control with Push Buttons

A simple embedded firmware project for the **Texas Instruments LM3S9B92** microcontroller that demonstrates reading push buttons and controlling LED blink rates. The project uses two buttons to adjust the blinking speed of two onboard LEDs, providing a hands-on example of GPIO input/output, button debouncing, and real-time speed control.

## Features

- **Two LEDs** (PF4 and PF5) that toggle simultaneously
- **Two push buttons** (SW1 on PD6, SW2 on PD7) to control blink speed:
  - SW1: Increase blink speed
  - SW2: Decrease blink speed
- **Five predefined speed levels** ranging from very slow to very fast:
  - Level 0: ~250ms (very slow)
  - Level 1: ~125ms (slow)
  - Level 2: ~50ms (medium - default)
  - Level 3: ~20ms (fast)
  - Level 4: ~5ms (very fast)
- **Edge detection** for reliable button press handling
- **Pull-up resistors** configured for active-low buttons

## Hardware Requirements

- **Microcontroller**: Texas Instruments LM3S9B92 (Stellaris/Energetic ARM Cortex-M3)
- **Development Board**: EK-LM3S9B92 evaluation kit (or compatible board)
- **Components**:
  - 2x LEDs (connected to PF4 and PF5)
  - 2x Push buttons (connected to PD6 and PD7, active low with pull-ups)

### Pin Connections

| Component | Pin | Configuration |
|-----------|-----|---------------|
| LED Left  | PF4 | Output, active high |
| LED Right | PF5 | Output, active high |
| SW1 (Speed+) | PD6 | Input, pull-up, active low |
| SW2 (Speed-) | PD7 | Input, pull-up, active low |

## Software Requirements

- **IDE**: Keil MDK-ARM (uVision) or any ARM Cortex-M3 compatible toolchain
- **Driver Library**: TI StellarisWare driverlib (provided in the project)
- **System Clock**: Configured for 50MHz using PLL with 16MHz crystal

## Project Structure

```
Blinky/
├── blinky.c          # Main application source code
├── blinky.ld         # Linker script
├── Blinky.uvprojx    # Keil uVision project file
├── Blinky.uvoptx     # Keil uVision options
├── driverlib/        # StellarisWare driver library
│   ├── cpu.c/h       # CPU control functions
│   ├── interrupt.c/h # Interrupt handling
│   ├── sysctl.c/h    # System control (clock, etc.)
│   └── debug.h       # Debug utilities
├── inc/              # Hardware header files
│   ├── lm3s9b92.h    # LM3S9B92 register definitions
│   ├── hw_ints.h     # Interrupt assignments
│   ├── hw_nvic.h     # NVIC definitions
│   ├── hw_sysctl.h   # System control definitions
│   └── hw_types.h    # Common hardware types
├── RTE/              # Runtime environment (CMSIS, etc.)
├── Objects/          # Compiled object files
├── Listings/         # Assembly listings
└── .gitignore        # Git ignore file
```

## Getting Started

### 1. Clone the Repository
```bash
git clone https://github.com/kazazyanalexander/Blinky.git
cd Blinky
```

### 2. Open the Project
- Launch **Keil uVision** (version 5 )
- Open `Blinky.uvprojx` from the project directory

### 3. Build the Project
- Press **F7** or click **Build** to compile the code
- Ensure no errors are reported in the build output

### 4. Program the Microcontroller
- Connect your LM3S9B92 board via JTAG or USB debug interface
- Click **Load** (F8) to flash the firmware to the device

### 5. Run the Application
- Press the **Reset** button on the board or restart the debugger
- Observe the LEDs blinking at the default medium speed
- Press **SW1** to increase blink speed
- Press **SW2** to decrease blink speed

## Code Overview

### Main Function
The `main()` function initializes the system, configures GPIO pins, and enters an infinite loop that toggles the LEDs and monitors button presses.

### Key Components

#### Speed Levels
```c
static const unsigned long g_delays[NUM_SPEEDS] = {
    4166666,   /* ~250ms - very slow */
    2083333,   /* ~125ms - slow      */
    833333,    /* ~50ms  - medium    */
    333333,    /* ~20ms  - fast      */
    83333,     /* ~5ms   - very fast */
};
```

#### Button Handling
- **Edge detection**: Buttons are only registered on falling edge (press)
- **Pull-up configuration**: Buttons are active-low (pressed = 0)
- **Debouncing**: Basic debouncing via timing (button state changes only on stable press)

#### System Clock
The system clock is configured for **50MHz** using:
```c
SysCtlClockSet(SYSCTL_SYSDIV_4 | SYSCTL_USE_PLL |
               SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);
```

## Customization

### Adding More Speed Levels
1. Update `NUM_SPEEDS` define
2. Add new delay values to `g_delays` array
3. Ensure `ulSpeed` index stays within bounds

### Changing LED Pins
Modify the GPIO port and pin masks in the initialization section:
```c
GPIO_PORTF_DIR_R |= 0x30;  // PF4 and PF5
GPIO_PORTF_DEN_R |= 0x30;
```

### Changing Button Pins
Update GPIO port and pin masks for PD6 and PD7:
```c
GPIO_PORTD_DIR_R &= ~0xC0;    // PD6, PD7 as input
GPIO_PORTD_DEN_R |=  0xC0;    // Digital enable
GPIO_PORTD_PUR_R |=  0xC0;    // Pull-up resistors
```

## Troubleshooting

| Problem | Possible Solution |
|---------|-------------------|
| LEDs don't blink | Check power supply, verify GPIO pin assignments, ensure clock configuration is correct |
| Buttons don't respond | Verify pull-up resistors are enabled, check button connections, verify active-low logic |
| Compilation errors | Ensure all driverlib files are present, check include paths in Keil project |
| Speed changes are erratic | Button debouncing might need adjustment, check for mechanical switch bounce |

## License

This project is based on Texas Instruments example code. The original copyright and license terms apply:

Copyright (c) 2009-2011 Texas Instruments Incorporated. All rights reserved.
Software is provided "AS IS" with no warranties.

## References

- [LM3S9B92 Datasheet](https://www.ti.com/product/LM3S9B92)
- [StellarisWare Documentation](https://www.ti.com/tool/SW-LM3S)
- [ARM Cortex-M3 Technical Reference Manual](https://developer.arm.com/documentation/ddi0337/e)

## Author

Alexander KAZAZYAN

## Acknowledgments

- Texas Instruments for the Stellaris microcontroller family
- ARM for the Cortex-M3 architecture

---

**Note**: This project is designed for educational purposes and demonstrates fundamental embedded systems concepts including GPIO control, button input handling, and real-time system loops.
```
