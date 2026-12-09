#ifndef WHEEL_SPEED_H
#define WHEEL_SPEED_H
#include <stdint.h>

#define WS_PULSES_PER_REV   48u      /* tone-ring teeth */
#define WS_WHEEL_CIRC_MM    1950u    /* tyre circumference */

/* Speed in 0.1 km/h from pulses counted in a window of window_ms milliseconds. */
uint16_t ws_speed_dkmh(uint32_t pulses, uint32_t window_ms);

#endif
