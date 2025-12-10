/*
 * stm32f401xx.h
 *
 *  Created on: Dec 2, 2025
 *      Author: ADMIN
 */

#ifndef INC_STM32F401XX_H_
#define INC_STM32F401XX_H_

#include <stdint.h>


/***************************************** START: Processor specific details ******************************************************/
/*
 * ARM Cortex M4 Processor NVIC ISERx Register addresses
 */

#define NVIC_ISER0				( (volatile uint32_t*)0xE000E100 )
#define NVIC_ISER1				( (volatile uint32_t*)0xE000E104 )
#define NVIC_ISER2				( (volatile uint32_t*)0xE000E108 )
#define NVIC_ISER3				( (volatile uint32_t*)0xE000E10C )

/*
 * ARM Cortex M4 Processor NVIC ICERx Register addresses
 */
#define NVIC_ICER0				( (volatile uint32_t*)0xE000E180 )
#define NVIC_ICER1				( (volatile uint32_t*)0xE000E184 )
#define NVIC_ICER2				( (volatile uint32_t*)0xE000E188 )
#define NVIC_ICER3				( (volatile uint32_t*)0xE000E18C )

/*
 * ARM Cortex M4 Processor Priority Register address calculation
 */
#define NVIC_PR_BASE_ADDR		( (volatile uint32_t*)0xE000E400 )


#define NO_PR_BITS_IMPLEMENTED	4

#define FLASH_BASEADDR  		0x08000000U /*Base address of flash memory */
#define SRAM_BASEADDR			0x20000000U /*Base address of SRAM memory  */
#define SRAM 				 	SRAM_BASEADDR
#define ROM 					0x1FFF0000U //system memory


/* AHBx and APBx Bus peripheral base addresses */

#define PERIPH_BASE			    0x40000000U
#define APB1PERIPH_BASEADDR		PERIPH_BASE
#define APB2PERIPH_BASEADDR		0x40010000U
#define AHB1PERIPH_BASEADDR		0x40020000U
#define AHB2PERIPH_BASEADDR		0x50000000U


/* Base adrdresses of all peripherals hanging on AHB1 bus*/

#define GPIOA_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR			(AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOH_BASEADDR			(AHB1PERIPH_BASEADDR + 0x1C00)
#define RCC_BASEADDR			(AHB1PERIPH_BASEADDR + 0x3800)

/* Base adrdresses of all peripherals hanging on APB1 bus*/
#define I2C1_BASEADDR			(APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR			(APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR			(APB1PERIPH_BASEADDR + 0x5C00)
#define SPI2_BASEADDR			(APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR			(APB1PERIPH_BASEADDR + 0x3C00)
#define USART2_BASEADDR			(APB1PERIPH_BASEADDR + 0x4400)

/* Base adrdresses of all peripherals hanging on APB2 bus*/
#define EXTI_BASEADDR			(APB2PERIPH_BASEADDR + 0x3C00)
#define USART1_BASEADDR			(APB2PERIPH_BASEADDR + 0x1000)
#define USART6_BASEADDR			(APB2PERIPH_BASEADDR + 0x1400)
#define SPI1_BASEADDR			(APB2PERIPH_BASEADDR + 0x3000)
#define SYSCFG_BASEADDR			(APB2PERIPH_BASEADDR + 0x3800)


/**************************************peripheral register definiton structures ********************************************/

typedef struct
{
	volatile uint32_t MODER;		/* Address ofset : 0x00 */
	volatile uint32_t OTYPER;		/* Address ofset : 0x04 */
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFR[2]; 		/* AFR[0] : Alternate Function Low register ;  AFR[1] : Alternate Function HIGH register ;*/
} GPIO_RegDef_t;


typedef struct
{
	volatile uint32_t CR;			/* Address ofset : 0x00 */
	volatile uint32_t PLLCFGR;		/* Address ofset : 0x04 */
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t AHB1RSTR;
	volatile uint32_t AHB2RSTR;
	uint32_t RESERVED0[2];
	volatile uint32_t APB1RSTR;
	volatile uint32_t APB2RSTR;
	uint32_t RESERVED1[2];
	volatile uint32_t AHB1ENR;
	volatile uint32_t AHB2ENR;
	uint32_t RESERVED2[2];
	volatile uint32_t APB1ENR;
	volatile uint32_t APB2ENR;
	uint32_t RESERVED3[2];
	volatile uint32_t AHB1LPENR;
	volatile uint32_t AHB2LPENR;
	uint32_t RESERVED4[2];
	volatile uint32_t APB1LPENR;
	volatile uint32_t APB2LPENR;
	uint32_t RESERVED5[2];
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
	uint32_t RESERVED6[2];
	volatile uint32_t SSCGR;
	volatile uint32_t PLLI2SCFGR;
	uint32_t RESERVED7;
	volatile uint32_t DCKFGR;
} RCC_RegDef_t;


