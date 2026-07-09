#include "ds18b20.h"

// ==================== PRIVATE VARIABLES ====================

// ==================== PRIVATE FUNCTIONS ====================
/**
 * @brief      Delay function in microseconds.
 * @param[in]   micros: Number of microseconds to delay.
 * @return     None.
 */
__STATIC_INLINE void DS18B20_DelayMicro(__IO uint32_t micros) {
    micros *= (SystemCoreClock / 1000000) / 9;
    // Wait till done
    while (micros--)
        ;
}

/**
 * @brief   Write a bit on the DS18B20 bus.
 * @param[in]   bit: Bit to write (0 or 1).
 * @return     None.
 */
__STATIC_INLINE void DS18B20_WriteBit(uint8_t bit) {
    DS18B20_DQ_0();
    // 60 < T < 120 for 0
    // 1 < T < infinity for 1
    DS18B20_US_DELAY(bit?3:65); 
    DS18B20_DQ_1();
    DS18B20_US_DELAY(bit?65:3); 
}

/**
 * @brief   Read a bit from the DS18B20 bus.
 * @return     Bit read from the bus.
 */
__STATIC_INLINE uint8_t DS18B20_ReadBit(void) {
    uint8_t bit=0;

    DS18B20_DQ_0();
    DS18B20_US_DELAY(2);
    DS18B20_DQ_1();
    DS18B20_US_DELAY(13); // 15 us = 2 + 13 us
    bit = DS18B20_DQ_READ();
    DS18B20_US_DELAY(45);
    return bit;
}
// ==================== PUBLIC FUNCTIONS ====================

void DS18B20_Init(void) {

    DS18B20_ResetAndCheck();

    // Set bus high (idle state)
    DS18B20_DQ_1();

    // Small delay after initialization
    DS18B20_US_DELAY(10);
}

uint8_t DS18B20_ResetAndCheck(void) {
    uint8_t presence = 0;

    // Reset pulse
    DS18B20_DQ_0();
    DS18B20_US_DELAY(500); //min 480 us
    DS18B20_DQ_1();
    DS18B20_US_DELAY(150); // wait for response 60-240 us

    // Read presence pulse
    presence = DS18B20_ReadBit();

    DS18B20_US_DELAY(500); //min 480 us
    DS18B20_DQ_1(); //release the bus
    return presence; // 0 - sensor present, 1 - no sensor
}

void DS18B20_WriteByte(uint8_t data) {
    DS18B20_DQ_0();
    DS18B20_US_DELAY(2);

    for (uint8_t i = 0; i < 8; i++) {

        if (data & (0x01 << i)) { // LSB first
            DS18B20_DQ_1();
        } else {
            DS18B20_DQ_0();
        }
        DS18B20_US_DELAY(60);
    }
    DS18B20_DQ_1();
    DS18B20_US_DELAY(2);
}

uint8_t DS18B20_ReadByte(void) {
    uint8_t data = 0;

    // Read LSB first (bit 0 first)
    for (uint8_t i = 0; i < 8; i++) {
        // Shift left to make room for new bit at LSB position
        data <<= 1;
        uint8_t bit = 0;

        DS18B20_DQ_0();
        DS18B20_US_DELAY(2);
        DS18B20_US_DELAY(10);

        bit = DS18B20_ReadBit();
        DS18B20_US_DELAY(50);

        return bit;
        if (DS18B20_ReadBit()) {
            // Set LSB to 1 if read bit is 1
            data |= 0x01;
        }
        // If read bit is 0, LSB remains 0
    }

    return data;
}
