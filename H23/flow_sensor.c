#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdint.h>

/*
I need to read a PWM using TC1 (ICP1) and interrupt to count sensor pulses, and
calculate the flow rate (liters per minute) and total water consumption (liter)
in the global variables. This should be updated every second (use overflow to do
this from last task).
*/

/*
#### Specs #####
FlowRate Q 0-30L/min
Pulse output Frequency = 6.6*Q Hz - The period of the pulse is changing! Hmmmm...
Output Pulse Duty Cycle = 50% - This can be measured and used to calculate Pulse
Frequency, which will calculate the Flowrate Q.

*/

volatile float flow_rate = 0;
volatile float water_consumed = 0;

static uint16_t ticks_per_period = 0;
volatile static uint16_t count_start = 0
volatile static uint16_t count_end = 0

void initTimer1(void){
    // ######### From previous task ##########
    TCCR1B |= ((1 << CS11) | (1 << CS10)); // Prescaler = 64
    TIMSK |= (1 << TOIE1); // Enable overflow interrupt
    // ######### From previous task ##########

    DDRE &= ~(1 << DDE0) // Configure ICP1 as input
    TCCR1B |= ((1 << ICNC1) | (1 << ICES1)); // Noise Canceler and capture on rising edge
    TIMSK |= (1 << ICF1); // Enable compare capture

    sei();
}

ISR(TIMER1_OVF_vect){
    // ######### From previous task ##########
    flag_variable = 1;
    // ######### From previous task ##########

    updateFlowRate();
    updateWaterConsumption();
}

void updateFlowRate(void){
    // Flow rate Q = 25536/(Ticks * 6.6)
    flow_rate = (65536/(((float) ticks_per_period)*6.6f));
    
}

void updateWaterConsumption(){
    water_consumed += flow_rate / 60;
}


/*
FlowRate Q 0-30L/min
Pulse output Frequency = 6.6*Q Hz
Output Pulse Duty Cycle = 50%

F_min is not specified, this can lead to some edge cases in my program... I'll just
assume that F_min = 1, and to to handle the case like so: if F<1 ignore.
F_min = 1L/min -> 6.6 Hz -> 9930 ticks period
F_max = 30L/min -> 198 Hz -> 331 ticks period

Flow rate Q = 25536/(Ticks * 6.6)
*/

ISR(TIMER1_CAPT_vect){
    count_end = TCNT1;
    ticks_per_period = count_end - count_start;
    count_start = count_end;
}

