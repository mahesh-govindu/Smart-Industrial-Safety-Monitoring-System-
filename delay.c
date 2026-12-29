#include<lpc21xx.h>
#include"header.h"
void delay_ms(unsigned int ms)
{
T0PR=15000-1;
	T0PC=0;
	T0TC=0;
	T0TCR=1;
	while(T0TC<ms);
	T0TCR=0;
}
void delay_sec(unsigned int sec)
{
T0PR=15000000-1;
	T0PC=0;
	T0TC=0;
	T0TCR=1;
	while(T0TC<sec);
	T0TCR=0;
}
void delay_usec(unsigned int usec)
{ T0TCR=2;
  T0PR=15-1;
	T0PC=0;
	T0TC=0;
	T0TCR=1;
	while(T0TC<usec);
	T0TCR=0;
}

void delay1_ms(unsigned int ms)
{
T1PR=15000-1;
	T1PC=0;
	T1TC=0;
	T1TCR=1;
	while(T1TC<ms);
	T1TCR=0;
}
void delay1_sec(unsigned int sec)
{
T1PR=15000000-1;
	T1PC=0;
	T1TC=0;
	T1TCR=1;
	while(T1TC<sec);
	T1TCR=0;
}
void delay1_usec(unsigned int usec)
{ 
	T1TCR=2;
  T1PR=15-1;
	T1PC=0;
	T1TC=0;
	T1TCR=1;
	while(T1TC<usec);
	T1TCR=0;
}

