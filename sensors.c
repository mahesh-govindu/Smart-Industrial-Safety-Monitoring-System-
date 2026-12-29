#include"header.h"
#include<lpc21xx.h>
#include<stdio.h>
float temp_sensor()
{
unsigned int adc_val;
float vout,temperature;
adc_val=adc_read(1);
vout=(adc_val*3.3)/1023;
temperature=(vout*100);

	return temperature;
}

int PIR_sensor()
{	
unsigned int PIN_OUT;
	PINSEL1 &=~(3<< 28);  // P0.30 as GPIO
  IODIR0 &= ~(1<< 30);   // P0.30 as input
PIN_OUT = ((IOPIN0>>30) & 1);

	if(PIN_OUT==1)
{
	uart0_tx_string("\r\nMoment detected");
}
else
{
	uart0_tx_string("\r\nNo Moment detected");
}
delay_ms(200);
	
	
	return PIN_OUT;
}

int flame_sensor()
{	
unsigned int PIN_OUT;

PIN_OUT = ((IOPIN0>>5) & 1);

	if(PIN_OUT==0)
{
	uart0_tx_string("\r\n  FLAME DETECTED");
}
else
{
	uart0_tx_string("\r\n NO FLAME DETECTED");
}
	
	
	return PIN_OUT;

	
}
