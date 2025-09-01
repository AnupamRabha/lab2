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
#define SW1        (1U << 4)   // PF4

void delayMs(int n);

int main(void)
{
    SYSCTL_RCGC2_R |= 0x20;          // Enable clock for Port F
    GPIO_PORTF_LOCK_R = 0x4C4F434B;  // Unlock PF0
    GPIO_PORTF_CR_R   = 0x1F;        // Allow changes to PF0–PF4
    GPIO_PORTF_DEN_R  = 0x1F;        // Digital enable PF0–PF4
    GPIO_PORTF_DIR_R  = 0x0E;        // PF1–PF3 output, PF0 & PF4 input
    GPIO_PORTF_PUR_R  = 0x11;        // Pull-up on PF0 & PF4

    int state = 0; // 0 = Red, 1 = Green, 2 = Blue

    while(1)
    {
        if ((GPIO_PORTF_DATA & SW1) == 0x00) // SW1 pressed (active low)
        {
            delayMs(20); // debounce
        }

        if ((GPIO_PORTF_DATA & SW1) == 0x00) // confirm press
        {
            state = (state + 1) % 3;

            // Clear all LED bits, then set only the one we need
            GPIO_PORTF_DATA &= ~(RED_LED | GREEN_LED | BLUE_LED);

            if (state == 0)
                GPIO_PORTF_DATA |= RED_LED;   // Red
            else if (state == 1)
                GPIO_PORTF_DATA |= GREEN_LED; // Green
            else if (state == 2)
                GPIO_PORTF_DATA |= BLUE_LED;  // Blue

            // Wait for switch release
            while ((GPIO_PORTF_DATA & SW1) == 0x00);
            delayMs(20); // debounce release
        }
    }
}

void delayMs(int n)
{
    volatile int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < 3180; j++) {}
}
