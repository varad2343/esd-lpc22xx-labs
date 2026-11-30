#include<lpc22xx.h>


__irq void tivt () {
    VICVectAddr = 0; 
     while(1);
	 }

void wait (void)  {                        /* wait function */
  int  d;

  for (d = 0; d < 100000; d++);           /* only to delay for LED flashes */
}

int main(void)
{
	 unsigned int i;
	 IODIR1 = 0x00FF0000; 
	PINSEL1 = 0x20000000;
  VICVectAddr0 = (unsigned long) tivt;         // set interrupt vector in 0
  VICVectCntl0 = 0x20 | 0x11;   
  EXTINT  = 0x08;                 // use it for Timer 0 Interrupt
  VICIntEnable = 0x000F0000;  

     while (1)  {                             /* Loop forever */	 
    for (i = 1<<16; i < 1<<23; i <<= 1) {  /* Blink LED 0,1,2,3,4,5,6 */
      IOSET1 = i;                          /* Turn on LED */
      wait ();                             /* call wait function */
      IOCLR1 = i;                          /* Turn off LED */
    }
    for (i = 1<<23; i > 1<<16; i >>=1 ) {  /* Blink LED 7,6,5,4,3,2,1 */
      IOSET1 = i;                          /* Turn on LED */
      wait ();                             /* call wait function */
      IOCLR1 = i;                          /* Turn off LED */
    }
   }

   }

