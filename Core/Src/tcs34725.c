#include "tcs34725.h"

static I2C_HandleTypeDef *_tcs_i2c = NULL;
static uint8_t _tcs34725Initialised = 0;

static void write8(uint8_t reg, uint8_t value) {
    uint8_t data[2] = {TCS34725_COMMAND_BIT | reg, value};
    HAL_I2C_Master_Transmit(_tcs_i2c, TCS34725_ADDRESS, data, 2, HAL_MAX_DELAY);
}

static uint8_t read8(uint8_t reg) {
    uint8_t val;
    uint8_t cmd = TCS34725_COMMAND_BIT | reg;
    HAL_I2C_Master_Transmit(_tcs_i2c, TCS34725_ADDRESS, &cmd, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(_tcs_i2c, TCS34725_ADDRESS, &val, 1, HAL_MAX_DELAY);
    return val;
}

static uint16_t read16(uint8_t reg) {
    uint8_t cmd = TCS34725_COMMAND_BIT | reg;
    uint8_t rx[2];
    HAL_I2C_Master_Transmit(_tcs_i2c, TCS34725_ADDRESS, &cmd, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(_tcs_i2c, TCS34725_ADDRESS, rx, 2, HAL_MAX_DELAY);
    return (rx[1] << 8) | rx[0];
}

static void enable(void) {
    write8(TCS34725_ENABLE, TCS34725_ENABLE_PON);
    HAL_Delay(3);
    write8(TCS34725_ENABLE, TCS34725_ENABLE_PON | TCS34725_ENABLE_AEN);
    HAL_Delay(50);
}

HAL_StatusTypeDef TCS34725_Init(I2C_HandleTypeDef *hi2c) {
    _tcs_i2c = hi2c;

    uint8_t id = read8(TCS34725_ID);
    if (id != 0x44 && id != 0x10) return HAL_ERROR;

    _tcs34725Initialised = 1;

    write8(TCS34725_ATIME, TCS34725_INTEGRATIONTIME_50MS);
    write8(TCS34725_CONTROL, TCS34725_GAIN_4X);
    enable();

    return HAL_OK;
}

void TCS34725_GetRawData(uint16_t *r, uint16_t *g, uint16_t *b, uint16_t *c) {
    if (!_tcs34725Initialised) return;

    *c = read16(TCS34725_CDATAL);
    *r = read16(TCS34725_RDATAL);
    *g = read16(TCS34725_GDATAL);
    *b = read16(TCS34725_BDATAL);
    HAL_Delay(50);
}

void TCS34725_GetRGB(int *R, int *G, int *B) {
    uint16_t cr, cg, cb, cc;
    TCS34725_GetRawData(&cr, &cg, &cb, &cc);

    if (cc == 0) {
        *R = *G = *B = 0;
        return;
    }

    *R = (int)(cr * 255 / cc);
    *G = (int)(cg * 255 / cc);
    *B = (int)(cb * 255 / cc);
}
