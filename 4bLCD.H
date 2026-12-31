#include<lpc21xx.h>

#define LCD_PINS (0xf<<21)
#define RS (1<<18)
#define E (1<<19)

/*LCD HEADERS

void LCD_4bCMD(unsigned char cmd);
void LCD_4bDATA(unsigned char d);
void LCD_4bFLOAT(float );
void LCD_4bINT(int );
void LCD_4bSTR(unsigned char *);
void LCD_R4bSTR(unsigned char *);
void 4bCGRAM(unsigned char, unsigned char[]);
void delay_ms(unsigned int );

unsigned char UART0_RX(void);
*/

void delay_ms(unsigned int ms){
	T0PR = 14999;
	T0TCR = 0X01;
	while(T0TC<ms);
	T0TCR = 0X03;
	T0TCR = 0X00;
}

void delay_ms1(unsigned int ms){
	T1PR = 14999;
	T1TCR = 0X01;
	while(T1TC<ms);
	T1TCR = 0X03;
	T1TCR = 0X00;
}

void LCD_4bCMD(unsigned char cmd){
 	unsigned char ch = 0;
 	ch = (cmd&0xf0)>>4;
	IOCLR0 = (0xf<<21);
	IOSET0 = ch<<21;
	IOCLR0 = RS;
	IOSET0 = E;
	delay_ms(2);
	IOCLR0 = E;		 

	ch = (cmd&0x0f);
 	IOCLR0 = (0xf<<21);
	IOSET0 = ch<<21;
	IOSET0 = E;
	delay_ms(2);
	IOCLR0 = E;
}	


void LCD_4bDATA(unsigned char d){
	unsigned char ch = 0;
	ch = (d&0xf0)>>4;
	IOCLR0 = (0xf<<21);
	IOSET0 = ch<<21;
	IOSET0 = RS;
	IOSET0 = E;
	delay_ms(2);
	IOCLR0 = E;

	ch = (d&0x0f);
	IOCLR0 = (0xf<<21);
	IOSET0 = ch<<21;
	IOSET0 = E;
	delay_ms(2);
	IOCLR0 = E;
}
void LCD_NCMD(unsigned char ch){
	IOCLR0 = (0xf<<21);
	IOSET0 = (ch&0x0f)<<21;
	IOCLR0 = RS;
	IOSET0 = E;
	delay_ms(2);
	IOCLR0 = E;
}
void LCD_4bINIT(){
	IODIR0 |= LCD_PINS|RS|E;//(0xf<<2)|(1<<6)|(1<<7);
	/*delay_ms(50);
	LCD_NCMD(0x03);
	delay_ms(5);
	LCD_NCMD(0x03);
	delay_ms(1);
	LCD_NCMD(0x03);
	delay_ms(1);
	LCD_NCMD(0x02);
	*/
	LCD_4bCMD(0x28);
	LCD_4bCMD(0X01);
	LCD_4bCMD(0X02);
	LCD_4bCMD(0X0C);
	//LCD_4bCMD(0X28);
}


void  LCD_4bSTR(char *s){
	while(*s)
		LCD_4bDATA(*s++);
}

void LCD_4bINT(int n){
	unsigned char a[5];
	int i=0;
	if(n==0)
		LCD_4bDATA('0');
	
	else {
		if(n<0){
			LCD_4bDATA('-');
			n=-n;
		}
		while(n>0){
		  a[i++]=n%10;
		  n=n/10;
		}
		for(i=i-1; i>=0;i--){
		  LCD_4bDATA(a[i]+48);
		}
	}//ELSE CLOSE
}//FUNCTION CLOSE


void LCD_4bFLOAT(float f){
	int n;
	n=f;
	LCD_4bINT(n);
	LCD_4bDATA('.');
	n=(f-n)*100000;
	LCD_4bINT(n);
}

void CGRAM(unsigned char n, unsigned char a[]){	
	unsigned char i;
	LCD_4bCMD(0X40);
	for(i=0; i<(n*8);i++)
		LCD_4bDATA(a[i]);
}


unsigned char UART0_RX(void){
	unsigned char temp;
	while((U0LSR&1)==0);
	temp = U0RBR;
	return temp;
	
}
