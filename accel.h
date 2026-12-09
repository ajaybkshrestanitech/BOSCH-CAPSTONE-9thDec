#ifndef ACCEL_H
#define ACCEL_H
#include <stdbool.h>
#include <stdint.h>

#define MMA8451_ADDR      0x1Du
#define MMA8451_WHO_AM_I  0x0Du
#define MMA8451_ID        0x1Au
#define MMA8451_OUT_X_MSB 0x01u
#define ACCEL_COUNTS_PER_G 1024   /* 14-bit data, +/-8 g range */

/* HAL interface - real I2C on the board, a mock in host unit tests */
typedef struct {
    bool (*read)(uint8_t dev, uint8_t reg, uint8_t *buf, uint8_t len);
} i2c_hal_t;

typedef struct { int16_t x_mg, y_mg, z_mg; } accel_mg_t;

bool accel_self_test(const i2c_hal_t *hal);
bool accel_read_mg(const i2c_hal_t *hal, accel_mg_t *out);
int16_t accel_raw_to_mg(uint8_t msb, uint8_t lsb);

#endif
