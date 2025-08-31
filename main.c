#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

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
        int sw1 = (GPIO_PORTF_DATA_R & 0x10) == 0; // SW1 pressed if PF4 = 0
        int sw2 = (GPIO_PORTF_DATA_R & 0x01) == 0; // SW2 pressed if PF0 = 0

        if (sw1 && sw2)
        {
            GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0E) | 0x06; // PF1+PF2 = Purple
        }
        else if (sw1)
        {
            GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0E) | 0x02; // PF1 = Red
        }
        else if (sw2)
        {
            GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0E) | 0x04; // PF2 = Blue
        }
        else
        {
            GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0E); // All LEDs OFF
        }
    }
}
