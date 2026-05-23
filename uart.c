/*
 * uart.c
 *
 * Created: 5/19/2026 6:41:41 AM
 *  Author: ABDUL MUHSIN K
 */ 
#include "uart.h"
#include <avr/io.h>

 /*sets up UART to send data at 9600 baud at 16MHz*/
//UBRRO Register
 void uart_init(){
	 UBRR0 = 103;//UBRR=(Fcpu/16xBaud)-1 =(16000000/16x9600)-1
	 UCSR0B=(1<<TXEN0);//BIT 3 TXENO =1 Enable transmitter
	 UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);//UCS01:00=11 = 8 data bits
 }
/* sends one character to PC */
//UDRE0 FLAG =1 When transmit buffer empty 
void uart_send(char c)
{
	while(!(UCSR0A & (1<<UDRE0)));//Bit 5:UDREn=1 when TX buffer empty
	UDR0 = c;//Writing UDR0 Loads TX buffer, clear UDRE0
}
/* Sends a whole string to PC*/
void uart_print(const char *s)
{
	while(*s){    //Loop until null terminator '\0'
		uart_send(*s++);// send char, then increment pointer
	}
	
}