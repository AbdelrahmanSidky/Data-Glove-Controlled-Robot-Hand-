/*
 * spi.h
 *
 * Created: 11/16/2025 3:52:41 PM
 *  Author: abdel
 */ 


#ifndef SPI_H_
#define SPI_H_

void SPI_SS_high(void);

void SPI_SS_low(void);

void SPI_init(void);

uint8_t SPI_transfer(uint8_t data);

#endif /* SPI_H_ */