/*
 * Robot_Hand.c
 *
 * Created: 11/16/2025 1:07:04 PM
 * Author : abdel
 */ 

#include <avr/io.h>
#define F_CPU 16000000UL 
#include <util/delay.h>
#include <avr/interrupt.h>

#include "SPI/spi.h"
#include "NRF24/nrf24.h"

#define servo0_pin  3
#define servo1_pin  4
#define servo2_pin  5
#define servo3_pin  6
#define servo4_pin  7

#define NUM_SERVO  5

volatile uint16_t servo_puls_us[5] = {2000, 2000, 600, 600, 600};
volatile uint16_t frame_time_us = 0; // counter

volatile uint8_t servos_state = 0;

uint16_t map_u16(uint16_t x,uint16_t in_min, uint16_t in_max, uint16_t out_min, uint16_t out_max);

void updateServo(void);

int main(void){
	DDRD |= (1 << servo1_pin) | (1 << servo2_pin) | (1 << servo3_pin)
			| (1 << servo4_pin) | (1 << servo0_pin);
	TCCR1A = 0;
	TCCR1B = (1 << WGM12) | (1 << CS11);
	OCR1A = 19; // interrupt every 10 us
	TIMSK1 = (1 << OCIE1A);
	sei();
    SPI_init();
	nrf24_init_Rx();
	uint8_t raw_data[10] = {0,0,0,0,0,0,0,0,0,0};
	uint16_t clean_data[5] = {1000, 1000, 1000, 1000, 1000};
	DDRC |= 1 | (1<<5);
	PORTC |= (1<<5);
	_delay_ms(1000);
	PORTC &= ~(1<<5);
	while (1) {
		if (nrf24_receive(raw_data)){
			PORTC |= 1;
			for (int i = 0; i < 10;i += 2){
				clean_data[(i*5)/10] = ((uint16_t)raw_data[i+1] << 8) | raw_data[i];
			}
			if (clean_data[0] >= 700)
				servo_puls_us[0] = 2000;
			else if(clean_data[0] <= 700)
				servo_puls_us[0] = 700;
			if (clean_data[1] >= 700)
				servo_puls_us[1] = 2000;
			else if(clean_data[1] <= 700)
				servo_puls_us[1] = 700;
			
			if (clean_data[2] >= 700)
				servo_puls_us[2] = 700;
			else if(clean_data[2] <= 700)
				servo_puls_us[2] = 2000;
			if (clean_data[3] >= 700)
				servo_puls_us[3] = 700;
			else if(clean_data[3] <= 700)
				servo_puls_us[3] = 2000;
			if (clean_data[4] >= 700)
				servo_puls_us[4] = 700;
			else if(clean_data[4] <= 700)
				servo_puls_us[4] = 2000;	
			
//			servo_puls_us[0] = map_u16(clean_data[0],400,1023,600,2000);
//			servo_puls_us[1] = map_u16(clean_data[1],400,1023,600,2000);
//			servo_puls_us[2] = map_u16(clean_data[2],400,1023,2000,600);
//			servo_puls_us[3] = map_u16(clean_data[3],400,1023,2000,600);
//			servo_puls_us[4] = map_u16(clean_data[4],400,1023,2000,600);
			updateServo();
			_delay_ms(1000);
			PORTC &= ~(1);
		}
	}
}

void updateServo(void){
	PORTD &= ~((1 << servo1_pin) | (1 << servo2_pin) | (1 << servo3_pin)
				| (1 << servo4_pin) | (1 << servo0_pin));
	frame_time_us = 0;
	TCNT1 = 0;
}

uint16_t map_u16(uint16_t x,uint16_t in_min, uint16_t in_max, uint16_t out_min, uint16_t out_max){
	return (((uint32_t)(x- in_min)*(out_max - out_min))/(in_max - in_min)) + out_min;
}

ISR(TIMER1_COMPA_vect){
	if(frame_time_us == 0){
		PORTD = (1 << servo1_pin) | (1 << servo2_pin) | (1 << servo3_pin)
		        | (1 << servo4_pin) | (1 << servo0_pin);
		servos_state = 0x1f;
	}
	// servo 0
	if((servos_state & (1 << 0)) && (frame_time_us >= servo_puls_us[0])){
		PORTD &= ~(1 << servo0_pin);
		servos_state &= ~(1 << 0);
	}
	// servo 1
	if((servos_state & (1 << 1)) && (frame_time_us >= servo_puls_us[1])){
		PORTD &= ~(1 << servo1_pin);
		servos_state &= ~(1 << 1);
	}
	// servo 2
	if((servos_state & (1 << 2)) && (frame_time_us >= servo_puls_us[2])){
		PORTD &= ~(1 << servo2_pin);
		servos_state &= ~(1 << 2);
	}
	// servo 3
	if((servos_state & (1 << 3)) && (frame_time_us >= servo_puls_us[3])){
		PORTD &= ~(1 << servo3_pin);
		servos_state &= ~(1 << 3);
	}
	// servo 4
	if((servos_state & (1 << 4)) && (frame_time_us >= servo_puls_us[4])){
		PORTD &= ~(1 << servo4_pin);
		servos_state &= ~(1 << 4);
	}
	
	frame_time_us += 10; // counter +10us
	
	if(frame_time_us >= 20000){
		frame_time_us = 0;
	}
}
	


//		uint16_t data[5] = {2000, 2000, 600, 600, 600};
//		uint16_t data2[5] = {600, 600, 2000, 2000, 2000};
//		for (int i = 0; i < 5; i++){
//			servo_puls_us[i] = data[i];
//		}
//		updateServo();
//		_delay_ms(1000);
//		for (int i = 0; i < 5; i++){
//			servo_puls_us[i] = data2[i];
//		}
//		updateServo();
//		_delay_ms(1000);