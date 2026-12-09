#include "accel.h"

/* REQ-TS-01: sensor presence check at start-up (WHO_AM_I = 0x1A). */
bool accel_self_test(const i2c_hal_t *hal)
{
    uint8_t id = 0u;
    return hal->read(MMA8451_ADDR, MMA8451_WHO_AM_I, &id, 1u) && (id == MMA8451_ID);
}

/* 14-bit two's complement, left-aligned in MSB:LSB. */
int16_t accel_raw_to_mg(uint8_t msb, uint8_t lsb)
{
    int16_t raw = (int16_t)(((uint16_t)msb << 8) | lsb);
    raw = (int16_t)(raw / 4);                                   /* arithmetic shift >> 2 */
    return (int16_t)(((int32_t)raw * 1000) / ACCEL_COUNTS_PER_G);
}

bool accel_read_mg(const i2c_hal_t *hal, accel_mg_t *out)
{
    uint8_t b[6];
    if (!hal->read(MMA8451_ADDR, MMA8451_OUT_X_MSB, b, 6u)) {
        return false;                                           /* REQ-TS-07: report I2C failure */
    }
    out->x_mg = accel_raw_to_mg(b[0], b[1]);
    out->y_mg = accel_raw_to_mg(b[2], b[3]);
    out->z_mg = accel_raw_to_mg(b[4], b[5]);
    return true;
}
