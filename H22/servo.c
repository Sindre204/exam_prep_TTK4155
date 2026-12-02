#include <stdint.h>
#include <avr/io.h>
#include <acr/interrupts.h>

#define SERVO_STOP 1500
#define SERVO_LEFT 1400
#define SERVO_RIGHT 1600

#define pwm_resolution 488

// PWM Control
static volatile uint16_t servo_pwm_counter = 0;
static uint8_t dutycycle = 37;

// PWM Feedback
static volatile uint16_t feedback_end = 0;
static volatile uint16_t feedback_start = 0;
static volatile int8_t position_percentage = -1;

/*
MCU CLK = 12.8 MHz
Use T/C1, Prescaler = 8
*/

/*
Servo description

PWM Control
50Hz PWM, way to slow for the clock at 1.6MHz controlling the T/C1. I will therefore use 
interrupts and an external counter, and use that as my clock.
Left = 1400micros = 34
Right = 1600micros = 39
Stop = 1500micros = 37

PWM Feedback
Period = 1.1ms. This correspoonds to approximately 29 ticks on the servo_pwm_counter. The
resolution here is starting to drop a ton, but I don't have time to think of handling this
a better way. The angular position is linear from 3% to 97% equaling 0 and 360 rotation.

I'm now later understanding that if I use CTC to clear on a a lower nomber instead of max I 
can increase the resolution drastically. Will do this if time. (This was implemented: NO)
*/

void Timer1_init(void){
    // Set up logic for output
    TCCR1B |= (1 << CS11); // Prescaler = 8
    TIMSK |= (1 << TOIE1);// Enable timer1 overflow flag

    // Set up logic for input
    DDRE &= ~(1 << PE0); // ICP1 (PE0) input feedback
    TIMSK |= (1 << TICIE1); // Enable ICIE Flag

    sei(); // Enable global interrupts
    DDRE |= (1 << PE2); // OC1B as output
}

ISR(TIMER1_OVERFLOW_vect){
    if (servo_pwm_counter++ >= 488){ // End of dutycycle, set to high and reset counter
        servo_pwm_counter = 0;
        PORTE |= (1 << PE2);
    }
    else if (servo_pwm_counter == dutycycle){ // End of active part of dutycycle, set low
        PORTE &= ~(1 << PE2);
    }
}


ISR(TIMER1_CAPT_vect){
    uint16_t temp = servo_pwm_counter;
    
    if (PINE0 == 0){ // Dutycycle finished, calculate position
        feedback_end = temp;
        dutycycle_percentage = (feedback_end - feedback_Start)*100 / (29);
    }

    else if (PINE0 = 1){ // Dutycycle start
        feedback_start = temp;
    }
}


void setServoSpeed(int16_t servospeed){
    /*
    Servo speed is in the following resolutions:
    Left: slow = 32, fast = 36
    Right: slow = 37, fast = 42
    Stop = 37. I see here that it is critical to increase the resolution. Still I will see if I have the time.
    */
    
    // Im assuming that the servospeed here is meant to reflect the microseconds that the period will be high.
    dutycycle = (servospeed * resolution)/(200000); // There is an edge case here with my current logic if I set down the speed and the counter is inbetween the tics.
    // TODO: Handle edge case jumping over the timer
    // TODO: Clamp the output here so that it doest not go beyond the range.
}


float getServoAngle(void){
    if (position_percentage < 0){return -1;}
    return ((float)((int) position_percentage))*3.6; 
}

void setServoMidPos(void){
    // First check if left or right, then set speed and wait for angle to be 180.
    int16_t servospeed = 1500;
    float angle = getServoAngle();

    if ((angle <= 185) && (angle >= 175)){return;}

    else if (angle > 185){setServoSpeed(SERVO_LEFT);}
    else{setServoSpeed(SERVO_RIGHt);}

    while(!((angle <= 185) && (angle >= 175))){
        angle = getServoAngle();
    }
    setServoSpeed(SERVO_STOP);
    return;
}