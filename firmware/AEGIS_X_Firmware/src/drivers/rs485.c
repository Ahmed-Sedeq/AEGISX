#include "project_config.h"
#include "rs485.h"
#include "system_tick.h"
#include <avr/interrupt.h>

static volatile uint8_t  g_rx_buf[RS485_BUF_SIZE];
static volatile uint8_t  g_rx_len     = 0U;
static volatile uint32_t g_last_rx_ms = 0UL;

static inline void rs485_set_tx(void)
{
    RS485_DIR_PORT |= (1 << RS485_DIR_PIN);
}

static inline void rs485_set_rx(void)
{
    RS485_DIR_PORT &= ~(1 << RS485_DIR_PIN);
}

void rs485_init(void)
{
    RS485_DIR_DDR |= (1 << RS485_DIR_PIN);
    rs485_set_rx();

    uint16_t ubrr = (uint16_t)((F_CPU / (16UL * MODBUS_BAUD)) - 1UL);
    UBRRH = (uint8_t)(ubrr >> 8);
    UBRRL = (uint8_t)(ubrr & 0xFFU);

    /* Enable RX, TX, and RX Complete Interrupt */
    UCSRB = (1 << RXEN) | (1 << TXEN) | (1 << RXCIE);
    /* 8N1 (URSEL required on ATmega32A when writing UCSRC) */
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
}

void rs485_send(const uint8_t *data, uint8_t len)
{
    if (len == 0U) {
        return;
    }

    rs485_set_tx();
    UCSRA |= (1 << TXC);    /* Clear transmit-complete flag */

    for (uint8_t i = 0U; i < len; i++) {
        while (!(UCSRA & (1 << UDRE))) {
            /* wait for empty transmit buffer */
        }
        UDR = data[i];
    }

    while (!(UCSRA & (1 << TXC))) {
        /* wait until final stop bit leaves shift register */
    }
    UCSRA |= (1 << TXC);

    rs485_set_rx();
}

uint8_t rs485_poll_frame(uint8_t *out_buf, uint8_t max_len)
{
    if (g_rx_len == 0U) {
        return 0U;
    }

    uint32_t now = system_tick_ms();
    uint32_t last;
    uint8_t sreg = SREG;
    cli();
    last = g_last_rx_ms;
    SREG = sreg;

    if ((now - last) < MODBUS_FRAME_GAP_MS) {
        return 0U;
    }

    cli();
    uint8_t count = g_rx_len;
    if (count > max_len) {
        count = max_len;
    }
    for (uint8_t i = 0U; i < count; i++) {
        out_buf[i] = g_rx_buf[i];
    }
    g_rx_len = 0U;
    SREG = sreg;

    return count;
}

ISR(USART_RXC_vect)
{
    uint8_t byte = UDR;
    if (g_rx_len < RS485_BUF_SIZE) {
        g_rx_buf[g_rx_len++] = byte;
    }
    g_last_rx_ms = system_tick_ms();
}
