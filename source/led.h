/*
 * led.h
 *
 *  Created on: 28-Dec-2019
 *      Author: nieki
 *
 *  Ported to NUCLEO-F410RB: one user LED, LD2 (green) on PA5,
 *  active high (UM1724 section 6.4).
 */

#ifndef LED_H_
#define LED_H_

#include <stdint.h>

#define LED_LD2    5U   /* GPIOA pin number of the green user LED */

/* Calibrated for the 16 MHz HSI reset clock at -O0 (rough). */
#define DELAY_COUNT_1MS 		 1250U
#define DELAY_COUNT_1S  		(1000U * DELAY_COUNT_1MS)
#define DELAY_COUNT_500MS  		(500U  * DELAY_COUNT_1MS)
#define DELAY_COUNT_250MS 		(250U  * DELAY_COUNT_1MS)
#define DELAY_COUNT_125MS 		(125U  * DELAY_COUNT_1MS)

void led_init_all(void);
void led_on(uint8_t led_no);
void led_off(uint8_t led_no);
void led_toggle(uint8_t led_no);
void delay(uint32_t count);

#endif /* LED_H_ */
