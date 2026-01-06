/*
 * robo_glove.c
 *
 * Created: 11/25/2025 10:10:00 AM
 * Author : abdel
 */ 

#include <avr/io.h>
#define F_CPU 16000000UL
#include <util/delay.h>
#include "SPI/spi.h"
#include "nrf24/nrf24.h"
#include "ADC/adc.h"

#define S_a  1
#define S_b  2
#define S_c  3
#define S_d  4
#define S_e  5
#define S_f  6
#define S_g  7

void display_7S(char Sa,char Sb,char Sc,char Sd,char Se,char Sf,char Sg);

int main(void){
	SPI_init();
	nrf24_init_tx();
	ADC_init();
	uint8_t data[10] = {0,0,0,0,0,0,0,0,0,0};
	while (1){
		for (int i = 0; i < 10; i += 2){
			uint16_t adc_data = ADC_get_data(i*(5/10));
			data[i] = adc_data & 0xff;
			data[i+1] = (adc_data >> 8) & 0xff;
		}
		display_7S(1,1,1,1,1,1,1);
		_delay_ms(1000);
		nrf24_transmit(data, 10);
		display_7S(1,1,1,1,1,1,0);
		_delay_ms(1000);
    }
}





//uint16_t map_u16(uint16_t x,uint16_t in_min, uint16_t in_max, uint16_t out_min, uint16_t out_max);

//int main(void){
//	SPI_init();
//	nrf24_init_tx();
//	ADC_init();
//	uint8_t data[10] = {0,0,0,0,0,0,0,0,0,0};
//	DDRD = 0xff;
//	while (1){
//		uint16_t adc_data = ADC_get_data(0);
//		
//		uint16_t i = map_u16(adc_data,0,1000,0,9); 
//		switch(i){
//			case 0:
//			display_7S(1,1,1,1,1,1,0);
//			break;
//			case 1:
//			display_7S(0,1,1,0,0,0,0);
//			break;
//			case 2:
//			display_7S(1,1,0,1,1,0,1);
//			break;
//			case 3:
//			display_7S(1,1,1,1,0,0,1);
//			break;
//			case 4:
//			display_7S(0,1,1,0,0,1,1);
//			break;
//			case 5:
//			display_7S(1,0,1,1,0,1,1);
//			break;
//			case 6:
//			display_7S(1,0,1,1,1,1,1);
//			break;
//			case 7:
//			display_7S(1,1,1,0,0,0,0);
//			break;
//			case 8:
//			display_7S(1,1,1,1,1,1,1);
//			break;
//			case 9:
//			display_7S(1,1,1,1,0,1,1);
//			break;
//		}
//		
//    }
//}
//
//uint16_t map_u16(uint16_t x,uint16_t in_min, uint16_t in_max, uint16_t out_min, uint16_t out_max){
//	return (((uint32_t)(x- in_min)*(float)(out_max - out_min))/(in_max - in_min)) + out_min;
//}
//
void display_7S(char Sa,char Sb,char Sc,char Sd,char Se,char Sf,char Sg){
	Sa == 1? (PORTD |= (1<<S_a)) : (PORTD &= ~(1<<S_a));
	Sb == 1? (PORTD |= (1<<S_b)) : (PORTD &= ~(1<<S_b));
	Sc == 1? (PORTD |= (1<<S_c)) : (PORTD &= ~(1<<S_c));
	Sd == 1? (PORTD |= (1<<S_d)) : (PORTD &= ~(1<<S_d));
	Se == 1? (PORTD |= (1<<S_e)) : (PORTD &= ~(1<<S_e));
	Sf == 1? (PORTD |= (1<<S_f)) : (PORTD &= ~(1<<S_f));
	Sg == 1? (PORTD |= (1<<S_g)) : (PORTD &= ~(1<<S_g));
}



//int main(void){
//	SPI_init();
//	nrf24_init_tx();
//	ADC_init();
//	uint8_t data[10] = {0,0,0,0,0,0,0,0,0,0};
//	uint8_t count = 1023;
//	DDRC = 0;
//	for (int i = 0; i < 10; i += 2){
//		data[i] = count & 0xff;
//		data[i+1] = (count >> 8) & 0xff;
//	}
//	DDRC |= 1<<5;
//	nrf24_transmit(data, 10);
//	while (1){
//		while((PINC & 1) == 0){}
//		PORTC |= 1<<5;
//		count -= 100;
//		for (int i = 0; i < 10; i += 2){
//			data[i] = count & 0xff;
//			data[i+1] = (count >> 8) & 0xff;
//		}
//		nrf24_transmit(data, 10);
//		if (count < 400){
//			count = 1023+100;
//		}
//		_delay_ms(1000);
//		PORTC &= ~(1<<5);
//	}
//}