#include <stdint.h>
#include <stdio.h>

#define NUM_BITS    3

int main() {
    uint8_t zero = 0b100;
    uint8_t one = 0b110;

    // For fast mapping value (R, G, B) to SPI bits generated a table to map each value (0-255) to 3 bytes.
    uint8_t lut[256*NUM_BITS];
    for (uint16_t i = 0; i < 256; i++) {
        uint32_t spi_value = 0;
        for (uint8_t j = 0; j < 8; j++) {
            uint8_t sequence = (i & (1 << j)) ? one : zero;
            spi_value |= sequence << j*NUM_BITS;
        }

        lut[3*i] = (spi_value >> 16) & 0xFF;
        lut[3*i + 1] = (spi_value >> 8) & 0xFF;
        lut[3*i + 2] = spi_value & 0xFF;
    }

    printf("uint8_t lut[256*NUM_BITS] = {\n");
    for (uint16_t i = 0; i < 256; i++) {
        printf("    0x%x, 0x%x, 0x%x", lut[3*i], lut[3*i + 1], lut[3*i + 2]);
        if (i != 255)
            printf(",\n");
    }
    printf("\n}\n");
}

