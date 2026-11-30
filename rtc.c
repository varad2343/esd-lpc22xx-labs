#include<lpc22xx.h>
#include<stdio.h>
 unsigned int  h,m,s;
__irq void tivt () {
    VICVectAddr = 0; 
  CCR=0;
  printf("\r%d:",h);
  printf("%d:",m);
  printf("%d",s)	;
    while(1);
}

int main(void)
{


 PINSEL0 = 0x00050000;           /* Enable RxD1 and TxD1                     */
  U1LCR = 0x83;                   /* 8 bits, no Parity, 1 Stop bit            */
  U1DLL = 97;                     /* 9600 Baud Rate @ 15MHz VPB Clock         */
  U1LCR = 0x03;                   /* DLAB = 0                                 */
 
CCR=0;				   //clock control reg
PREINT=0X15;
PREFRAC=5760;
SEC=0X00;
MIN=0X00;
HOUR=0X00;
CIIR=0XFF;			  //Counter Increment Interrupt Register
CCR=0X01;

T0PR=0X130;			 //Prescale Register.
T0MR0= 0X0022EF0;	 //Match Register 0.
T0MCR=0X01;			//Match Control Register.
T0TCR=0X01;			//Timer Control Register.


  VICVectAddr0 = (unsigned long) tivt;         // set interrupt vector in 0
  VICVectCntl0 = 0x20 | 4;                    // use it for Timer 0 Interrupt
  VICIntEnable = 0x00000010;    


while(1)  
{
	
	 if(ILR==0X01)	//Interrupt Location Register
	 {
	 ILR=0X01;
	 h=HOUR;
	 printf("\r%d:",h);
      
	 m=MIN;
 	 printf("%d:",m);

	 s=SEC;
 	 printf("%d",s)	;

  	 	   }
} 
}

