#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdint.h>
#include "displayDriver.h"

/*
MCU = 4.194304 *10^6. TCNT1 is a 16-bit register, so in order go get 1Hz we do MCU/2^16 = 64.

The task wants me to make sure that the display is updated at 1Hz, and I can easily create
a timer that interrupts at 1Hz, but I'm not supposed to call the updateDisplay(void) function
from inside the ISR. I can use the ISR to set a flag variable, and use polling (busy waiting),
but then the rest of the program can't take long either, as this can slow down the 1Hz... Also
this would eliminate the need for the ISR, as we can just use the overflow flag as the flag
instead of creating my own variable.

But I don't understand what the task wants me to do here. We have to call updateDisplay from
the main function, and at EXACTLY 1Hz... IDK
*/

static volatile uint8_t flag_variable = 0;

void initTimer1(void){
    TCCR1B |= ((1 << CS11) | (1 << CS10)); // Prescaler = 64

    TIMSK |= (1 << TOIE1); // Enable overflow interrupt
    sei();
}

ISR(TIMER1_OVF_vect){
    flag_variable = 1;

}

main(void){
    initTimer1();

    // Main loop
    while(1){
        if(flag_variable){
            flag_variable = 0;
            updateDisplay(void);
        }
        
        // Rest of the program

    }

}