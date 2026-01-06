/*
 * nrf24.c
 *
 * Created: 11/16/2025 4:46:53 PM
 *  Author: abdel
 */ 
#include <avr/io.h>
#define F_CPU 16000000UL
#include <util/delay.h>

#include "../SPI/spi.h"

#define CE_PIN 1
#define Number_Of_Data_Bytes  10

void nrf24_ce_high(){
	PORTB |= (1 << CE_PIN);
}

void nrf24_ce_low(){
	PORTB &= ~(1 << CE_PIN);
}

void nrf24_write_Register(uint8_t reg_add, uint8_t value){
	SPI_SS_low();
	
	SPI_transfer(0x20 | reg_add);
	
	SPI_transfer(value);
	
	SPI_SS_high();
}

uint8_t nrf24_read_Register(uint8_t reg_add){
	SPI_SS_low();
	
	SPI_transfer(0x00 | reg_add);
	
	uint8_t val = SPI_transfer(0xff);
	
	SPI_SS_high();

	return val;
}

void nrf24_write_Register_multi(uint8_t reg_add, uint8_t *data, uint8_t length){
	SPI_SS_low();
	SPI_transfer(0x20 | reg_add);
	for(uint8_t i = 0; i < length; i++){
		SPI_transfer(data[i]);
	}
	SPI_SS_high();
}

void nrf24_init_tx(void){
	DDRB |= (1 << CE_PIN);
	nrf24_ce_low();
	_delay_ms(100);
	
	// Tx mode, power up, and CRC enabled
	nrf24_write_Register(0x00, 0x0E);
	
	// enable acknowledgment on data pipe 0
	nrf24_write_Register(0x01, 0x01);
	
	// retransmit 15 times, 500us apart 
	nrf24_write_Register(0x04, 0x1f);
	
	// Sets the frequency channel: Frequency = 2400 + RF_CH (MHz)
	// sets channal 76 = 0x4c ---> 2476 GHz
	nrf24_write_Register(0x05, 0x4C);
	
	// set data rate 1Mbps, ser power to max
	nrf24_write_Register(0x06, 0x07);
	
	// set data size to 32 bytes a packet
	nrf24_write_Register(0x11, Number_Of_Data_Bytes);
	
	uint8_t address[5] = {0xE7, 0xE7, 0xE7, 0xE7, 0xE7};
	// set address of tx
	nrf24_write_Register_multi(0x10, address, 5);
	// set address of unit itself 
	nrf24_write_Register_multi(0x0A, address, 5);
	
	_delay_ms(10);
}

void nrf24_init_Rx(void){
	DDRB |= (1 << CE_PIN);
	nrf24_ce_low();
	_delay_ms(100);
	
	// Rx mode, power up, and CRC enabled
	nrf24_write_Register(0x00, 0x0F);
	
	// enable acknowledgment on data pipe 0
	nrf24_write_Register(0x01, 0x01);
	
	// enable pipe 0 for receiving 
	nrf24_write_Register(0x02, 0x01);
	
	// match Transmitter
	nrf24_write_Register(0x05, 0x4C);
	nrf24_write_Register(0x06, 0x07);
	nrf24_write_Register(0x11, Number_Of_Data_Bytes);
	
	// set address of unit itself 
	uint8_t rx_address[5] = {0xE7, 0xE7, 0xE7, 0xE7, 0xE7};
	nrf24_write_Register_multi(0x0A, rx_address, 5);
	
	// start receiving 
	nrf24_ce_high();	
}

void nrf24_transmit(uint8_t * data, uint8_t length){
	SPI_SS_low();
	// loading data command  
	SPI_transfer(0xA0);
	// load data
	for(uint8_t i = 0; i < length;i++){
		SPI_transfer(data[i]);
	}
	SPI_SS_high();
	// trigger to send
	nrf24_ce_high();
	_delay_us(15);
	nrf24_ce_low();
	
	_delay_ms(10);
	
	SPI_SS_low();
	SPI_transfer(0xE1); // clear the data
	SPI_SS_high();
}

uint8_t nrf24_receive(uint8_t *data){
	// read status register 
	uint8_t status = nrf24_read_Register(0x07);
	
	// check if data is received 
	// bit 6 is set --->  received
	if(status & 0x40){
		SPI_SS_low();
		
		// read data command 
		SPI_transfer(0x61);
		
		for(uint8_t i = 0; i < Number_Of_Data_Bytes; i++){
			data[i] = SPI_transfer(0xff);
		}
		SPI_SS_high();
		
		// clear the flag of "data is received"
		nrf24_write_Register(0x07, 0x40);
		
		SPI_SS_low();
		SPI_transfer(0xE2); // clear data buffer
		SPI_SS_high();
		
		return 1;
	}
	return 0;
}