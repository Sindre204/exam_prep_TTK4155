#include <avr/io.h>
#include <stdint.h>

/*
Pulse 88 kHz 50% dutycycle
Min 1 pulse
Max 4095 pulses

Use PA0 to power the sensor.
1 Hz measurement


*/

/*
I've never used the analog comparator before, lets see how it works:

Compares the input values between positive AIN0 and negative AIN1. When
the voltage V is higher on AIN0 ACO is set (Analog Comparator Output, flag?).
This can trigger an interrupt (ANALOG_COMP_vect). Can be triggered on rise,
fall or toggle.


*/

/* Shunt resistor value
I don't really understand how to calculate this, as I all the info I get
is the voltage and current. I assume that the shunt resistor is the resistor
connected to GNS right before the COMP pin. And I assume that the resistor should
Steal almost all of the current as to not damage the input, so the ohm should
be quite low. Couldn't find anything in the ATMEGA162 datasheet, so I'm 
simply guessing 120 Ohm.

*/


float water_temperature = 0;

volatile static uint16_t pulse_count_unstable = 0;
volatile static uint16_t pulse_count = 0;

volatile static uint16_t pulse_train_start = 0;
volatile static uint16_t pulse_train_end = 0;

void initTimer1(void){


}


void initAComp(void){ // Assumes initTimer1() has been run first.
    DDRA |= (1 << DDA0); 
    PORTA |= (1 << PORTA0); // Turn sensor on
    _delay_ms(54);

    // Analog comparator PB3?
    DDRB &= ~(1 << DDB3); // Configure PB3 as input
    // TODO: Disable pullup resistor PB3? Hmmmmm don't kow

    ACSR |= (1 << ACIE); // Enable analog Comparator Interrupt
    ACSR |= ((1 << ACIS0) | (1 << ACIS1)); // Comparator interrupt on Rising
    // TODO: Enable bandgap? Hmmmmmmmm dont know
    // s. 196
}

ISR(ANALOG_COMP_vect){
    /*
    Works by counting the pulses, which we can use this to calculate the temperature.

    Info;
    f = 88 kHz
    1 pulse = 0.0625 Celsius

    The problem now is how do I know when the pulse interval is finished? I can use the
    fact that a pulse-train has a period of 104ms = 6815 ticks. So if the time between each
    pulse is more than (6815 - longest puls train) = (6815 - 3050) = 3755 ticks, then we
    know we are in a new pulse-train. I'm adding a buffer, so lets just say 2000 ticks
    */

    pulse_train_end = TCNT1;

    
    if (is_new_pulse()){
        pulse_count = pulse_count_unstable;
        pulse_count_unstable = 1;
    }
    else{
        pulse_count_unstable++;
    }

    pulse_train_start = pulse_train_end;

}

uint8_t is_new_pulse(void){
    if ((pulse_train_end - pulse_train) < 2000){
        return 0;
    }
    return 1;

}

ISR(TIMER1_COMP_vect){
    calculateTemperature();
}

void calculateTemperature(void){
    water_temperature = (((float)pulse_count)/4096)*256 - 50;
}

