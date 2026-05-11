#ifndef WS2812_H
#define WS2812_H

#include <stdint.h>

#define WS2812_NUM_LEDS  300

/* Initialize SPI1 + DMA for WS2812B output on PA7. */
void ws2812_init(void);

/* Set one LED's color in the framebuffer. Does not transmit. */
void ws2812_set(uint16_t index, uint8_t r, uint8_t g, uint8_t b);

/* Push the framebuffer to the strip via DMA. Returns immediately;
 * the transfer completes in the background. */
void ws2812_show(void);

/* True while a DMA transfer is in progress. */
int  ws2812_busy(void);

#endif
