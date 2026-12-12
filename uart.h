#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "core/stm32f411.h"
#include "core/core_cm4.h"
#include "ring_buffer/ring_buffer.h"

#ifdef USE_APP_CONFIG
#include "app_config.h"
#endif

#define UART_MODE_TX_ONLY 0U
#define UART_MODE_RX_ONLY 1U
#define UART_MODE_TX_POLL_RX_IRQ 2U
#define UART_MODE_TX_RX_POLLING 3U
#define UART_MODE_TX_ISR 4U

/* FALLBACK SAFE DEFAULTS */
#ifndef TARGET_UART_MODE
#define TARGET_UART_MODE UART_MODE_TX_POLL_RX_IRQ
#endif

#ifndef UART_TX_BUFFER_SIZE
#define UART_TX_BUFFER_SIZE 32U
#endif

#ifndef UART_RX_RING_BUFFER_SIZE
#define UART_RX_RING_BUFFER_SIZE 16U
#endif

#ifndef TARGET_UART_BRR
// for my 16 MHz processor clock: USARTDIV  = 8.6805 => Mantissa (integer part)  = 8 = 0x8
// fraction = 0.6805 * 16 = 10.88 => rounded to 11 = 0xB
// the resulting USART_BRR = 0x008B
#define TARGET_UART_BRR 0x008BUL
#endif

#ifndef USART2_CLK_MANAGED_EXTERNALLY
#define USART2_ENABLE_CLK()         \
    do                              \
    {                               \
        RCC->AHB1ENR |= (1U << 0);  \
        RCC->APB1ENR |= (1U << 17); \
    } while (0)
#else
#define USART2_ENABLE_CLK() \
    do                      \
    {                       \
    } while (0) /* clocks managed by system_clocks_init() */
#endif

#ifndef USART2_GPIO_MANAGED_EXTERNALLY
#define USART2_INIT_GPIO()                            \
    do                                                \
    {                                                 \
        GPIOA->MODER &= ~((0x3U << 6) | (0x3U << 4)); \
        GPIOA->MODER |= (0x2U << 6) | (0x2U << 4);    \
        GPIOA->AFRL &= ~((0xFU << 12) | (0xFU << 8)); \
        GPIOA->AFRL |= (0x7U << 12) | (0x7U << 8);    \
    } while (0)
#else
#define USART2_INIT_GPIO() \
    do                     \
    {                      \
    } while (0)
#endif

void usart2_init(void);
void usart2_dma_tx_init(void);
void usart2_write_char(char c);
void usart2_write_string(char *string, int len);
void usart2_wait_tx_complete(void);

#if ((TARGET_UART_MODE == UART_MODE_RX_ONLY) || (TARGET_UART_MODE == UART_MODE_TX_POLL_RX_IRQ))
typedef void (*usart2_irq_callback_t)(bool stored, uint8_t byte);
void USART2_Register_Callback(usart2_irq_callback_t cb);
uint32_t usart2_rx_used_space();
bool usart2_rx_pop(uint8_t *byte);
uint32_t usart2_get_ore_count(void);
uint32_t usart2_get_fe_count(void);
#endif

#if (TARGET_UART_MODE == UART_MODE_TX_ISR)
void usart2_tx_write(const uint8_t *data, uint16_t len);
uint32_t usart2_get_drop_counter(void);
#endif

#endif
