#include<lpc21xx.h>
#include"header.h"
#define done ((ADDR>>31)&1)
unsigned int adc_read(unsigned int ch_num)
{
unsigned int result=0;
ADCR |=(1<<ch_num);// select channal number
	ADCR |= (1<<21) | (14<<8);
ADCR |=(1<<24);//start adc
while(done==0);//wait for adc conversion 
ADCR ^=(1<<24);//stop adc
ADCR ^=(1<<ch_num);// dis select adc channel
result =(ADDR>>6)&0x3ff;//extract 10 bit adc result
return result;
}

void adc_init()
{
	PINSEL1 |=0x15400000;
	ADCR=0x00200400;
	
}
