/* Host unit tests with a mocked I2C HAL - no board needed. */
#include <stdio.h>
#include <string.h>
#include "accel.h"
#include "tilt_detector.h"

static int fails, total; static char xml[8192]; static size_t pos;
#define CHECK(name, cond) do { total++; int ok_ = (cond); if (!ok_) fails++; \
    printf("%s %s\n", ok_ ? "PASS" : "FAIL", name); \
    pos += (size_t)snprintf(xml + pos, sizeof xml - pos, "<testcase classname=\"tiltsafe\" name=\"%s\">%s</testcase>", \
        name, ok_ ? "" : "<failure message=\"assert\"/>"); } while (0)

/* ---- I2C mock */
static uint8_t mock_regs[0x40]; static int mock_fail;
static bool mock_read(uint8_t dev, uint8_t reg, uint8_t *buf, uint8_t len)
{
    if (mock_fail || dev != MMA8451_ADDR) return false;
    memcpy(buf, &mock_regs[reg], len); return true;
}
static const i2c_hal_t HAL = { mock_read };
static void set_mg(int x, int y, int z)
{
    int v[3] = { x, y, z };
    for (int i = 0; i < 3; i++) {
        int16_t raw = (int16_t)((v[i] * ACCEL_COUNTS_PER_G / 1000) * 4);
        mock_regs[1 + 2 * i] = (uint8_t)((uint16_t)raw >> 8); mock_regs[2 + 2 * i] = (uint8_t)raw;
    }
}

int main(void)
{
    accel_mg_t a; tilt_ctx_t c;
    mock_regs[MMA8451_WHO_AM_I] = MMA8451_ID;
    CHECK("REQ_TS_01_self_test_passes", accel_self_test(&HAL));
    mock_regs[MMA8451_WHO_AM_I] = 0x00;
    CHECK("REQ_TS_01_self_test_detects_wrong_id", !accel_self_test(&HAL));

    set_mg(0, 0, 1000); accel_read_mg(&HAL, &a);
    CHECK("REQ_TS_01_flat_reads_1g_on_z", a.z_mg > 990 && a.z_mg <= 1000 && a.x_mg == 0);
    set_mg(-500, 0, 866); accel_read_mg(&HAL, &a);
    CHECK("REQ_TS_01_negative_values", a.x_mg < -490 && a.x_mg > -510);

    ts_init(&c); set_mg(0, 0, 1000); accel_read_mg(&HAL, &a);
    CHECK("REQ_TS_02_flat_is_normal", ts_update(&c, &a, 1) == TS_NORMAL);
    set_mg(0, 600, 800); accel_read_mg(&HAL, &a);
    ts_update(&c, &a, 1); ts_update(&c, &a, 1);
    CHECK("REQ_TS_02_debounce_two_samples_still_normal", c.state == TS_NORMAL);
    CHECK("REQ_TS_02_warning_after_three_samples", ts_update(&c, &a, 1) == TS_WARNING);

    ts_init(&c); set_mg(0, 950, 300); accel_read_mg(&HAL, &a);
    for (int i = 0; i < 3; i++) ts_update(&c, &a, 1);
    CHECK("REQ_TS_03_rollover_above_60deg", c.state == TS_ROLLOVER);
    set_mg(0, 0, 1000); accel_read_mg(&HAL, &a);
    CHECK("REQ_TS_05_rollover_latches", ts_update(&c, &a, 1) == TS_ROLLOVER);

    ts_init(&c); set_mg(3500, 0, 1000); accel_read_mg(&HAL, &a);
    CHECK("REQ_TS_04_crash_on_single_3g_sample", ts_update(&c, &a, 1) == TS_CRASH);

    ts_init(&c); mock_fail = 1;
    CHECK("REQ_TS_07_i2c_failure_is_sensor_fault", ts_update(&c, &a, accel_read_mg(&HAL, &a)) == TS_SENSOR_FAULT);
    mock_fail = 0;

    FILE *f = fopen("test-results.xml", "w");
    if (f) { fprintf(f, "<testsuite name=\"tiltsafe\" tests=\"%d\" failures=\"%d\">%s</testsuite>\n", total, fails, xml); fclose(f); }
    printf("%d tests, %d failures\n", total, fails);
    return fails ? 1 : 0;
}
