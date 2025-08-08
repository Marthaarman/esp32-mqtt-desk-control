#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "driver/adc.h"
// #include "esp_adc_cal.h"

#include "desk_cpp.h"

#define ADC_CHANNEL    ADC1_CHANNEL_0  // GPIO0 (Change based on your circuit)
#define ADC_ATTEN      ADC_ATTEN_DB_11 // 0-3.3V range on ESP32-C3
#define ADC_WIDTH      ADC_WIDTH_BIT_12 // 12-bit resolution


extern "C" {
    
    void desk_cpp_down(gpio_num_t pin_up, gpio_num_t pin_down) {
        // printf("down\n");
        gpio_set_level((gpio_num_t)pin_down, 1);
        gpio_set_level((gpio_num_t)pin_up, 0);
    }

    void desk_cpp_up(gpio_num_t pin_up, gpio_num_t pin_down) {
        // printf("up\n");
        gpio_set_level((gpio_num_t)pin_down, 0);
        gpio_set_level((gpio_num_t)pin_up, 1);
    }

    void desk_cpp_hold(gpio_num_t pin_up, gpio_num_t pin_down) {
        // printf("hold\n");
        gpio_set_level((gpio_num_t)pin_down, 0);
        gpio_set_level((gpio_num_t)pin_up, 0);
    }

    void desk_cpp(uint8_t pin_up, uint8_t pin_down, uint8_t pin_joystick_x, uint8_t pin_joystick_y, uint8_t pin_joystick_sw) {
        gpio_reset_pin((gpio_num_t)pin_down);
        gpio_reset_pin((gpio_num_t)pin_up);

        gpio_reset_pin((gpio_num_t)pin_joystick_x);
        

        vTaskDelay(100 / portTICK_PERIOD_MS);

        gpio_set_direction((gpio_num_t)pin_down, GPIO_MODE_OUTPUT);
        gpio_set_direction((gpio_num_t)pin_up, GPIO_MODE_OUTPUT);

        adc1_config_width(ADC_WIDTH);
        adc1_config_channel_atten(ADC_CHANNEL, ADC_ATTEN);

        while(true) {
            int raw_value = adc1_get_raw(ADC_CHANNEL);  // Read raw ADC value
            if (raw_value < 2000) {
                desk_cpp_down((gpio_num_t)pin_up, (gpio_num_t)pin_down);
            } else if (raw_value > 3000) {
                desk_cpp_up((gpio_num_t)pin_up, (gpio_num_t)pin_down);
            } else {
                desk_cpp_hold((gpio_num_t)pin_up, (gpio_num_t)pin_down);
            }
            vTaskDelay(100 / portTICK_PERIOD_MS);
        }
    }
}