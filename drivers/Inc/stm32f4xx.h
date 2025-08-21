/*
 * stm32f411xx.h
 *
 *  Created on: Aug 18, 2025
 *      Author: aurno
 */

#ifndef INC_STM32F4XX_H_
#define INC_STM32F4XX_H_

#include <stdint.h>

/* 			Processor Specific Details 			*/
#define NVIC_ISER0								((volatile uint32_t*) 0xE000E100)
#define NVIC_ISER1								((volatile uint32_t*) 0xE000E104)
#define NVIC_ISER2								((volatile uint32_t*) 0xE000E108)
#define NVIC_ISER3								((volatile uint32_t*) 0xE000E10C)

#define NVIC_ICER0								((volatile uint32_t*) 0xE000E180)
#define NVIC_ICER1								((volatile uint32_t*) 0xE000E184)
#define NVIC_ICER2								((volatile uint32_t*) 0xE000E188)
#define NVIC_ICER3								((volatile uint32_t*) 0xE000E18C)

#define NVIC_PR_BASE_ADDR						((volatile uint32_t*) 0xE000E400)

#define NO_PR_BITS_IMPLEMENTED					4
/* base addresses of Flash and SRAM memories */
#define FLASH_BASEADDR							0x08000000U
#define SRAM									0x20000000U
#define SRAM1_BASEADDR							(SRAM)
#define ROM_BASEADDR							0x1FFF0000U

/* AHBx and APBx Bus peripheral base addresses */
#define PERIPH_BASEADDR							0x40000000U
#define APB1PERIPH_BASEADDR						PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR						0x40010000U
#define AHB1PERIPH_BASEADDR						0x40020000U
#define AHB2PERIPH_BASEADDR						0x50000000U

/* Base addresses of peripherals which are hanging on AHB1 bus */
#define GPIOA_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR							(AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOH_BASEADDR							(AHB1PERIPH_BASEADDR + 0x1C00)
#define RCC_BASEADDR							(AHB1PERIPH_BASEADDR + 0x3800)

/* Base addresses of peripherals which are hanging on APB1 bus */
#define I2C1_BASEADDR							(APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR							(APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR							(APB1PERIPH_BASEADDR + 0x5C00)
#define SPI2_BASEADDR							(APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR							(APB1PERIPH_BASEADDR + 0x3C00)
#define USART2_BASEADDR							(APB1PERIPH_BASEADDR + 0x4400)

/* Base addresses of peripherals which are hanging on APB2 bus */
#define EXTI_BASEADDR							(APB2PERIPH_BASEADDR + 0x3C00)
#define SPI1_BASEADDR							(APB2PERIPH_BASEADDR + 0x3000)
#define SYSCFG_BASEADDR							(APB2PERIPH_BASEADDR + 0x3800)
#define USART1_BASEADDR							(APB2PERIPH_BASEADDR + 0x1000)
#define USART6_BASEADDR							(APB2PERIPH_BASEADDR + 0x1400)


/* 								peripheral register definition structures 						*/

typedef struct
{
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFR[2];
}GPIO_RegDef_t;

typedef struct
{
	volatile uint32_t CR;
	volatile uint32_t PLLCFGR;
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t AHB1RSTR;
	volatile uint32_t AHB2RSTR;
	volatile uint32_t RESERVED1[2];
	volatile uint32_t APB1RSTR;
	volatile uint32_t APB2RSTR;
	volatile uint32_t RESERVED2[2];
	volatile uint32_t AHB1ENR;
	volatile uint32_t AHB2ENR;
	volatile uint32_t RESERVED3[2];
	volatile uint32_t APB1ENR;
	volatile uint32_t APB2ENR;
	volatile uint32_t RESERVED4[2];
	volatile uint32_t AHB1LPENR;
	volatile uint32_t AHB2LPENR;
	volatile uint32_t RESERVED5[2];
	volatile uint32_t APB1LPENR;
	volatile uint32_t APB2LPENR;
	volatile uint32_t RESERVED6[2];
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
	volatile uint32_t RESERVED7[2];
	volatile uint32_t SSCGR;
	volatile uint32_t PLLI2SCFGR;
	volatile uint32_t DCKCFGR;
}RCC_RegDef_t;

typedef struct
{
	volatile uint32_t IMR;
	volatile uint32_t EMR;
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWIER;
	volatile uint32_t PR;
}EXTI_RegDef_t;

typedef struct
{
	volatile uint32_t MEMRMP;
	volatile uint32_t PMC;
	volatile uint32_t EXTICR[4];
	volatile uint32_t RESERVED[2];
	volatile uint32_t CMPCR;
}SYSCFG_RegDef_t;

/* peripheral definitions */