typedef struct
{
	volatile uint32_t IMR;			/* Address ofset : 0x00 */
	volatile uint32_t EMR;			/* Address ofset : 0x04 */
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWILER;
	volatile uint32_t PR;
}EXTI_RegDef_t;


typedef struct
{
	volatile uint32_t MEMRMP;		/* Address ofset : 0x00 */
	volatile uint32_t PMC;			/* Address ofset : 0x04 */
	volatile uint32_t EXTICR[4];
	volatile uint32_t CMPCR;
}SYSCFG_RegDef_t;

/* peripheral definitons ( Peripheral base addresses typecasted to xxx_RegDef_t ) */

#define GPIOA 					((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB 					((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC 					((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD 					((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE 					((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOH 					((GPIO_RegDef_t*)GPIOH_BASEADDR)

#define RCC 					((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI					((EXTI_RegDef_t*)EXTI_BASEADDR)

#define SYSCFG					((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

/* Clock enable macros for GPIOx peripherals */

#define GPIOA_PCLK_EN()			(RCC->AHB1ENR |= ( 1 << 0 )) /* Change 0 bit in AHB1ENR reg. to 1 to enable GPIOA clock*/
#define GPIOB_PCLK_EN()			(RCC->AHB1ENR |= ( 1 << 1 )) /* Change 1 bit in AHB1ENR reg. to 1 to enable GPIOB clock*/
#define GPIOC_PCLK_EN()			(RCC->AHB1ENR |= ( 1 << 2 )) /* Change 2 bit in AHB1ENR reg. to 1 to enable GPIOC clock*/
#define GPIOD_PCLK_EN()			(RCC->AHB1ENR |= ( 1 << 3 )) /* Change 3 bit in AHB1ENR reg. to 1 to enable GPIOD clock*/
#define GPIOE_PCLK_EN()			(RCC->AHB1ENR |= ( 1 << 4 )) /* Change 4 bit in AHB1ENR reg. to 1 to enable GPIOE clock*/
#define GPIOH_PCLK_EN()			(RCC->AHB1ENR |= ( 1 << 7 )) /* Change 7 bit in AHB1ENR reg. to 1 to enable GPIOH clock*/

/* Clock enable macros for I2Cx peripherals */

#define I2C1_PCLK_EN()			(RCC->APB1ENR |= ( 1 << 21 ))
#define I2C2_PCLK_EN()			(RCC->APB1ENR |= ( 1 << 22 ))
#define I2C3_PCLK_EN()			(RCC->APB1ENR |= ( 1 << 23 ))

/* Clock enable macros for SPIx peripherals */

#define SPI1_PCLK_EN()			(RCC->APB2ENR |= ( 1 << 12 ))
#define SPI2_PCLK_EN()			(RCC->APB1ENR |= ( 1 << 14 ))
#define SPI3_PCLK_EN()			(RCC->APB1ENR |= ( 1 << 15 ))
#define SPI4_PCLK_EN()			(RCC->APB2ENR |= ( 1 << 13 ))

/* Clock enable macros for USARTx peripherals */

#define USART1_PCLK_EN()		(RCC->APB2ENR |= ( 1 << 4 ))
#define USART2_PCLK_EN()		(RCC->APB1ENR |= ( 1 << 17 ))
#define USART6_PCLK_EN()		(RCC->APB2ENR |= ( 1 << 5 ))

/* Clock enable macros for SYSCFGx peripherals */

#define SYSCFG_PCLK_EN()		(RCC->APB2ENR |= ( 1 << 14 ))


/* Clock DISABLE macros for GPIOx peripherals */

#define GPIOA_PCLK_DI()			(RCC->AHB1ENR &= ~( 1 << 0 )) /* Change 0 bit in AHB1ENR reg. to 1 to enable GPIOA clock*/
#define GPIOB_PCLK_DI()			(RCC->AHB1ENR &= ~( 1 << 1 )) /* Change 0 bit in AHB1ENR reg. to 1 to enable GPIOB clock*/
#define GPIOC_PCLK_DI()			(RCC->AHB1ENR &= ~( 1 << 2 )) /* Change 0 bit in AHB1ENR reg. to 1 to enable GPIOC clock*/
#define GPIOD_PCLK_DI()			(RCC->AHB1ENR &= ~( 1 << 3 )) /* Change 0 bit in AHB1ENR reg. to 1 to enable GPIOD clock*/
#define GPIOE_PCLK_DI()			(RCC->AHB1ENR &= ~( 1 << 4 )) /* Change 0 bit in AHB1ENR reg. to 1 to enable GPIOE clock*/
#define GPIOH_PCLK_DI()			(RCC->AHB1ENR &= ~( 1 << 7 )) /* Change 0 bit in AHB1ENR reg. to 1 to enable GPIOH clock*/

