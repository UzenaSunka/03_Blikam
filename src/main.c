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
}


int main(void) 
{ 
    init(); 




    
}

/*-------------------------------  Assert -----------------------------------*/
#include "__assert__.h"
