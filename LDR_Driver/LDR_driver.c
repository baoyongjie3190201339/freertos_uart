#include "ldr_driver.h"


GPIO_PinState get_ldr(void)
{
    GPIO_PinState ldr_state = HAL_GPIO_ReadPin(LDR_GPIO_Port, LDR_Pin);
    return ldr_state;
}






