/*
 * stm32f401xx_gpio_driver.c
 *
 *  Created on: Dec 3, 2025
 *      Author: ADMIN
 */


#include "stm32f401xx_gpio_driver.h"
#include "stm32f401xx.h"


/*
 *	Peripheral clock setup
 */

/*****************************************************************
 * @fn						- GPIO_PeriClockControl
 *
 *
 * @brief					- This function enables or disables peripheral clock for the given GPIO port
 *
 * @param[in]				- base address of the gpio peripheral
 * @param[in]				- ENABLE or DISABLE macros
 * @param[in]				-
 *
 *
 * @return					- none
 *
 *
 * @Note					- none

 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		if(pGPIOx == GPIOA){
			GPIOA_PCLK_EN();
		} else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_EN();
		}else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_EN();
		}else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_EN();
		}else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_EN();
		}else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
	}else
	{
		if(pGPIOx == GPIOA){
			GPIOA_PCLK_DI();
		} else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_DI();
		}else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_DI();
		}else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_DI();
		}else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_DI();
		}else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_DI();
		}
	}
}


/*
 *	Init and De-Init
 */
/*****************************************************************
 * @fn						- GPIO_Init
 *
 *
 * @brief					- This function initalizes the given GPIO port and GPIO pin (mode, speed, pullup or pulldown setings, output type, alternate func)
 *
 * @param[in]				- pointer to a structure that contains all info about GPIO port
 * @param[in]				-
 * @param[in]				-
 *
 *
 * @return					- none
 *
 *
 * @Note					- none

 */

void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	uint32_t temp = 0;
	// 1.CONFIGURE THE MODE OF GPIO PIN

	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG )
	{
		temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~( 0x03 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // Clear two bits by doing AND operation with 0x03 ~(11) binary
		pGPIOHandle->pGPIOx->MODER |= temp; // setting

	} else{

		// Interrupt mode
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_INT_FT )
		{
			//1. Configure the falling trigger selection register (FTSR)
			EXTI->FTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->RTSR &= ~( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

		}else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_INT_RT )
		{
			//2. Configure the rising trigger selection register(RTSR)
			EXTI->RTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR &= ~( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_INT_RFT )
		{
			//3. Configure both FTSR and RTSR
			EXTI->RTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}


		// Configure the GPIO port selection in SYSCFG_EXTICR
		uint8_t temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4;
		uint8_t temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);


		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] = (portcode << (temp2 * 4));

		// Enable the EXTI interrupt delivery using IMR
		EXTI->IMR |= ( 1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	}

	temp = 0;

	// 2.CONFIGURE THE speed
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~( 0x03 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // Clear two bits by doing AND operation with 0x03 ~(11) binary
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;


	temp = 0;
	// 3.CONFIGURE THE PUPD settings
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << ( 2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~( 0x03 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // Clear two bits by doing AND operation with 0x03 ~(11) binary
	pGPIOHandle->pGPIOx->PUPDR |= temp;

	temp = 0;

	// 4.CONFIGURE THE output type settings
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~( 0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber); // Clear 1 bit by doing AND operation with 0x3 ~(1) binary
	pGPIOHandle->pGPIOx->OTYPER |= temp;


	// 5.CONFIGURE THE alt functionality
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
	{
		// Configure alternate functionality mode
		uint8_t temp1 = 0; // Index that determines which AFR register we need, AFR[temp1]
		uint8_t temp2 = 0; // number multiplied by 4 to determine from which bit we need to change

		temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
		temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;
		pGPIOHandle->pGPIOx->AFR[temp1] &= ~( 0xF << ( 4 * temp2 )); // Clear 4 bits by doing AND operation with 0xF ~(1111) binary
		pGPIOHandle->pGPIOx->AFR[temp1] |= pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << ( 4 * temp2 );

	}

}


/*****************************************************************
 * @fn						- GPIO_DInit
 *
 *
 * @brief					- This function RESETS all the registers of a GPIO port
 *
 * @param[in]				- pointer to a structure that contains all info about GPIO port (base address of GPIO port)
 * @param[in]				-
 * @param[in]				-
 *
 *
 * @return					- none
 *
 *
 * @Note					- none

 */

void GPIO_DInit(GPIO_RegDef_t *pGPIOx)
{
	if(pGPIOx == GPIOA){
		GPIOA_REG_RESET();
	} else if(pGPIOx == GPIOB)
	{
		GPIOB_REG_RESET();
	}else if(pGPIOx == GPIOC)
	{
		GPIOC_REG_RESET();
	}else if(pGPIOx == GPIOD)
	{
		GPIOD_REG_RESET();
	}else if(pGPIOx == GPIOE)
	{
		GPIOE_REG_RESET();
	}else if(pGPIOx == GPIOH)
	{
		GPIOH_REG_RESET();
	}
}


/*
 *	Data read and write
 */
/*****************************************************************
 * @fn						- GPIO_ReadFromInputPin
 *
 *
 * @brief					- Reads the info from input pin
 *
 * @param[in]				- pointer to a structure that contains all info about GPIO port (base address of GPIO port)
 * @param[in]				- The number of a pin of corresponding port to read from
 * @param[in]				-
 *
 *
 * @return					- Value that was read from pin. 0 or 1
 *
 *
 * @Note					- none

 */

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}

/*****************************************************************
 * @fn						- GPIO_ReadFromInputPort
 *
 *
 * @brief					- Reads the info from input PORT
 *
 * @param[in]				- pointer to a structure that contains all info about GPIO port (base address of GPIO port)
 * @param[in]				-
 * @param[in]				-
 *
 *
 * @return					- 16 bit Value that was read from PORT
 *
 *
 * @Note					- none

 */

uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
	value = (uint16_t)( pGPIOx->IDR );
	return value;
}

