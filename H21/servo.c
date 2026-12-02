#include <avr/io.h>
#include <stdint.h>

#define servo_out_pin PB4

/*
Should rotate back and forth 150 Degrees

Period T = 20ms
Stop = 1500micros
Left = 1400micros
Right = 1600micros

If I already use the timer for the lidar which has a frequency = 1MHz
Period = 20 000 tics
Stop = 1 400 tics
Left = 1 500 tics
Right = 1600 tics

Implementation plan:
Use pwm mode on timer/Counter3 on pin OC3B PB4. 
*/

void servo_init(void){
    // Set up the Control Pin on


}