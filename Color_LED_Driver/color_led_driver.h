#ifndef COLOR_LED_DRIVER_H
#define COLOR_LED_DRIVER_H

#include "main.h"

#define LED_RED_GPIO_Port GPIOA
#define LED_RED_Pin GPIO_PIN_2
#define LED_GREEN_GPIO_Port GPIOA
#define LED_GREEN_Pin GPIO_PIN_15
#define LED_BLUE_GPIO_Port GPIOB
#define LED_BLUE_Pin GPIO_PIN_3

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} color_t;

void color_led_set_color(color_t color);

#endif // COLOR_LED_DRIVER_H


