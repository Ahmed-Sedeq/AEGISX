#include "project_config.h"
#include "rs485.h"
#include "system_tick.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

static volatile uint8_t rx_buffer[MODBUS_RX_BUFFER_SIZE];
static volatile uint8_t rx_length = 0U;
static volatile uint8_t rx_overflow = 0U;
static volatile uint32_t rx_last_byte_ms = 0UL;

static void rs485_set_receive_mode(void)
{
#if NODE_ID == 1U
    PORTD &= (uint8_t)~(1U << RS485_DE_BIT);
#else
    PORTB &= (uint8_t)~(1U << RS485_DE_BIT);
#endif
}

static void rs485_set_transmit_mode(void)
{
#if NODE_ID == 1U
    PORTD |= (1U << RS485_DE_BIT);
#else
    PORTB |= (1U << RS485_DE_BIT);
#endif
}

void rs485_init(void)
{
    /* Hardware USART pins: PD0/RXD input, PD1/TXD output. */
    DDRD &= (uint8_t)~(1U << PD0);
    DDRD |= (1U << PD1);
#if NODE_ID == 1U
    DDRD |= (1U << RS485_DE_BIT);
#else
    DDRB |= (1U << RS485_DE_BIT);
#endif
    rs485_set_receive_mode();

    /* 9600 baud at 16 MHz, 8 data bits, no parity, one stop bit. */
    UBRRH = 0U;
    UBRRL = UART_UBRR_9600;
    UCSRA = 0U;
    UCSRC = (1U << URSEL) | (1U << UCSZ1) | (1U << UCSZ0);
    UCSRB = (1U << RXEN) | (1U << TXEN) | (1U << RXCIE);
}

ISR(USART_RXC_vect)
{
    uint8_t data = UDR;
    uint32_t now = system_tick_get_ms_from_isr();

    if (rx_overflow && ((uint32_t)(now - rx_last_byte_ms) > MODBUS_INTERCHAR_TIMEOUT_MS))
    {
        rx_overflow = 0U;
        rx_length = 0U;
    }

    if ((rx_length > 0U) &&
        ((uint32_t)(now - rx_last_byte_ms) > MODBUS_INTERCHAR_TIMEOUT_MS))
    {
        rx_length = 0U;
    }

    if (!rx_overflow)
    {
        if (rx_length < MODBUS_RX_BUFFER_SIZE)
        {
            rx_buffer[rx_length] = data;
            rx_length++;
        }
        else
        {
            rx_length = 0U;
            rx_overflow = 1U;
        }
    }
    rx_last_byte_ms = now;
}

uint8_t rs485_receive_frame(uint8_t *destination, uint8_t capacity)
{
    uint8_t copied = 0U;
    uint32_t now;

    if ((destination == 0) || (capacity == 0U)) return 0U;
    now = system_tick_get_ms();

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        if ((rx_length > 0U) && !rx_overflow &&
            ((uint32_t)(now - rx_last_byte_ms) >= MODBUS_FRAME_GAP_MS))
        {
            copied = (rx_length < capacity) ? rx_length : capacity;
            for (uint8_t index = 0U; index < copied; index++)
            {
                destination[index] = rx_buffer[index];
            }
            rx_length = 0U;
        }
        else if (rx_overflow &&
                 ((uint32_t)(now - rx_last_byte_ms) >= MODBUS_FRAME_GAP_MS))
        {
            rx_overflow = 0U;
            rx_length = 0U;
        }
    }
    return copied;
}

void rs485_send_frame(const uint8_t *data, uint8_t length)
{
    uint8_t index;
    if ((data == 0) || (length == 0U)) return;

    rs485_set_transmit_mode();
    UCSRA = (1U << TXC); /* Clear transmit-complete flag. */

    for (index = 0U; index < length; index++)
    {
        while ((UCSRA & (1U << UDRE)) == 0U) { }
        UDR = data[index];
    }

    while ((UCSRA & (1U << TXC)) == 0U) { }
    rs485_set_receive_mode();
}
