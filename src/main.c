#include "main.h"
#include "daughterboard.h"
#include "milis.h"
#include <stdbool.h>
#include <stm8s.h>
// #include "delay.h"
// #include "uart1.h"
// #include <stdio.h>


void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1); // taktovani MCU na 16MHz
    init_milis();
    // init_uart1();
    GPIOINIT(L1, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L2, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L3, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(S1, GPIO_MODE_IN_PU_NO_IT);
    GPIOINIT(S2, GPIO_MODE_IN_PU_NO_IT);
    GPIOINIT(S3, GPIO_MODE_IN_PU_NO_IT);
}


uint32_t time1 = 0;
uint32_t time2 = 0;
uint32_t time3 = 0;
uint16_t l1_period = 200;
uint16_t l2_period = 500;
uint16_t l3_period = 900;

uint8_t v1 = 0;
bool s1 = FALSE;
bool s2 = FALSE;
bool s3 = FALSE;
uint8_t t = 1;
uint16_t *pointer = &l1_period;
int main(void)
{
    init();

    while (1) {

        if (milis() - time1 > l1_period) {
            time1 = milis();
            REVERSE(L1);
        }
        if (milis() - time2 > l2_period) {
            time2 = milis();
            REVERSE(L2);
        }
        if (milis() - time3 > l3_period) {
            time3 = milis();
            REVERSE(L3);
        }
        if (milis() - v1 > 30) {
            v1 = milis();
            s1 = PUSH(S1);
            if (PUSH(S1) && !s1) {
                if (*pointer >= 100) {
                    *pointer += 50;
                }
            }
            s2 = PUSH(S2);
            if (PUSH(S2) && !s2) {
                if (*pointer <= 2000) {
                    *pointer -= 50;
                }
            }

            s3 = PUSH(S3);
            if (PUSH(S3) && !s3) {
                if (pointer == &l1_period)
                    pointer = &l2_period;

                else if (pointer == &l2_period)
                    pointer = &l3_period;

                else if (pointer == &l3_period)
                    pointer = &l1_period;
            }
        }
    }
}
/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
