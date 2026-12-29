#include<lpc21xx.h>
#include"header.h"
#define led1  1<<17
#define led2  1<<18
#define led3  1<<19
#define pirpin  1<<30
#define flamepin 1<<5
int main()
{
adc_init();
	float temp=0;
	
	int flame=1,motion=0;
	IODIR0 |=led1|led2|led3 ;
	IODIR0 |=(pirpin |flamepin);
	IOCLR0=pirpin;
  IOSET0=flamepin;
	lcd_init();
	uart0_init(9600);
	IOSET0=led1|led2|led3;
	while(1)
	{ 
		
	  temp= temp_sensor();
		 motion= PIR_sensor();
		 flame= flame_sensor();
		
		  
		  
		 if(temp>50 ||flame==0)
			{ 
				lcd_cmd(0x01);
				IOSET0=led1|led2;
				IOCLR0=led3;
				lcd_string("TEMP :");
				lcd_float(temp);
				lcd_data('C');
				lcd_cmd(0xc0);
				lcd_string("STATUS : DANGER");
				uart0_tx_string("\r\nTEMPERATURE : ");
				uart0_tx_float(temp);
				if(motion==1)
				uart0_tx_string("\r\nWORKER : YES");
				else
					uart0_tx_string("\r\nWORKER : NO");
				if(flame==0)
				uart0_tx_string("\r\nFIRE : YES");
				else
					uart0_tx_string("\r\nFIRE : NO");
				uart0_tx_string("\r\nStatus :DANGER");
				uart0_tx_string("\r\nRED LED : ON");
				delay_sec(1);
				}
			
				
			 else if((temp>40 && temp<=50) && motion ==1)  // flame ==1 no flame detected motion==1 means motion detected
			{
				lcd_cmd(0x01);
				IOSET0=led1|led3;
			   IOCLR0=led2;
			
				lcd_string("TEMP :");
				lcd_float(temp);
				lcd_data('C');
				lcd_cmd(0xc0);
				lcd_string("STATUS : WARNING");
				uart0_tx_string("\r\nTEMPERATURE : ");
				uart0_tx_float(temp);
				if(motion==1)
				uart0_tx_string("\r\nWORKER : YES");
				else
					uart0_tx_string("\r\nWORKER : NO");
				
				uart0_tx_string("\r\nFIRE : NO");
				
				uart0_tx_string("\r\nStatus :WARNING");
				uart0_tx_string("\r\nYELLOW LED : ON");
				delay_sec(1);
				
				
			}
			
			
			
		//	else if(temp<=40 &&flame==1&& motion==0)
			else
			{ 
				lcd_cmd(0x01);
				IOSET0=led2|led3;
				IOCLR0=led1;
				lcd_string("TEMP :");
				lcd_float(temp);
				lcd_data('C');
				lcd_cmd(0xc0);
				lcd_string("STATUS : SAFE");
				uart0_tx_string("\r\nTEMPERATURE : ");
				uart0_tx_float(temp);
				if(motion==1)
				uart0_tx_string("\r\nWORKER : YES");
				else
				uart0_tx_string("\r\nWORKER : NO");
				uart0_tx_string("\r\nFIRE : NO");
				uart0_tx_string("\r\nStatus :SAFE");
				uart0_tx_string("\r\nGREEN LED : ON");
				
			  delay_sec(1);
			}	
}
}
