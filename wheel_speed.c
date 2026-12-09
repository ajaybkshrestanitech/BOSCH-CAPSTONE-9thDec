#include "wheel_speed.h"

/* REQ-WG-01: speed = pulses / teeth * circumference / time.
 * Integer maths only (Cortex-M0+ has no FPU); result saturates at 0xFFFF. */
uint16_t ws_speed_dkmh(uint32_t pulses, uint32_t window_ms)
{
    if (window_ms == 0u) {
        return 0u;
    }
    /* mm per window -> 0.1 km/h :  mm/ms * 36 = 0.1 km/h */
    uint64_t mm = ((uint64_t)pulses * WS_WHEEL_CIRC_MM) / WS_PULSES_PER_REV;
    uint64_t dkmh = (mm * 36u) / window_ms;
    return (dkmh > 0xFFFFu) ? 0xFFFFu : (uint16_t)dkmh;
}
