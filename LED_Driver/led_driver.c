#include "led_driver.h"
#include "main.h"

/**
 * @brief Turns the LED on.
 *
 * This function activates the LED by setting the appropriate GPIO pin high.
 * Ensure that the LED hardware is properly initialized before calling this function.
 */
void led_on()
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
}

/**
 * @brief Turns off the LED.
 *
 * This function deactivates the LED by setting the appropriate GPIO pin to a low state.
 * Ensure that the LED hardware is properly initialized before calling this function.
 */
void led_off()
{
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
}




