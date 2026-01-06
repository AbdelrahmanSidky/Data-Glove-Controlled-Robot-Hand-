/*
 * adc.c
 *
 * Created: 11/25/2025 3:38:18 PM
 *  Author: abdel
 */ 

#include <avr/io.h>
#define F_CPU 16000000UL
#include <util/delay.h>

void ADC_init(void){
	ADCSRA = 0x87;
	ADMUX = 0x40;
}

uint16_t ADC_get_data(uint8_t channel){
	if (channel < 8){
		ADMUX = ((ADMUX & 0xf0) | channel);
		_delay_us(10);
		ADCSRA |= (1<<ADIF);
		ADCSRA |= (1<<ADSC);
		while((ADCSRA & (1 << ADIF)) == 0);
		return ADC;
	}
	else
		return 1;
}