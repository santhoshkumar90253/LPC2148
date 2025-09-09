#include "LPC214x.h"
#include "timer.h"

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



int main(void) {
    IO0DIR |= (1<<11);   // Set P0.0 as output
		initPLL();
    while(1) 
		{
        IO0SET = (1<<11);   // LED ON
        //for(volatile unsigned int i=0; i<500000; i++); // delay loop
			  msec_delay(500);
        IO0CLR = (1<<11);   // LED OFF
        //for(volatile unsigned int i=0; i<500000; i++); // delay loop
			  msec_delay(500);
    }
}
