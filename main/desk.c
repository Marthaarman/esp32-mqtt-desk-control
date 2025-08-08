/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "desk_cpp.h"


#define PIN_UP 20
#define PIN_DOWN 7
#define PIN_JOYSTICK_X 1
#define PIN_JOYSTICK_Y 2
#define PIN_JOYSTICK_BUTTON 3

void app_main(void)
{
    
    desk_cpp(PIN_UP, PIN_DOWN, PIN_JOYSTICK_X, PIN_JOYSTICK_Y, PIN_JOYSTICK_BUTTON);
    
    printf("Restarting now.\n");
    fflush(stdout);
    esp_restart();
}
