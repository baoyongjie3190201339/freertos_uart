#ifndef __BEEP_DRIVER_H__
#define __BEEP_DRIVER_H__

#define BEEP_GPIO_Port GPIOA
#define BEEP_Pin GPIO_PIN_8


void beep_on(void);
void beep_off(void);

#endif

