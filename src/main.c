#include "main.h"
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

    GPIOINIT(L1, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L2, GPIO_MODE_OUT_PP_LOW_SLOW);
    GPIOINIT(L3, GPIO_MODE_OUT_PP_LOW_SLOW);

    GPIOINIT(S_SW, GPIO_MODE_IN_PU_NO_IT);
    GPIOINIT(S_PLUS, GPIO_MODE_IN_PU_NO_IT);
    GPIOINIT(S_MINUS, GPIO_MODE_IN_PU_NO_IT);
}


int main(void)
{

    uint32_t time1 = 0;
    uint32_t time2 = 0;
    uint32_t time3 = 0;

    uint16_t l1_period = 200; // ovládá rychlost blikání
    uint16_t l2_period = 500;
    uint16_t l3_period = 900;
    uint16_t *led_pointer = &l1_period;

    uint32_t time_switches = 0;
    bool s_sw_status = false;
    bool s_plus_status = false;
    bool s_minus_status = false;

    init();

    while (1) {
        if (milis() - time1 >
            l1_period) { // uplynulo už dost ms od poslení zapamatovaného času?
            time1 = milis(); // znovu si zapamatuju čas
            REVERSE(L1);     // provedu AKCI
        }
        if (milis() - time2 > l2_period) {
            time2 = milis();
            REVERSE(L2);
        }
        if (milis() - time3 > l3_period) {
            time3 = milis();
            REVERSE(L3);
        }
        if (milis() - time_switches > 30) { // tlačíko vzorkuju každých 30ms
            time_switches = milis();

            if (s_sw_status && !PUSH(S_SW)) {
                // přepnu LED_POINTER
                if (led_pointer == &l1_period)
                    led_pointer = &l2_period;
                else if (led_pointer == &l2_period)
                    led_pointer = &l3_period;
                else if (led_pointer == &l3_period)
                    led_pointer = &l1_period;
            }
            s_sw_status = PUSH(S_SW);
            if (s_plus_status && !PUSH(S_PLUS)) {
                // zrychlím
                if (*led_pointer >= 100)
                    *led_pointer -= 50;
            }
            s_plus_status = PUSH(S_PLUS);
            if (s_minus_status && !PUSH(S_MINUS)) {
                // zpomalím
                if (*led_pointer <= 2000)
                    *led_pointer += 50;
            }
            s_minus_status = PUSH(S_MINUS);
        }
    }
}

/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
