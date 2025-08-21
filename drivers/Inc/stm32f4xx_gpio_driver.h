/*
 * stm32f411Exx_gpio_driver.h
 *
 *  Created on: Aug 19, 2025
 *      Author: aurno
 */

#ifndef INC_STM32F411EXX_GPIO_DRIVER_H_
#define INC_STM32F411EXX_GPIO_DRIVER_H_

#include "stm32f4xx.h"

typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PinPuPdControl;
	uint8_t GPIO_PinOPType;
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;

typedef struct
{
	GPIO_RegDef_t *pGPIOx;	/* This will hold the base address of the GPIO port to which the pin belongs */
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;

/* GPIO pin possible modes */
#define GPIO_MODE_IN										0
#define GPIO_MODE_OUT										1
#define GPIO_MODE_ALTFN										2
#define GPIO_MODE_ANALOG									3
#define	GPIO_MODE_INPUT_FALLING_EDGE						4
#define GPIO_MODE_INPUT_RISING_EDGE							5
#define GPIO_MODE_INPUT_RISING_FALLING_EDGE					6

/* GPIO Pin possible output types */
#define GPIO_OP_TYPE_PUSH_PULL								0
#define GPIO_OP_TYPE_OPEN_DRAIN								1

/* GPIO pin possible output speeds */
#define GPIO_SPEED_LOW										0
#define GPIO_SPEED_MEDIUM									1
#define GPIO_SPEED_FAST										2
#define GPIO_SPEED_HIGH										3

/* GPIO pin pull up pull down confi macros */
#define GPIO_NO_PULL_UP_PULL_DOWN							0
#define GPIO_PULL_UP										1
#define GPIO_PULL_DOWN										2

/* GPIO pin numbers */
#define GPIO_PIN_NO_0										0
#define GPIO_PIN_NO_1										1
#define GPIO_PIN_NO_2										2
#define GPIO_PIN_NO_3										3
#define GPIO_PIN_NO_4										4
#define GPIO_PIN_NO_5										5
#define GPIO_PIN_NO_6										6
#define GPIO_PIN_NO_7										7
#define GPIO_PIN_NO_8										8
#define GPIO_PIN_NO_9										9
#define GPIO_PIN_NO_10										10
#define GPIO_PIN_NO_11										11
#define GPIO_PIN_NO_12										12
#define GPIO_PIN_NO_13										13
#define GPIO_PIN_NO_14										14
#define GPIO_PIN_NO_15										15

/* 								API						*/

/* Peripheral Clock Setup */
void gpio_peripheral_clock_control(GPIO_RegDef_t *pGPIOx, uint8_t enable_or_disable);

/* Peripheral Clock Init and DeInit */
void gpio_init(GPIO_Handle_t *pGPIO_handle);
void gpio_deinit(GPIO_RegDef_t *pGPIOx);

/* Data read and write */
uint8_t gpio_read_from_input_pin(GPIO_RegDef_t *pGPIOx, uint8_t pin_number);
uint16_t gpio_read_from_input_port(GPIO_RegDef_t *pGPIOx);
void gpio_write_to_output_pin(GPIO_RegDef_t *pGPIOx, uint8_t pin_number, uint8_t value);
void gpio_write_to_output_port(GPIO_RegDef_t *pGPIOx, uint16_t value);
void gpio_toggle_output_pin(GPIO_RegDef_t *pGPIOx, uint8_t pin_number);

/* IRQ handling and configuration */
void gpio_irq_config(uint8_t irq_number, uint8_t enable_or_disable);
void gpio_irq_priority_config(uint8_t irq_number, uint8_t irq_priority);
void gpio_irq_handling(uint8_t pin_number);

#endif /* INC_STM32F411EXX_GPIO_DRIVER_H_ */
