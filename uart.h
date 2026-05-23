/*
 * uart.h
 *
 * Created: 5/19/2026 6:40:57 AM
 *  Author: ABDUL MUHSIN K
 */ 
#ifndef UART_H_
#define UART_H_

#include <stdint.h>
void uart_init(void);
void uart_send(char c);
void uart_print(const char *s);

#endif /*UART_H_*/