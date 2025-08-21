#include <stm32f4xx.h>
#include <stm32f4xx_gpio_driver.h>
#include <string.h>

#define HIGH 							1
#define BUTTON_PRESSED 					HIGH

void delay(void);

int main(void)
{
	GPIO_Handle_t gpio_led, gpio_button;
	memset(&gpio_led, 0, sizeof(gpio_led));
	memset(&gpio_button, 0, sizeof(gpio_button));

	gpio_led.pGPIOx = GPIOD;
	gpio_led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	gpio_led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	gpio_led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	gpio_led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PUSH_PULL;
	gpio_led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PULL_UP_PULL_DOWN;

	gpio_peripheral_clock_control(GPIOD, ENABLE);
	gpio_init(&gpio_led);

	gpio_button.pGPIOx = GPIOA;
	gpio_button.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	gpio_button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	gpio_button.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	gpio_button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PULL_UP_PULL_DOWN;

	gpio_peripheral_clock_control(GPIOA, ENABLE);
	gpio_init(&gpio_button);

	while(1)
	{
		if(gpio_read_from_input_pin(GPIOA, GPIO_PIN_NO_0) == BUTTON_PRESSED)
		{
			gpio_toggle_output_pin(GPIOD, GPIO_PIN_NO_12);
			delay();
		}
	}

	return 0;
}

void delay(void)
{
	for(uint32_t i = 0; i < 500000/2; i++);
}

void EXTI0_IRQHandler(void)
{

}
