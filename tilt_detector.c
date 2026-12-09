#include "tilt_detector.h"

static int16_t abs16(int16_t v) { return (int16_t)((v < 0) ? -v : v); }

void ts_init(tilt_ctx_t *c) { c->state = TS_NORMAL; c->warn_cnt = 0u; c->roll_cnt = 0u; }

const char *ts_name(ts_state_t s)
{
    static const char *const n[] = { "NORMAL", "WARNING", "ROLLOVER", "CRASH", "SENSOR_FAULT" };
    return n[s];
}

/* REQ-TS-02..06. CRASH and ROLLOVER latch until power cycle / service reset. */
ts_state_t ts_update(tilt_ctx_t *c, const accel_mg_t *a, int ok)
{
    if (c->state == TS_CRASH || c->state == TS_ROLLOVER) {
        return c->state;                                            /* REQ-TS-05 latch */
    }
    if (!ok) {
        c->state = TS_SENSOR_FAULT;                                 /* REQ-TS-07 */
        return c->state;
    }
    if (abs16(a->x_mg) > TS_CRASH_MG || abs16(a->y_mg) > TS_CRASH_MG || abs16(a->z_mg) > TS_CRASH_MG) {
        c->state = TS_CRASH;                                        /* REQ-TS-04 single sample */
        return c->state;
    }
    int16_t lat = (abs16(a->x_mg) > abs16(a->y_mg)) ? abs16(a->x_mg) : abs16(a->y_mg);
    c->roll_cnt = (uint8_t)(((lat > TS_ROLL_MG) || (a->z_mg < -300)) ? c->roll_cnt + 1u : 0u);
    c->warn_cnt = (uint8_t)((lat > TS_WARN_MG) ? c->warn_cnt + 1u : 0u);
    if (c->roll_cnt >= TS_DEBOUNCE) {
        c->state = TS_ROLLOVER;                                     /* REQ-TS-03 */
    } else if (c->warn_cnt >= TS_DEBOUNCE) {
        c->state = TS_WARNING;                                      /* REQ-TS-02 */
    } else {
        c->state = TS_NORMAL;
    }
    return c->state;
}