#define GPIOA									((GPIO_RegDef_t*) GPIOA_BASEADDR)
#define GPIOB									((GPIO_RegDef_t*) GPIOB_BASEADDR)
#define GPIOC									((GPIO_RegDef_t*) GPIOC_BASEADDR)
#define GPIOD									((GPIO_RegDef_t*) GPIOD_BASEADDR)
#define GPIOE									((GPIO_RegDef_t*) GPIOE_BASEADDR)
#define GPIOH									((GPIO_RegDef_t*) GPIOH_BASEADDR)

#define RCC										((RCC_RegDef_t*) RCC_BASEADDR)

#define EXTI									((EXTI_RegDef_t*) EXTI_BASEADDR)

#define SYSCFG									((SYSCFG_RegDef_t*) SYSCFG_BASEADDR)

/* Clock Enable Macros for GPIOx peripherals */
#define GPIOA_PCLK_ENABLE()				(RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_ENABLE()				(RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_ENABLE()				(RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_ENABLE()				(RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_ENABLE()				(RCC->AHB1ENR |= (1 << 4))
#define GPIOH_PCLK_ENABLE()				(RCC->AHB1ENR |= (1 << 7))

/* Clock Enable Macros for I2Cx peripherals */
#define I2C1_PCLK_ENABLE()					(RCC->APB1ENR |= (1 << 21))

/* Clock Enable Macros for SPIx peripherals */
#define SPI1_PCLK_ENABLE() 					(RCC->APB2ENR |= (1 << 12))
/* Clock Enable Macros for USARTx peripherals */
#define USART1_PCLK_ENABLE()				(RCC->APB2ENR |= (1 << 4))
#define USART6_PCLK_ENABLE()				(RCC->APB2ENR |= (1 << 5))
#define USART2_PCLK_ENABLE()				(RCC->APB1ENR |= (1 << 17))

/* Clock Enable Macros for SYSCFG peripheral */
#define SYSCFG_PCLK_ENABLE()				(RCC->APB2ENR |= (1 << 14))

/* Clock Disable Macros for GPIOx peripherals */
#define GPIOA_PCLK_DISABLE()				(RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DISABLE()				(RCC->AHB1ENR &= ~(1 << 2))
#define GPIOC_PCLK_DISABLE()				(RCC->AHB1ENR &= ~(1 << 3))
#define GPIOD_PCLK_DISABLE()				(RCC->AHB1ENR &= ~(1 << 4))
#define GPIOE_PCLK_DISABLE()				(RCC->AHB1ENR &= ~(1 << 5))
#define GPIOH_PCLK_DISABLE()				(RCC->AHB1ENR &= ~(1 << 7))

/* Clock Disable Macros for I2Cx peripherals */
#define I2C1_PCLK_DISABLE()					(RCC->APB1ENR &= ~(1 << 21))

/* Clock Disable Macros for SPIx peripherals */
#define SPI1_PCLK_DISABLE() 					(RCC->APB2ENR &= ~(1 << 12))

/* Clock Disable Macros for USARTx peripherals */
#define USART1_PCLK_DISABLE()				(RCC->APB2ENR &= ~(1 << 4))
#define USART6_PCLK_DISABLE()				(RCC->APB2ENR &= ~(1 << 5))
#define USART2_PCLK_DISABLE()				(RCC->APB1ENR &= ~(1 << 17))

/* Clock Disable Macros for SYSCFG peripheral */
#define SYSCFG_PCLK_DISABLE()				(RCC->APB2ENR &= ~(1 << 14))

/* Macros to reset GPIOx peripherals */
#define GPIOA_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 0)); (RCC->AHB1RSTR &= ~(1 << 0));}while(0)
#define GPIOB_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 1)); (RCC->AHB1RSTR &= ~(1 << 1));}while(0)
#define GPIOC_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 2)); (RCC->AHB1RSTR &= ~(1 << 2));}while(0)
#define GPIOD_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 3)); (RCC->AHB1RSTR &= ~(1 << 3));}while(0)
#define GPIOE_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 4)); (RCC->AHB1RSTR &= ~(1 << 4));}while(0)
#define GPIOH_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 7)); (RCC->AHB1RSTR &= ~(1 << 7));}while(0)

/* Generic Macros */

#define ENABLE 								1
#define DISABLE 							0
#define SET 								ENABLE
#define RESET 								DISABLE
#define GPIO_PIN_SET						SET
#define GPIO_PIN_RESET						RESET
#define GPIO_BASEADDR_TO_CODE(x)			((x == GPIOA) ? 0 :\
											(x == GPIOB) ? 1 :\
											(x == GPIOC) ? 2 :\
											(x == GPIOD) ? 3 :\
											(x == GPIOE) ? 4 :\
											(x == GPIOH) ? 7 : 0)


/* IRQ */
#define IRQ_NO_EXTI0						6
#define IRQ_NO_EXTI1						7
#define IRQ_NO_EXTI2						8
#define IRQ_NO_EXTI3						9
#define IRQ_NO_EXTI4						10
#define IRQ_NO_EXTI9_5						23
#define IRQ_NO_EXTI15_10					40
#endif /* INC_STM32F4XX_H_ */
