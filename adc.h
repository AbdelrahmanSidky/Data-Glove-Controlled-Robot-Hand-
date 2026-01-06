/*
 * adc.h
 *
 * Created: 11/25/2025 3:38:43 PM
 *  Author: abdel
 */ 


#ifndef ADC_H_
#define ADC_H_

#define ADC_ch0		0
#define ADC_ch1		1
#define ADC_ch2		2
#define ADC_ch3		3
#define ADC_ch4		4

void ADC_init(void);

uint16_t ADC_get_data(uint8_t channel);


#endif /* ADC_H_ */