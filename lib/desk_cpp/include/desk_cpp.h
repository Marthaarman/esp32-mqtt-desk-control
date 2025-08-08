#ifndef _DESK_CPP_H
#define _DESK_CPP_H

#include "driver/gpio.h"


#ifdef __cplusplus
    extern "C" {
#endif

void desk_cpp(uint8_t pin_up, uint8_t pin_down, uint8_t pin_joystick_x, uint8_t pin_joystick_y, uint8_t pin_joystick_sw);
void desk_cpp_up(gpio_num_t pin_up, gpio_num_t pin_down);
void desk_cpp_down(gpio_num_t pin_up, gpio_num_t pin_down);
void desk_cpp_hold(gpio_num_t pin_up, gpio_num_t pin_down);

#ifdef __cplusplus
    } 
#endif


#endif //_DESK_CPP_H