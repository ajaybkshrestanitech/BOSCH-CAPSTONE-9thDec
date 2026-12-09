#ifndef TILT_DETECTOR_H
#define TILT_DETECTOR_H
#include <stdint.h>
#include "accel.h"

typedef enum { TS_NORMAL = 0, TS_WARNING, TS_ROLLOVER, TS_CRASH, TS_SENSOR_FAULT } ts_state_t;

#define TS_WARN_MG        500    /* ~30 deg lateral tilt (sin 30 = 0.5 g) */
#define TS_ROLL_MG        866    /* ~60 deg */
#define TS_CRASH_MG      3000    /* 3 g shock on any axis */
#define TS_DEBOUNCE         3    /* consecutive samples before WARNING/ROLLOVER */

typedef struct { ts_state_t state; uint8_t warn_cnt, roll_cnt; } tilt_ctx_t;

void ts_init(tilt_ctx_t *c);
ts_state_t ts_update(tilt_ctx_t *c, const accel_mg_t *a, int ok);
const char *ts_name(ts_state_t s);

#endif
