#include <stdio.h>
#include <string.h>
#include "uart_driver.h"


extern struct UART_Device g_uart1_dev;
//extern struct UART_Device g_uart4_dev;

static struct UART_Device *g_uart_devices[] = {&g_uart1_dev};


struct UART_Device *GetUARTDevice(char *name)
{
	int i = 0;
	for (i = 0; i < sizeof(g_uart_devices)/sizeof(g_uart_devices[0]); i++)
	{
		if (!strcmp(name, g_uart_devices[i]->name))
			return g_uart_devices[i];
	}
	
	return NULL;
}




