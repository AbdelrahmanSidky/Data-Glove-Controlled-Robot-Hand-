/*
 * CFile1.c
 *
 * Created: 11/16/2025 3:37:23 PM
 *  Author: abdel
 */ 

#include <avr/io.h>

#define SS_PIN PB2  // Slave Select Pin

void SPI_SS_high(void){
	PORTB |= (1 << SS_PIN);
}

void SPI_SS_low(void){
	PORTB &= ~(1 << SS_PIN);
}

void SPI_init(void){
	
	DDRB |= (1 << 3) | (1 << 5) | (1 << SS_PIN); // MOSI SCK
	
	DDRB &= ~(1 << 4); // MISO
	
	SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
	
	SPI_SS_high(); // Slave off
}

uint8_t SPI_transfer(uint8_t data){
	SPDR = data;
	
	while(!(SPSR & (1 << SPIF)));
	
	return SPDR;
}


