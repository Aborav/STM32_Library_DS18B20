#ifndef DS18B20_H
#define DS18B20_H

#include "main.h"

/*
 * SHORT INSTRUCTION FOR USE:
 * ==========================
 * 1. Configure delay function DS18B20_DelayMicro
 * 2. Configure GPIO
 * 3. Choose resolution
 * 4. Read ID if you use more than one sensor
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdint.h>
#include <string.h>

/*==================== CONFIG ====================*/

// GPIO
#define DS18B20_DQ_1()                                                         \
    LL_GPIO_SetOutputPin(DS18B20_DQ_GPIO_Port, DS18B20_DQ_Pin)
#define DS18B20_DQ_0()                                                         \
    LL_GPIO_ResetOutputPin(DS18B20_DQ_GPIO_Port, DS18B20_DQ_Pin)
#define DS18B20_DQ_READ()                                                      \
    LL_GPIO_IsInputPinSet(DS18B20_DQ_GPIO_Port, DS18B20_DQ_Pin)
#define DS18B20_US_DELAY(us) DS18B20_DelayMicro(us)

// Resolution
#define DS18B20_RES_9_BIT // 94ms conversion time
// #define DS18B20_RES_10_BIT //188ms conversion time
// #define DS18B20_RES_11_BIT //375ms conversion time
// #define DS18B20_RES_12_BIT // 750ms conversion time

// Alarms
#define DS18B20_ALARM_HIGH_TEMP 125
#define DS18B20_ALARM_LOW_TEMP -55

// Features
// #define DS18B20_USE_CRC

/*==================== REGISTERS ====================*/

// Commands
#define DS18B20_CMD_CONVERT_T 0x44     // Start temperature conversion
#define DS18B20_CMD_WRITE_SCRATCH 0x4E // Write to scratchpad
#define DS18B20_CMD_READ_SCRATCH 0xBE  // Read scratchpad
#define DS18B20_CMD_COPY_SCRATCH 0x48  // Copy scratchpad to EEPROM
#define DS18B20_CMD_RECALL_E2 0xB8     // Recall from EEPROM
#define DS18B20_CMD_READ_POWER 0xB4    // Read power supply type
#define DS18B20_CMD_SEARCH_ROM 0xF0    // Search ROM codes
#define DS18B20_CMD_READ_ROM 0x33      // Read ROM code (only 1 sensor)
#define DS18B20_CMD_MATCH_ROM 0x55     // Match ROM code
#define DS18B20_CMD_SKIP_ROM 0xCC      // Skip ROM (only 1 sensor)
#define DS18B20_CMD_ALARM_SEARCH 0xEC  // Search sensors with alarm

// Scratchpad structure
#define DS18B20_SCRATCH_TEMP_LSB 0  // Temperature LSB
#define DS18B20_SCRATCH_TEMP_MSB 1  // Temperature MSB
#define DS18B20_SCRATCH_TH 2        // High alarm register (TH)
#define DS18B20_SCRATCH_TL 3        // Low alarm register (TL)
#define DS18B20_SCRATCH_CONFIG 4    // Configuration register
#define DS18B20_SCRATCH_RESERVED 5  // Reserved
#define DS18B20_SCRATCH_RESERVED2 6 // Reserved
#define DS18B20_SCRATCH_RESERVED3 7 // Reserved
#define DS18B20_SCRATCH_CRC 8       // CRC byte

// Configuration register bits
#define DS18B20_CONFIG_RES_MASK 0x60 // Bits R0, R1 (5 and 6)
#define DS18B20_CONFIG_RES_9 0x00    // 9-bit resolution
#define DS18B20_CONFIG_RES_10 0x20   // 10-bit resolution
#define DS18B20_CONFIG_RES_11 0x40   // 11-bit resolution
#define DS18B20_CONFIG_RES_12 0x60   // 12-bit resolution

// Resolution table
#ifdef DS18B20_RES_9_BIT
#define DS18B20_RES 0b00011111
#endif

#ifdef DS18B20_RES_10_BIT
#define DS18B20_RES 0b00111111
#endif

#ifdef DS18B20_RES_11_BIT
#define DS18B20_RES 0b01011111
#endif

#ifdef DS18B20_RES_12_BIT
#define DS18B20_RES 0b01111111
#endif

// Error
#define DS18B20_ERR_PRES 0
#define DS18B20_ERR_WRONG_ID 1

/*==================== TypeDef/ Enum / Variables ====================*/
typedef enum {
    DS18B20_OK = 0,
    DS18B20_ERR = 1,
} ds18b20_status_var;

/*==================== FUNCTION PROTOTYPES ====================*/

// Static functions
//__STATIC_INLINE void DS18B20_DelayMicro(__IO uint32_t micros);
//__STATIC_INLINE void DS18B20_WriteBit(uint8_t bit);
//__STATIC_INLINE uint8_t DS18B20_ReadBit(void);
// static void DS18B20_WriteByte(uint8_t data);
// static uint8_t DS18B20_ReadByte(void);

// Single sensor in use
ds18b20_status_var DS18B20_ResetAndCheck(void);
void DS18B20_Init(void);
void DS18B20_TempRequest(void);
void DS18B20_ReadScratchpad(uint8_t *data_arr);
int8_t DS18B20_ReadTemp(void);
void DS18B20_ReadID(uint8_t *id);

// Multiple sensors in use
void DS18B20_MULT_Init(uint8_t *id);
void DS18B20_MULT_TempRequest(uint8_t *id);
int8_t DS18B20_MULT_ReadTemp(uint8_t *id);

#ifdef __cplusplus
}
#endif

#endif // DS18B20_H
