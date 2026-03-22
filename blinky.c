//*****************************************************************************
//
// blinky.c - Simple example that uses buttons to control LED pulse speed.
//
// This application demonstrates how to read push buttons and adjust the
// blinking rate of two LEDs accordingly. Two buttons (SW1 and SW2) are used
// to increase or decrease the LED blink speed. The LEDs are toggled at a
// rate determined by the currently selected speed level, and the speed
// can be changed on-the-fly by pressing the buttons.
//
// Copyright (c) 2009-2011 Texas Instruments Incorporated.	All rights reserved.
// Software License Agreement
// 
// Texas Instruments (TI) is supplying this software for use solely and
// exclusively on TI's microcontroller products. The software is owned by
// TI and/or its suppliers, and is protected under applicable copyright
// laws. You may not combine this software with "viral" open-source
// software in order to form a larger program.
// 
// THIS SOFTWARE IS PROVIDED "AS IS" AND WITH ALL FAULTS.
// NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT
// NOT LIMITED TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE. TI SHALL NOT, UNDER ANY
// CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL, OR CONSEQUENTIAL
// DAMAGES, FOR ANY REASON WHATSOEVER.
// 
// This is part of revision 6852 of the EK-LM3S9B92 Firmware Package.
//
//*****************************************************************************

#include "lm3s9b92.h"
#include "hw_types.h"
#include "sysctl.h"

//*****************************************************************************
//
//! \addtogroup example_list
//! <h1>Blinky (blinky)</h1>
//!
//! A very simple example that blinks the on-board LED.
//
//*****************************************************************************

//*****************************************************************************
//
// Blink the on-board LED.
//
//*****************************************************************************
#if false
int main(void)
{
		volatile unsigned long ulLoop;

		//
		// Enable the GPIO port that is used for the on-board LED.
		//
		SYSCTL_RCGC2_R = SYSCTL_RCGC2_GPIOF;

		//
		// Do a dummy read to insert a few cycles after enabling the peripheral.
		//
		ulLoop = SYSCTL_RCGC2_R;

		//
		// Enable the GPIO pin for the LED (PD0).	Set the direction as output, and
		// enable the GPIO pin for digital function.
		//
		GPIO_PORTF_DIR_R |= 0x30;
		GPIO_PORTF_DEN_R |= 0x30;

		//
		// Loop forever.
		//
		while(1)
		{
				//
				// Turn on the LED.
				//
				GPIO_PORTF_DATA_R |= 0x30;

				//
				// Delay for a bit.
				//
				for(ulLoop = 0; ulLoop < 200000; ulLoop++)
				{
				}

				//
				// Turn off the LED.
				//
				GPIO_PORTF_DATA_R &= ~(0x30);

				//
				// Delay for a bit.
				//
				for(ulLoop = 0; ulLoop < 200000; ulLoop++)
				{
				}
		}
}
#else
/*
int main(void)
{
		// Clock 
		SysCtlClockSet(SYSCTL_SYSDIV_4 | SYSCTL_USE_PLL |
									 SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);

		//
		// Enable the GPIO port that is used for the on-board LED.
		//
		SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOF;
		SysCtlDelay(100);
		GPIO_PORTF_DIR_R |= 0x30;
		GPIO_PORTF_DEN_R |= 0x30;

		GPIO_PORTF_DATA_R |= 0x20;

		while(1)
		{
			SysCtlDelay(SysCtlClockGet() / 6);
			GPIO_PORTF_DATA_R ^= 0x30;
		}
}

*/
/* EvalBot hardware (confirmed from assembly source):
   LEDs:  PF4 (left), PF5 (right)
   SW1:   PD6  active low - increase speed
   SW2:   PD7  active low - decrease speed  
*/

#define NUM_SPEEDS   5

static const unsigned long g_delays[NUM_SPEEDS] =
{
    4166666,   /* ~250ms - very slow */
    2083333,   /* ~125ms - slow      */
    833333,    /* ~50ms  - medium    */
    333333,    /* ~20ms  - fast      */
    83333,     /* ~5ms   - very fast */
};

int main(void)
{
    unsigned long ulSpeed;
    unsigned long ulDelay;
    unsigned char ucSW1Last;
    unsigned char ucSW2Last;
    unsigned char ucSW1Now;
    unsigned char ucSW2Now;

    /* Clock 50MHz */
    SysCtlClockSet(SYSCTL_SYSDIV_4 | SYSCTL_USE_PLL |
                   SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);

    /* Enable GPIOF (LEDs) and GPIOD (buttons) */
    SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOF | SYSCTL_RCGC2_GPIOD;
    SysCtlDelay(100);

    /* PF4, PF5 = LED outputs */
    GPIO_PORTF_DIR_R |=  0x30;
    GPIO_PORTF_DEN_R |=  0x30;

    /* PD6, PD7 = button inputs with pull-ups (active low) */
    GPIO_PORTD_DIR_R &= ~0xC0;    /* PD6, PD7 as input  */
    GPIO_PORTD_DEN_R |=  0xC0;    /* digital enable      */
    GPIO_PORTD_PUR_R |=  0xC0;    /* pull-up resistors   */

    ulSpeed   = 1;                 /* start at medium     */
    ucSW1Last = 0x40;              /* not pressed = high  */
    ucSW2Last = 0x80;

    GPIO_PORTF_DATA_R |= 0x10;       /* LEDs ON  */
				
    while(1)
    {
        ulDelay = g_delays[ulSpeed];

        GPIO_PORTF_DATA_R ^= 0x30;      /* LEDs OFF */
        SysCtlDelay(ulDelay);

        /* Read PD6=SW1, PD7=SW2 */
        ucSW1Now = GPIO_PORTD_DATA_R & 0x40;
        ucSW2Now = GPIO_PORTD_DATA_R & 0x80;

        /* SW1 falling edge = increase speed */
        if((ucSW1Last != 0) && (ucSW1Now == 0))
        {
            if(ulSpeed < NUM_SPEEDS - 1)
                ulSpeed++;
        }

        /* SW2 falling edge = decrease speed */
        if((ucSW2Last != 0) && (ucSW2Now == 0))
        {
            if(ulSpeed > 0)
                ulSpeed--;
        }

        ucSW1Last = ucSW1Now;
        ucSW2Last = ucSW2Now;
    }
}
#endif