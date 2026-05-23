/*
 * assignment 2.c
 *
 * Created: 5/19/2026 6:38:58 AM
 * Author : ABDUL MUHSIN K
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "uart.h" //uses for uart.c file

/*part 1: CUSTOM DELAY - our requirement ====*/
void my_delay_ms(unsigned int ms)
{
	while (ms--)
	{
		for (volatile unsigned int i=0;i<4000;i++);// 1ms at 16MHz
	
	}
}
/* part 2 : LCD + ADC DRIVER - MAtches wiring ==*/
//LCD: RS=B2, En=B3 ,D4-D7=D4-D7
#define LCD_RS PB2
#define LCD_E PB3
#define LCD_CTRL_PORT PORTB
#define LCD_CTRL_DDR DDRB
#define LCD_DATA_PORT PORTD
#define LCD_DATA_DDR DDRD


//pressing the Enter key for LCD
void LCD_pulse()
{
	LCD_CTRL_PORT |=(1<<LCD_E);//E=1
	my_delay_ms(1);//tPW>450ns,so 1ms=safe
	LCD_CTRL_PORT &= ~(1<<LCD_E);//E=0,LCD latches data on falling edge
	my_delay_ms(1);//tCYC>1us between pulses
	
}
 void LCD_cmd(char cmd)
 {
	 //step 1: send HIGH NIBBLE =4 bits 
     LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F)|(cmd & 0xF0);//D4-D7
	 LCD_CTRL_PORT &= ~(1<<LCD_RS);LCD_pulse();//RS=0 on PORTB
	 LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | (cmd<<4);
	 LCD_pulse(); my_delay_ms(2);
 }
 
 
 void LCD_data(char cmd){
	 //step 2: send low nibble=4 bits
	 LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F)|(cmd & 0xF0);//D4-D7
	 LCD_CTRL_PORT |= (1<<LCD_RS);//RS=1 on PORTB
	 LCD_pulse();
	 LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | (cmd<<4);
	 LCD_pulse(); my_delay_ms(2);

 }
 void LCD_print(const char *s)
 {
	 while(*s){
		 LCD_data(*s++);
	 }
	 
 }
 
 void LCD_init()
 {
   LCD_CTRL_DDR |= (1<< LCD_RS)|(1<<LCD_E); // (POWER ON) PB2-PB3 as outputs.
   LCD_DATA_DDR |= 0X0F;//PD4-PD7 outputs
   my_delay_ms(20);// Wait >> 15ms after VCC 
   LCD_cmd(0x02);// 4-bit mode -(DB4=0,DB5 =1,DB6=0...)  
   LCD_cmd(0x28);//function	:4-bit,2 line,5x8
   LCD_cmd(0x0C);//Display on, cursor off
   LCD_cmd(0x06);//Entry:increment 
   LCD_cmd(0x01);//clear display
   my_delay_ms(2);//clear takes 1.52ms max    	 
 }
 
 /*ADC*/
 void ADC_init()
 {
	ADMUX = (1<<REFS0);// AVcc with external,ADC0=PC0 REF DATA SHEET PAGE:217 -23.9.1  
	ADCSRA = (1<<ADEN)|(1<<ADPS1)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0);//Enable+prescalar:111-division factor 128
	
 }
 unsigned int ADC_read()
{
	ADCSRA |= (1<<ADSC);//Bit 6-ADSC:ADC Start conversion
	while(ADCSRA & (1<<ADSC));
	return ADC;
}   

 /*MAIN*/
 int main(){
	 char buffer[16];
	 unsigned int adc_val;
	 float temp_c;
	 
	 DDRB |=(1<<PB0);//LED on B0
	 
	 ADC_init();
	 uart_init();
	 LCD_init();
	 
	 LCD_print("Temp System");
	 _delay_ms(1000);
	 LCD_cmd(0x01);
	 
	while (1)
	{
		adc_val=ADC_read();
		temp_c = (adc_val * 500.0) / 1024.0;
		
		LCD_cmd(0X80);//line 1,col 0
		sprintf(buffer,"Temperature: %.1f C\r\n",temp_c);
		uart_print(buffer);
		
		PORTB ^=(1<<PB0);//Toggle LED on PB0 
		_delay_ms(500);
	}
	
		
} 
	 
	 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
//