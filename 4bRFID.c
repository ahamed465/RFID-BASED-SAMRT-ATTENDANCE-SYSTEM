#include<lpc21xx.h>
#include <string.h>
#include "4bLCD.h"
#define GLED 1<<3
#define RLED 1<<4
#define BUZ 1<<5

void UART0_ISR(void)__irq;
void UART0_config(void);

void EINT_CONFIG(void);
void EINT0_ISR(void)__irq;
void EINT1_ISR(void)__irq;

char rfid[13],flag=0,count = 0, abs=3, i=0, j=0, n=0, EI0F=0, EI1F =0;
char ids[3][13] = {"05005351C6C1","060067A55296","06003B683762"};
char name[3][20]= {"EMPLOYEE 1", "EMPLOYEE 2", "EMPLOYEE 3"}; 
char a[3][13];

int main(){
	PINSEL0 |= (1<<0)|(1<<2)|(1<<29);
	PINSEL1 |= 0X1;
	IODIR0|=(0XF<<2)|(1<<6)|(1<<7)|BUZ|GLED|RLED;
	IOSET0 =GLED|RLED;
	IOSET0 |=BUZ;
	LCD_4bINIT();
	
	UART0_config();
	EINT_CONFIG();

	while(1){
		
		LCD_4bCMD(0x83);
		LCD_4bSTR("RFID BASED");
		LCD_4bCMD(0xC0);
		LCD_4bSTR("ATTENDANCE SYSTEM");
		
		if(EI0F==1){
			delay_ms(250);
			EI0F = 0;
			LCD_4bCMD(0X01);
			LCD_4bCMD(0x80);
			LCD_4bSTR("PRESENT:");
			LCD_4bCMD(0X88);
			LCD_4bINT(count);
			
			LCD_4bCMD(0xC0);
			LCD_4bSTR("ABSENT:");
			LCD_4bCMD(0xC7);
			LCD_4bINT(abs);
			
			IOCLR0 = BUZ;
			delay_ms(200);
			IOSET0 = BUZ;
			delay_ms(1800);
			LCD_4bCMD(0X01);
		}
		
		if(EI1F==1){
			delay_ms(250);
			EI1F =0;
			LCD_4bCMD(0X01);
			LCD_4bCMD(0x82);
			LCD_4bSTR("NEW SESSION");
			LCD_4bCMD(0XC4);
			LCD_4bSTR("STARTED");
			count=0;
			abs=3;
			
			IOCLR0 = BUZ;
			delay_ms(200);
			IOSET0 = BUZ;
			delay_ms(1800);
			LCD_4bCMD(0X01);
		}
		
		if(flag==1){
			LCD_4bCMD(0x01);
			LCD_4bCMD(0x80);
			LCD_4bSTR(name[n]);
			LCD_4bCMD(0xC4);
			LCD_4bSTR("PRESENT");
						
			IOCLR0 = GLED|BUZ;
			delay_ms(200);
			IOSET0 = BUZ;
			delay_ms(1300);
			IOSET0 = GLED;

			LCD_4bCMD(0x01);
			
			count++;
			abs--;
			flag = 0;

			
		}
		
		
		else if(flag==2){
			LCD_4bCMD(0x01);
			LCD_4bCMD(0x82);
			LCD_4bSTR("INVALID TAG");
						
			IOCLR0 = RLED|BUZ;
			delay_ms(4000);
			IOSET0 = RLED|BUZ;
			
			LCD_4bCMD(0x01);
			flag = 0;
		}
		
		else if(flag==3){
			LCD_4bCMD(0x01);
			LCD_4bCMD(0x80);
			//LCD_4bSTR(name[n]);
			//LCD_4bCMD(0XC0);
			LCD_4bSTR("ALREADY MARKED");
						
			IOCLR0 = BUZ|GLED;
			delay_ms(200);
			IOSET0 = BUZ;
			delay_ms(1000);
			IOSET0 = GLED;
			LCD_4bCMD(0x01);
			flag = 0;
		}
  }//while close
}//main close


//UART0 CONFIGURATION
void UART0_config(void){
	U0LCR = 0X83;
	U0DLL = 97;
	U0DLM = 0;
	U0LCR = 0X03;
	
	VICIntSelect = 0;
	VICVectCntl0 = (1<<5)|6;
	VICVectAddr0 = (unsigned long)UART0_ISR;
	VICIntEnable |= 1<<6;
	U0IER = 1<<0;
}



//UART0 ISR CODE 
void UART0_ISR()__irq{
	unsigned char t;
	
	rfid[i++] = UART0_RX();
	
	if(i!=12){
		VICVectAddr =0;
		return ;
	}
	
	if(i==12){
		rfid[12] = '\0';
		
		for(t=0; t<3; t++){
			if((strcmp(rfid,ids[t]))==0){
				n=t;
				flag = 1;
				break;
			}
			else 
				flag = 2;
		}
  }
	if(flag==1 && count>0){
		for(j=0;j<3;j++){
			if((strcmp(rfid,a[j]))==0){           
				flag=3;
				n=j;
				break;
			}
		}
	}
	
	for(i=count;i<=count ;i++){
		for(j=0;j<13;j++){
			a[i][j]=rfid[j];
		}
	}
		
	i=0;
	
	VICVectAddr = 0;
}



//EXTERNAL INTERRUPT CONFIGURATION
void EINT_CONFIG(void){
	VICIntSelect = 0;
	
	VICVectCntl1 = (1<<5)|14;
	VICVectAddr1 = (unsigned long)EINT0_ISR;
	
	VICVectCntl2 = (1<<5)|15;
	VICVectAddr2 = (unsigned long)EINT1_ISR;
	
	VICIntEnable |= (1<<14)|(1<<15);
	
	EXTMODE = 0x03;
	EXTPOLAR = 0x00;
}



//EINT0 ISR
void EINT0_ISR(void)__irq{
	EXTINT = 1<<0;
	EI0F =1;
	
	VICVectAddr = 0;
}


//EINT1 ISR
void EINT1_ISR(void)__irq{
	unsigned char k,l;
	EXTINT = 1<<1;
	EI1F=1;
	
	for(k=0;k<3;k++){
		for(l=0;l<13;l++){
			a[k][l] = NULL;
		}
	}
	
	VICVectAddr = 0;
}


