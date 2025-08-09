#ifndef __LDR_DRIVER_H__
#define __LDR_DRIVER_H__

#include "main.h"

#define LDR_GPIO_Port GPIOB
#define LDR_Pin GPIO_PIN_11

GPIO_PinState get_ldr(void);

#endif

