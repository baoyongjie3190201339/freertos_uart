#include "color_led_driver.h"

static void set_led_color(uint8_t red, uint8_t green, uint8_t blue)
{
    // Set the color of the LED
    HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, (GPIO_PinState)!red);
    HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, (GPIO_PinState)!green);
    HAL_GPIO_WritePin(LED_BLUE_GPIO_Port, LED_BLUE_Pin, (GPIO_PinState)!blue);
    // This is a placeholder function. The actual implementation will depend on the hardware.
}

void color_led_set_color(color_t color)
{
    set_led_color(color.red, color.green, color.blue);
}



