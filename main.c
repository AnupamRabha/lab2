#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

// ==========================
// Custom Macros
// ==========================
#define GPIO_PORTF_BASE   0x40025000
#define GPIO_PORTF_DATA   (*((volatile uint32_t *)(GPIO_PORTF_BASE + 0x3FC)))

// LED bit masks
#define RED_LED    (1U << 1)   // PF1
#define BLUE_LED   (1U << 2)   // PF2
#define GREEN_LED  (1U << 3)   // PF3

// Switch bit masks
#define SW2        (1U << 0)   // PF0
#define SW1        (1U << 4)   // PF4

int main(void)
{
    // Enable clock for Port F
    SYSCTL_RCGC2_R |= 0x20;

    // Unlock PF0
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R   = 0x1F;   // Allow changes on PF0–PF4

    // Digital enable PF0–PF4
    GPIO_PORTF_DEN_R  = 0x1F;

    // Set direction: PF1, PF2, PF3 -> output (LEDs), PF0 & PF4 -> input (switches)
    GPIO_PORTF_DIR_R  = 0x0E;

    // Enable pull-ups on PF0 & PF4 (SW2 and SW1)
    GPIO_PORTF_PUR_R  = 0x11;

    while (1)
    {
        // Read switches (active low)
        int sw1 = ((GPIO_PORTF_DATA & SW1) == 0); // SW1 pressed if PF4 = 0
        int sw2 = ((GPIO_PORTF_DATA & SW2) == 0); // SW2 pressed if PF0 = 0

        if (sw1 && sw2)
        {
            // Purple = Red + Blue
            GPIO_PORTF_DATA = (GPIO_PORTF_DATA & ~(RED_LED | BLUE_LED | GREEN_LED)) | (RED_LED | BLUE_LED);
        }
        else if (sw1)
        {
            GPIO_PORTF_DATA = (GPIO_PORTF_DATA & ~(RED_LED | BLUE_LED | GREEN_LED)) | RED_LED;
        }
        else if (sw2)
        {
            GPIO_PORTF_DATA = (GPIO_PORTF_DATA & ~(RED_LED | BLUE_LED | GREEN_LED)) | BLUE_LED;
        }
        else
        {
            // Turn OFF all LEDs
            GPIO_PORTF_DATA &= ~(RED_LED | BLUE_LED | GREEN_LED);
        }
    }
}
