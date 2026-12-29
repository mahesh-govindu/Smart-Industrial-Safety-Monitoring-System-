#include<lpc21xx.h>
void uart0_init(unsigned int baud)
{
int pclk,result=0;
	if(VPBDIV==0x0)
		pclk=15000000;
	else if(VPBDIV==0x01)
		pclk=60000000;
	else if(VPBDIV==0x02)
	 pclk=30000000;
	 result=pclk/(16*baud);//formula for uart baud rate settings
	 PINSEL0 |=0x5;//transmitter and reciver 
	  
	 U0LCR =0x83;//unlock the baud rate
	 U0DLL=result &0xFF;//stores LSB bits
	 U0DLM=(result >>8)& 0xFF;//stores MSB bits
	 U0LCR=0x03;// lock the baud rate
}
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
	
	while(THRE==0);
	U0THR=data;
		
}
#define RDR (U0LSR&1)
unsigned char uart0_rx()
{
  while(RDR==0);
		return U0RBR;
}
	void uart0_tx_string(char *ptr)
	{
		while(*ptr)
		{
			uart0_tx(*ptr);
			ptr++;
			
		}
		}
	
		
void uart0_tx_integer(signed int num) 
{ 
char a[10];
int i; 
if(num<0)
{ uart0_tx('-');
num=-num; 
} 
if(num==0) 
{  
uart0_tx('0');
return; 
} 
for(i=0;num;num=num/10,i++) 
a[i]=num%10+48; 
for(i=i-1;i>=0;i--) 
uart0_tx(a[i]); 
} 
	
	
void uart0_tx_float(float f)
 { 
int num;
 if(f<0)
 { 
uart0_tx('-');
 f=-f; 
} 
if(f==0) 
{ 
	uart0_tx_string("0.0"); 
	return; 
}
num=f;
uart0_tx_integer(num); 
uart0_tx('.');
num=(f-num)*1000000; 
uart0_tx_integer(num); 
 }  	
