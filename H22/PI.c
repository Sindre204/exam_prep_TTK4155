#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupts.h>
#include "servo.c"

#define pwm_resolution 488

// ref_angle

#define Kp 5
#define Ki 1

/*
If we assume that the servo was implemented correctly, we can use
the fact that the 50Hz pwm for control is the same as the 50Hz now
for updating the PI-controller.

PI-Controller
I'm discretizising u(t) = Kp(r-x)+KiS(r-x)dt using Forwards Euler,
getting: Nope, no idea. I don't know how to make a continous controller
discrete. maybe something like: u[k] = Kp*e[k] + Ki*Sum(e[k])
*/

static volatile uint16_t servo_pwm_counter = 0;
static float sum_e = 0;

ISR(TIMER1_OVERFLOW_vect){
    sum_e = ref_angle - getServoAngle();
    if (servo_pwm_counter++ < 488){return;}

    servo_pwm_counter = 0;
    float u = calculateU(void);
    setServoSpeed((int16_t) u);
}

uint16_t calculateU(void){
    float e = ref_angle - getServoAnlge();
    return Kp*e + Ki*sum_e

}


