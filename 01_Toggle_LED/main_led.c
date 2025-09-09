#include "LPC214x.h"


void initPLL(void) {
    PLL0CON = 0x01;        // Enable PLL
    PLL0CFG = 0x24;        // M=5 (12MHz*5=60MHz), P=2
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    while(!(PLL0STAT & (1<<10))); // Wait for lock

    PLL0CON = 0x03;        // Connect PLL
    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    VPBDIV = 0x01;         // PCLK = CCLK (60MHz) ? Timer0 = 60 MHz
}

void delay_ms(unsigned int ms) {
    T0PR = 60000 - 1;      // 60,000 cycles = 1ms (at 60 MHz)
    T0TCR = 0x02;          // Reset timer
    T0TCR = 0x01;          // Enable timer
    while (T0TC < ms);     // Wait
    T0TCR = 0x00;          // Stop timer
}


int main(void) {
    IO0DIR |= (1<<11);   // Set P0.0 as output
		initPLL();
    while(1) 
		{
        IO0SET = (1<<11);   // LED ON
        for(volatile unsigned int i=0; i<500000; i++); // delay loop
			  //delay_ms(500);
        IO0CLR = (1<<11);   // LED OFF
        for(volatile unsigned int i=0; i<500000; i++); // delay loop
			  //delay_ms(500);
    }
}
