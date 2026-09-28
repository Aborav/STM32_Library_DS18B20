#include "ds18b20.h"

// ==================== DEFINES ====================

// ==================== PRIVATE FUNCTIONS ====================
/**
 * @brief      Delay function in microseconds.
 * @param[in]   micros: Number of microseconds to delay.
 * @return     None.
 */
__STATIC_INLINE void DS18B20_DelayMicro(__IO uint32_t micros) {
    micros *= (SystemCoreClock / 1000000) / 14;
    // Wait till done
    volatile uint32_t i = micros;
    while (i--)
        __NOP();
    ;

    /*     // For 48 MHz: 16 iterations per microsecond
        uint32_t count = micros * 16;

        __asm__ volatile (
            "1: \n"
            "   sub %0, #1 \n"       // Decrement (doesn't set flags)
            "   cmp %0, #0 \n"       // Compare with zero
            "   bne 1b      \n"      // Branch if not equal
            : "+r" (count)
            :
            : "cc"
        ); */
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
/*=============SIGNLE SENSOR SUPPORT=======================*/
/**
 * @brief DS18B20 reset function
 * @param   None
 */
ds18b20_status_var DS18B20_ResetAndCheck(void) {
    uint8_t presence = 0;

    // Reset pulse
    DS18B20_DQ_0();
    DS18B20_US_DELAY(500); // min 480 us
    DS18B20_DQ_1();
    DS18B20_US_DELAY(65); // wait for response 60-240 us

    // Read presence pulse
    presence = DS18B20_DQ_READ();

    DS18B20_US_DELAY(500); // min 480 us
    DS18B20_DQ_1();        // release the bus
    return presence ? DS18B20_ERR
                    : DS18B20_OK; // 0 - sensor present, 1 - no sensor
}

/**
 * @brief DS18B20 init function
 * @param   None
 * @note    Configuration defines in .h file will be applied here
 */
void DS18B20_Init(void) {
    if (DS18B20_ResetAndCheck() != DS18B20_OK) {
        return;
    }
    DS18B20_WriteByte(DS18B20_CMD_SKIP_ROM);
    DS18B20_WriteByte(DS18B20_CMD_WRITE_SCRATCH);
    DS18B20_WriteByte(DS18B20_ALARM_HIGH_TEMP);
    DS18B20_WriteByte(DS18B20_ALARM_LOW_TEMP);
    DS18B20_WriteByte(DS18B20_RES);
}

/**
 * @brief  Request temperature measurement
 */
void DS18B20_TempRequest(void) {
    if (DS18B20_ResetAndCheck() != DS18B20_OK) {
        return;
    }
    DS18B20_WriteByte(DS18B20_CMD_SKIP_ROM);
    DS18B20_WriteByte(DS18B20_CMD_CONVERT_T);
}

/**
 * @brief  Read scratchpad
 * @param  data_arr: pointer to array !!! 9 bytes !!! where the read data will
 * be stored
 * @retval None
 */
void DS18B20_ReadScratchpad(uint8_t *data_arr) {
    if (data_arr == NULL)
        return;

    if (DS18B20_ResetAndCheck() != DS18B20_OK)
        return;

    DS18B20_WriteByte(DS18B20_CMD_SKIP_ROM);
    DS18B20_WriteByte(DS18B20_CMD_READ_SCRATCH);
    for (uint8_t i = 0; i < 9; i++) {
        data_arr[i] = DS18B20_ReadByte();
    }
}

/**
 * @brief  Read error status
 * @return  Error status
 */
uint8_t DS18B20_ReadError(void) {
    uint8_t log = 0;
    return log;
}

/**
 * @brief  Read temperature
 * @return Temperature in Celsius (int8_t)
 * -1 if no sensor detected after reset
 * @note accuracy of DS18B20 is 0.5°C
 * no profit for me to use float
 */
int8_t DS18B20_ReadTemp(void) {
    if (DS18B20_ResetAndCheck() != DS18B20_OK) {
        return -126;
    }
    uint8_t temp[2];

    DS18B20_WriteByte(DS18B20_CMD_SKIP_ROM);
    DS18B20_WriteByte(DS18B20_CMD_READ_SCRATCH);
    for (uint8_t i = 0; i < 2; i++) {
        temp[i] = DS18B20_ReadByte();
    }
    DS18B20_ResetAndCheck();

    return temp[0] >> 4 | temp[1] << 4;
}

/**
 * @brief Read the ID of a sensor
 * @param[out] id pointer to store ID
 * @return none
 * @note only 1 sensor at the bus
 */
void DS18B20_ReadID(uint8_t *id) {
    if (id == NULL)
        return;

    if (DS18B20_ResetAndCheck() != DS18B20_OK)
        return;

    DS18B20_WriteByte(DS18B20_CMD_READ_ROM);
    for (uint8_t i = 0; i < 8; i++) {
        id[i] = DS18B20_ReadByte();

        // check if the sensor is a DS18B20
        if (id[0] != 0x28) {
            memset(id, 0, 8);  // clear id array
            DS18B20_ResetAndCheck();
            return;
        }
    }

    __NOP();
}

/*=============MULTIPLE SENSOR SUPPORT=======================*/
/**
 * @brief Initialize multiple sensors on the bus
 * @param[in] id sensor ID to initialize
 * @return none
 */
void DS18B20_MULT_Init(uint8_t *id) {
    if (id == NULL)
        return;

    if (DS18B20_ResetAndCheck() != DS18B20_OK) {
        return;
    }

    // set the ID
    DS18B20_WriteByte(DS18B20_CMD_MATCH_ROM);
    for (uint8_t i = 0; i < 8; i++) {
        DS18B20_WriteByte((uint8_t)id[i]);
    }

    // Push configuration
    DS18B20_WriteByte(DS18B20_CMD_WRITE_SCRATCH);
    DS18B20_WriteByte(DS18B20_ALARM_HIGH_TEMP);
    DS18B20_WriteByte(DS18B20_ALARM_LOW_TEMP);
    DS18B20_WriteByte(DS18B20_RES);
}

/**
 * @brief Request temperature from sensor
 * @param[in] id pointer to the ID of the sensor
 * @return none
 */
void DS18B20_MULT_TempRequest(uint8_t *id) {
    if (id == NULL)
        return;

    if (DS18B20_ResetAndCheck() != DS18B20_OK) {
        return;
    }

    // set the ID
    DS18B20_WriteByte(DS18B20_CMD_MATCH_ROM);
    for (uint8_t i = 0; i < 8; i++) {
        DS18B20_WriteByte((uint8_t)id[i]);
    }

    DS18B20_WriteByte(DS18B20_CMD_CONVERT_T);
}

/**
 * @brief Read temperature from sensor
 * @param[in] id pointer to the ID of the sensor
 * @return temperature in int8_t
 * if error return -1
 */
int8_t DS18B20_MULT_ReadTemp(uint8_t *id) {
    if (id == NULL)
        return -1;

    if (DS18B20_ResetAndCheck() != DS18B20_OK) {
        return -1;
    }

    uint8_t temp[2];

    // set the ID
    DS18B20_WriteByte(DS18B20_CMD_MATCH_ROM);
    for (uint8_t i = 0; i < 8; i++) {
        DS18B20_WriteByte((uint8_t)id[i]);
    }

    // read temperature
    DS18B20_WriteByte(DS18B20_CMD_READ_SCRATCH);
    for (uint8_t i = 0; i < 2; i++) {
        temp[i] = DS18B20_ReadByte();
    }
    DS18B20_ResetAndCheck();

    return temp[0] >> 4 | temp[1] << 4;
}