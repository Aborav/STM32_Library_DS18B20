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
    DS18B20_US_DELAY(bit ? 3 : 65);
    DS18B20_DQ_1();
    DS18B20_US_DELAY(bit ? 65 : 3);
}

/**
 * @brief   Read a bit from the DS18B20 bus.
 * @return     Bit read from the bus.
 */
__STATIC_INLINE uint8_t DS18B20_ReadBit(void) {
    uint8_t bit = 0;

    DS18B20_DQ_0();
    DS18B20_US_DELAY(2); // 1us in the data sheet
    DS18B20_DQ_1();
    DS18B20_US_DELAY(13); // 15us = 2 + 13
    bit = DS18B20_DQ_READ();
    DS18B20_US_DELAY(45);
    return bit;
}

/**
 * @brief   Write a byte to the DS18B20 bus.
 * @param     data   Byte to write.
 */
static void DS18B20_WriteByte(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        DS18B20_WriteBit(data >> i & 0x01);
        DS18B20_US_DELAY(5); // protection
    }
}

/**
 * @brief   Read a byte from the DS18B20 bus.
 * @return    Byte read from the DS18B20 bus.
 */
static uint8_t DS18B20_ReadByte(void) {
    uint8_t data = 0;

    for (uint8_t i = 0; i < 8; i++) {
        data += DS18B20_ReadBit() << i;
    }

    return data;
}
// ==================== PUBLIC FUNCTIONS ====================

/**
 * @brief DS18B20 init function
 * @param   None
 * @return  None
 * @note    Configuration defines in .h file will be applied here
 */
void DS18B20_Init(void) {
    DS18B20_ResetAndCheck();

#ifdef DS18B20_ONE_SENSOR
    DS18B20_WriteByte(DS18B20_CMD_SKIPROM);
#endif

#ifdef DS18B20_MULT_SENSORS
#endif

    DS18B20_WriteByte();
}

/**
 * @brief DS18B20 reset function
 * @param   None
 * @return  None
 */
uint8_t DS18B20_ResetAndCheck(void) {
    uint8_t presence = 0;

    // Reset pulse
    DS18B20_DQ_0();
    DS18B20_US_DELAY(500); // min 480 us
    DS18B20_DQ_1();
    DS18B20_US_DELAY(150); // wait for response 60-240 us

    // Read presence pulse
    presence = DS18B20_ReadBit();

    DS18B20_US_DELAY(500); // min 480 us
    DS18B20_DQ_1();        // release the bus
    return presence;       // 0 - sensor present, 1 - no sensor
}