/*****************************************************************
 * @fn						- GPIO_WriteToOutputPin
 *
 *
 * @brief					- Writes the Value to output pin
 *
 * @param[in]				- pointer to a structure that contains all info about GPIO port (base address of GPIO port)
 * @param[in]				- The exact pin to write to
 * @param[in]				- Value which we write to pin
 *
 *
 * @return					- none
 *
 *
 * @Note					- none

 */

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t Value)
{
	if(Value == GPIO_PIN_SET)
	{
		// write 1 to the output data register at the bit field corresponding to the pin number
		pGPIOx->ODR |= ( 1 << PinNumber );
	} else{
		// write 0
		pGPIOx->ODR &= ~( 1 << PinNumber );
	}
}

/*****************************************************************
 * @fn						- GPIO_WriteToOutputPort
 *
 *
 * @brief					- Writes the Value to output PORT
 *
 * @param[in]				- pointer to a structure that contains all info about GPIO port (base address of GPIO port)
 * @param[in]				- 16 bit Value which we write to Port
 * @param[in]				-
 *
 *
 * @return					- none
 *
 *
 * @Note					- none

 */

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value)
{
	pGPIOx->ODR = Value;
}


/*****************************************************************
 * @fn						- GPIO_ToggleOutputPin
 *
 *
 * @brief					- Toggles the value of the pin
 *
 * @param[in]				- pointer to a structure that contains all info about GPIO port (base address of GPIO port)
 * @param[in]				- Number of pin to toggle
 * @param[in]				-
 *
 *
 * @return					- none
 *
 *
 * @Note					- none

 */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	pGPIOx->ODR ^= (1 << PinNumber);
}

/*
 *	IRQ Configuration and ISR handling
 */

void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority)
{
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;


	uint8_t shift_amount = ( 8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR + iprx ) |= ( IRQPriority << shift_amount);
}

void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		if(IRQNumber <= 31)
		{
			// Program ISER0 register
			*NVIC_ISER0 |= ( 1 << IRQNumber );

		} else if( IRQNumber > 31 && IRQNumber < 64) // 32 to 63
		{
			// Program ISER1  register
			*NVIC_ISER1 |= ( 1 << (IRQNumber % 32) );

		}else if( IRQNumber > 64 && IRQNumber < 96 ) // 64 to 95
		{
			// Program ISER2  register
			*NVIC_ISER2 |= ( 1 << (IRQNumber % 64) );
		}
	}else
	{
		if(IRQNumber <= 31)
		{
			// Program ICER0 register
			*NVIC_ICER0 |= ( 1 << IRQNumber );

		} else if( IRQNumber > 31 && IRQNumber < 64) // 32 to 63
		{
			// Program ICER1  register
			*NVIC_ICER1 |= ( 1 << (IRQNumber % 32) );

		}else if( IRQNumber > 64 && IRQNumber < 96 ) // 64 to 95
		{
			// Program ICER1  register
			*NVIC_ICER2 |= ( 1 << (IRQNumber % 32) );
		}
	}

}

/*****************************************************************
 * @fn						- GPIO_IRQHandling
 *
 *
 * @brief					- implements the logic for ISR (interrupt service routine)
 *
 * @param[in]				- Number of pin where interrupt happened
 * @param[in]				-
 * @param[in]				-
 *
 *
 * @return					- none
 *
 *
 * @Note					- none

 */
void GPIO_IRQHandling(uint8_t PinNumber)
{
	// clear the EXTI pr register corresponding to the pin number
	if(EXTI->PR & ( 1 << PinNumber ))
	{
		// clear
		EXTI->PR |= ( 1 << PinNumber );
	}
}


