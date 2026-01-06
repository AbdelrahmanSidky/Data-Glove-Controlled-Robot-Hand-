/*
 * nrf24.h
 *
 * Created: 11/16/2025 4:49:39 PM
 *  Author: abdel
 */ 


#ifndef NRF24_H_
#define NRF24_H_

void nrf24_init_tx(void);

void nrf24_init_Rx(void);

void nrf24_transmit(uint8_t * data, uint8_t length);

uint8_t nrf24_receive(uint8_t *data);

#endif /* NRF24_H_ */