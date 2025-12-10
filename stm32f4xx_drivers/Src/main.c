/*
 * main.c
 *
 *  Created on: Dec 10, 2025
 *      Author: ADMIN
 */


#include "stm32f401xx.h"

int main(void)
{
	return 0;
}


void EXTI0_IRQHandler(void)
{
	// handle the interrupt
	GPIO_IRQHandling(0);
}
