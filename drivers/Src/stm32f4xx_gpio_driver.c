/*
 * stm32f411Exx_gpio_driver.c
 *
 *  Created on: Aug 19, 2025
 *      Author: aurno
 */

#include "stm32f4xx_gpio_driver.h"

/* Peripheral Clock Setup */
void gpio_peripheral_clock_control(GPIO_RegDef_t *pGPIOx, uint8_t enable_or_disable)
{
	if(enable_or_disable == ENABLE)
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_ENABLE();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_ENABLE();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_ENABLE();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_ENABLE();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_ENABLE();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_ENABLE();
		}
	}
	else
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_DISABLE();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_DISABLE();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_DISABLE();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_DISABLE();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_DISABLE();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_DISABLE();
		}
	}
}

/* Peripheral Clock Init and DeInit */
void gpio_init(GPIO_Handle_t *pGPIO_handle)
{
	uint32_t temp = 0;
	//1. Configure the mode of gpio pin
	if(pGPIO_handle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
	{
		temp = (pGPIO_handle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIO_handle->pGPIOx->MODER &= ~(0x3 << (2 * pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIO_handle->pGPIOx->MODER |= temp;
	}
	else
	{
		// interrupt mode
		if(pGPIO_handle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_INPUT_FALLING_EDGE)
		{
			//1. config falling FSTR
			EXTI->FTSR |= (1 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->RTSR &= ~(1 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIO_handle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_INPUT_RISING_EDGE)
		{
			//1. config the RTSR
			EXTI->RTSR |= (1 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR &= ~(1 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(GPIO_MODE_INPUT_RISING_EDGE == GPIO_MODE_INPUT_RISING_FALLING_EDGE)
		{
			//1. config both FSTR & RTSR
			EXTI->RTSR |= (1 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR |= (1 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
		}

		//2. config the GPIO port selection in SYSCFG_EXTICR
		uint8_t temp1, temp2, portcode;
		temp1 = pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber / 4;
		temp2 = pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber % 4;
		portcode = GPIO_BASEADDR_TO_CODE(pGPIO_handle->pGPIOx);
		SYSCFG_PCLK_ENABLE();
		SYSCFG->EXTICR[temp1] = portcode << (temp2 * 4);

		//3. config the exti interrupt delivery using IMR
		EXTI->IMR |= (1 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
	}
	temp = 0;

	//2. Config the speed
	temp = (pGPIO_handle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIO_handle->pGPIOx->OSPEEDR &= ~(0x3 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIO_handle->pGPIOx->OSPEEDR |= temp;
	temp = 0;

	//3. config the pupd settings
	temp = (pGPIO_handle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIO_handle->pGPIOx->PUPDR &= ~(0x3 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIO_handle->pGPIOx->PUPDR |= temp;
	temp = 0;

	//4. config the optype
	temp = (pGPIO_handle->GPIO_PinConfig.GPIO_PinOPType << (2 * pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIO_handle->pGPIOx->OTYPER &= ~(0x3 << pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIO_handle->pGPIOx->OTYPER |= temp;
	temp = 0;

	//5. config the alt func
	if(pGPIO_handle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN)
	{
		uint32_t temp1, temp2;

		temp1 = pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber / 8;
		temp2 = pGPIO_handle->GPIO_PinConfig.GPIO_PinNumber % 8;
		pGPIO_handle->pGPIOx->AFR[temp1] &= ~(0xf << (4 * temp2));
		pGPIO_handle->pGPIOx->AFR[temp1] |= pGPIO_handle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * temp2);
	}
}

void gpio_deinit(GPIO_RegDef_t *pGPIOx)
{
	if(pGPIOx == GPIOA)
	{
		GPIOA_REG_RESET();
	}
	else if(pGPIOx == GPIOB)
	{
		GPIOB_REG_RESET();
	}
	else if(pGPIOx == GPIOC)
	{
		GPIOC_REG_RESET();
	}
	else if(pGPIOx == GPIOD)
	{
		GPIOD_REG_RESET();
	}
	else if(pGPIOx == GPIOE)
	{
		GPIOE_REG_RESET();
	}
	else if(pGPIOx == GPIOH)
	{
		GPIOH_REG_RESET();
	}
}

/* Data read and write */
uint8_t gpio_read_from_input_pin(GPIO_RegDef_t *pGPIOx, uint8_t pin_number)
{
	uint8_t value;
	value = (uint8_t) ((pGPIOx->IDR >> pin_number) & 0x00000001);
	return value;
}

uint16_t gpio_read_from_input_port(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value;
	value = (uint16_t) pGPIOx->IDR;
	return value;
}

void gpio_write_to_output_pin(GPIO_RegDef_t *pGPIOx, uint8_t pin_number, uint8_t value)
{
	if(value == GPIO_PIN_SET)
	{
		pGPIOx->ODR |= (1 << pin_number);
	}
	else
	{
		pGPIOx->ODR &= ~(1 << pin_number);
	}
}

void gpio_write_to_output_port(GPIO_RegDef_t *pGPIOx, uint16_t value)
{
	pGPIOx->ODR = value;
}

void gpio_toggle_output_pin(GPIO_RegDef_t *pGPIOx, uint8_t pin_number)
{
	pGPIOx->ODR ^= (1 << pin_number);
}

/* IRQ handling and configuration */
void gpio_irq_interrupt_config(uint8_t irq_number, uint8_t enable_or_disable)
{
	if(enable_or_disable == ENABLE)
	{
		if(irq_number <= 31)
		{
			// program ISER0 register
			*NVIC_ISER0 |= (1 << irq_number);
		}
		else if(irq_number > 31 && irq_number < 64)
		{
			// ISER1
			*NVIC_ISER1 |= (1 << (irq_number % 32));
		}
		else if(irq_number >= 64 && irq_number < 96)
		{
			// ISER2
			*NVIC_ISER2 |= (1 << (irq_number % 64));
		}
	}
	else
	{
		if(irq_number <=31)
		{
			*NVIC_ICER0 |= (1 << irq_number);
		}
		else if(irq_number > 31 && irq_number < 64)
		{
			*NVIC_ICER1 |= (1 << (irq_number % 32));
		}
		else if(irq_number >= 64 && irq_number < 96)
		{
			*NVIC_ICER2 |= (1 << (irq_number % 64));
		}
	}
}

void gpio_irq_priority_config(uint8_t irq_number, uint8_t irq_priority)
{
	//1. ipr register find out
	uint8_t iprx = irq_number / 4;
	uint8_t iprx_section = irq_number % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR + iprx) |= (irq_priority << shift_amount);
}

void gpio_irq_handling(uint8_t pin_number)
{
	// clear the exti pr register corresponding to the pin number
	if(EXTI->PR & (1 << pin_number))
	{
		EXTI->PR |= (1 << pin_number);
	}
}

