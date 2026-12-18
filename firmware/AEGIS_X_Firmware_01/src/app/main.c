
#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	// PB0 as output
	DDRB |= (1 << PB0);

	// Keep motor PWM disabled
	DDRB |= (1 << PB3);
	PORTB &= ~(1 << PB3);

	while (1)
	{
		PORTB ^= (1 << PB0);
		_delay_ms(500);
	}
}
