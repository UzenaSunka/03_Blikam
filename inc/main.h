#ifndef MAIN_H
#define MAIN_H

#include <stm8s.h>
#include "daughterboard.h"



#define L1_PORT DB_LED1_PORT
#define L1_PIN DB_LED1_PIN
#define L2_PORT DB_LED2_PORT
#define L2_PIN DB_LED2_PIN
#define L3_PORT DB_LED3_PORT
#define L3_PIN DB_LED3_PIN

#define S1_PORT DB_LED1_PORT
#define S1_PIN DB_LED1_PIN
#define S2_PORT DB_LED2_PORT
#define S3_PIN DB_LED3_PIN
#define S2_PORT DB_LED2_PORT
#define S3_PIN DB_LED3_PIN


/******************   Pins    ******************************/
// Discovery Board
#ifdef STM8S003
#define LED_PORT GPIOD
#define LED_PIN  GPIO_PIN_0
#define BTN_PORT GPIOB
#define BTN_PIN  GPIO_PIN_7
#endif
// Blue-Board, Dero-Board
#ifdef STM8S103
//   Dero-Board
/*#define LED_PORT GPIOD*/
/*#define LED_PIN  GPIO_PIN_4*/
//   Blue-Board
#define LED_PORT GPIOB
#define LED_PIN  GPIO_PIN_5
#endif
// Discovery Board
#ifdef STM8S105
#define LED_PORT GPIOD
#define LED_PIN  GPIO_PIN_0
#endif
// Nucleo Kit
#ifdef STM8S208
#define LED_PORT GPIOC
#define LED_PIN  GPIO_PIN_5
#define BTN_PORT GPIOE
#define BTN_PIN  GPIO_PIN_4
#endif

/******************   Macros    ******************************/
#define LOW(BAGR) GPIO_WriteLow(BAGR##_PORT, BAGR##_PIN)
#define HIGH(BAGR) GPIO_WriteHigh(BAGR##_PORT, BAGR##_PIN)
#define REVERSE(BAGR) GPIO_WriteReverse(BAGR##_PORT, BAGR##_PIN)
#define READ(BAGR) (GPIO_ReadInputPin(BAGR##_PORT, BAGR##_PIN)!=RESET) 
#define PUSH(BAGR) (GPIO_ReadInputPin(BAGR##_PORT, BAGR##_PIN)==RESET) 
#define GPIOINIT(BAGR, MODE) GPIO_Init(BAGR##_PORT, BAGR##_PIN, MODE)



/******************   Functions    ******************************/
void init(void);

#endif /* MAIN_H */