/* Clock DISABLE macros for I2Cx peripherals */

#define I2C1_PCLK_DI()			(RCC->APB1ENR &= ~( 1 << 21 ))
#define I2C2_PCLK_DI()			(RCC->APB1ENR &= ~( 1 << 22 ))
#define I2C3_PCLK_DI()			(RCC->APB1ENR &= ~( 1 << 23 ))

/* Clock DISABLE macros for SPIx peripherals */

#define SPI1_PCLK_DI()			(RCC->APB2ENR &= ~( 1 << 12 ))
#define SPI2_PCLK_DI()			(RCC->APB1ENR &= ~( 1 << 14 ))
#define SPI3_PCLK_DI()			(RCC->APB1ENR &= ~( 1 << 15 ))
#define SPI4_PCLK_DI()			(RCC->APB2ENR &= ~( 1 << 13 ))

/* Clock DISABLE macros for USARTx peripherals */

#define USART1_PCLK_DI()		(RCC->APB2ENR &= ~( 1 << 4 ))
#define USART2_PCLK_DI()		(RCC->APB1ENR &= ~( 1 << 17 ))
#define USART6_PCLK_DI()		(RCC->APB2ENR &= ~( 1 << 5 ))

/* Clock DISABLE macros for SYSCFGx peripherals */

#define SYSCFG_PCLK_DI()		(RCC->APB2ENR &= ~( 1 << 14 ))


/* Macros to reset GPIOx peripherals */

#define GPIOA_REG_RESET()		do{ (RCC->AHB1RSTR |= ( 1 << 0 )); (RCC->AHB1RSTR &= ~( 1 << 0 )); }while(0)
#define GPIOB_REG_RESET()		do{ (RCC->AHB1RSTR |= ( 1 << 1 )); (RCC->AHB1RSTR &= ~( 1 << 1 )); }while(0)
#define GPIOC_REG_RESET()		do{ (RCC->AHB1RSTR |= ( 1 << 2 )); (RCC->AHB1RSTR &= ~( 1 << 2 )); }while(0)
#define GPIOD_REG_RESET()		do{ (RCC->AHB1RSTR |= ( 1 << 3 )); (RCC->AHB1RSTR &= ~( 1 << 3 )); }while(0)
#define GPIOE_REG_RESET()		do{ (RCC->AHB1RSTR |= ( 1 << 4 )); (RCC->AHB1RSTR &= ~( 1 << 4 )); }while(0)
#define GPIOH_REG_RESET()		do{ (RCC->AHB1RSTR |= ( 1 << 7 )); (RCC->AHB1RSTR &= ~( 1 << 7 )); }while(0)

/* Returns port code for given GPIOx base address */

#define GPIO_BASEADDR_TO_CODE(x) ((x == GPIOA) ? 0 : \
								 (x == GPIOB) ? 1 :	\
								 (x == GPIOC) ? 2 :	\
								 (x == GPIOD) ? 3 :	\
								 (x == GPIOE) ? 4 :	\
								 (x == GPIOH) ? 7 :	0)

/*
 * IRQ (interrupt request) Numbers of STM32F401xB/CSTM32F401xD/E MCU
 * */
#define IRQ_NO_EXTI0			6
#define IRQ_NO_EXTI1			7
#define IRQ_NO_EXTI2			8
#define IRQ_NO_EXTI3			9
#define IRQ_NO_EXTI4			10
#define IRQ_NO_EXTI9_5			23
#define IRQ_NO_EXTI15_10		40

/*
 * IRQ (interrupt request) priorities STM32F401xB/CSTM32F401xD/E MCU
 * */

#define NVIC_IRQ_PRI0			0
#define NVIC_IRQ_PRI1			1
#define NVIC_IRQ_PRI2			2
#define NVIC_IRQ_PRI3			3
#define NVIC_IRQ_PRI4			4
#define NVIC_IRQ_PRI5			5
#define NVIC_IRQ_PRI6			6
#define NVIC_IRQ_PRI7			7
#define NVIC_IRQ_PRI8			8
#define NVIC_IRQ_PRI9			9
#define NVIC_IRQ_PRI10			10
#define NVIC_IRQ_PRI11			11
#define NVIC_IRQ_PRI12			12
#define NVIC_IRQ_PRI13			13
#define NVIC_IRQ_PRI14			14
#define NVIC_IRQ_PRI15			15

// Some generic macros

#define ENABLE  1
#define DISABLE 0
#define SET     ENABLE
#define RESET   DISABLE
#define GPIO_PIN_SET SET
#define GPIO_PIN_RESET RESET


#include "stm32f401xx_gpio_driver.h"

#endif /* INC_STM32F401XX_H_ */

