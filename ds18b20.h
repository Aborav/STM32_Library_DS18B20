#ifndef DS18B20_H
#define DS18B20_H

#include "main.h"

/*
 * SHORT INSTRUCTION FOR USE:
 * ==========================
 * 1. Configure your MCU system clock
 * 2. In this file configure:
 *    - GPIO port and pin for DQ line
 *    - Select resolution (uncomment one): //DS18B20_RES_9_BIT,
 * //DS18B20_RES_10_BIT,
 *      //DS18B20_RES_11_BIT, //DS18B20_RES_12_BIT
 *    - Select sensor mode: //DS18B20_ONE_SENSOR or //DS18B20_MULT_SENSORS
 *    - Optional: //DS18B20_USE_ALARM for alarm functions
 *    - Optional: //DS18B20_USE_CRC for CRC checking
 * 3. Initialize: DS18B20_Init()
 * 4. Get temperature: int32_t temp = DS18B20_GetTemperature()
 *    Temperature is in 1/10000 degrees Celsius (for integer arithmetic without
 * float) Example: temp = 160000 means 16.0000°C, temp = -10000 means -1.0000°C
 *    Or use direct 1/16 format: int16_t temp = DS18B20_GetTemperatureRaw()
 *
 * EXAMPLE:
 * ========
 * #include "ds18b20.h"
 *
 * int main(void)
 * {
 *     // System init...
 *     DS18B20_Init();
 *
 *     while(1)
 *     {
 *         int32_t temp = DS18B20_GetTemperature();
 *         // Temperature in 1/10000 °C
 *         int32_t whole = temp / 10000;
 *         int32_t frac = temp % 10000;
 *         printf("Temperature: %d.%04d °C\r\n", whole, frac);
 *
 *         DS18B20_US_DELAY(1000000);
 *     }
 * }
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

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

// Quantity of sensors on the bus
#define DS18B20_ONE_SENSOR
// #define DS18B20_MULT_SENSORS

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

/*==================== TypeDef/ Enum / Variables ====================*/
typedef enum {
    DS18B20_OK = 0,
    DS18B20_ERR = 1,
} ds18b20_status_var;

typedef struct {
    unsigned reset_failed : 1;
    unsigned reserved : 7;
} ds18b20_err_flags;

static ds18b20_err_flags err_fl = {0};

/*==================== FUNCTION PROTOTYPES ====================*/

/* Static functions
__STATIC_INLINE void DS18B20_DelayMicro(__IO uint32_t micros);
__STATIC_INLINE void DS18B20_WriteBit(uint8_t bit);
__STATIC_INLINE uint8_t DS18B20_ReadBit(void);
static void DS18B20_WriteByte(uint8_t data);
static uint8_t DS18B20_ReadByte(void);
*/
ds18b20_status_var DS18B20_ResetAndCheck(void);
void DS18B20_Init(void);
void DS18B20_TempRequest(void);
void DS18B20_ReadScratchpad(uint8_t *data_arr);
uint8_t DS18B20_ReadError(void);
int8_t DS18B20_ReadTemp(void);

#ifdef __cplusplus
}
#endif

#endif // DS18B20_H
