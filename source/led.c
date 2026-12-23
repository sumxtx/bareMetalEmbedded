#include <stdint.h>
#include "led.h"

/* STM32F410 register addresses (RM0401 Table 1, sections 5.3.8 and 8.4) */
#define RCC_BASE        0x40023800U
#define GPIOA_BASE      0x40020000U

#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE   + 0x30U))
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00U))
#define GPIOA_ODR       (*(volatile uint32_t *)(GPIOA_BASE + 0x14U))
#define GPIOA_BSRR      (*(volatile uint32_t *)(GPIOA_BASE + 0x18U))

#define RCC_AHB1ENR_GPIOAEN   (1U << 0)

void delay(uint32_t count)
{
	for (volatile uint32_t i = 0; i < count; i++);
}

void led_init_all(void)
{
	/* Enable the GPIOA peripheral clock */
	RCC_AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	(void)RCC_AHB1ENR; /* read back: wait for the clock to be up */

	/* PA5 -> general purpose output (MODER5 = 01) */
	GPIOA_MODER &= ~(3U << (2U * LED_LD2));
	GPIOA_MODER |=  (1U << (2U * LED_LD2));

	led_off(LED_LD2);
}

/* BSRR writes are atomic, so tasks can't corrupt each other's pins. */
void led_on(uint8_t led_no)
{
	GPIOA_BSRR = (1U << led_no);
}

void led_off(uint8_t led_no)
{
	GPIOA_BSRR = (1U << (led_no + 16U));
}

void led_toggle(uint8_t led_no)
{
	if (GPIOA_ODR & (1U << led_no))
		led_off(led_no);
	else
		led_on(led_no);
}
