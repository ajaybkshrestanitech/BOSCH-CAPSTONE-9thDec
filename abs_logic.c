#include "abs_logic.h"

uint8_t abs_slip_pct(uint16_t v_ref, uint16_t v_wheel)
{
    if (v_ref == 0u || v_wheel >= v_ref) {
        return 0u;
    }
    return (uint8_t)(((uint32_t)(v_ref - v_wheel) * 100u) / v_ref);
}

/* Returns true while ABS pressure release is requested. */
bool abs_update(abs_state_t *s, uint16_t v_ref, uint16_t v_wheel, bool braking)
{
    uint8_t slip = abs_slip_pct(v_ref, v_wheel);
    if (!braking || v_ref < ABS_MIN_SPEED_DKMH) {
        s->active = false;
    } else if (!s->active && slip > ABS_SLIP_ON_PCT) {
        s->active = true;
    } else if (s->active && slip < ABS_SLIP_OFF_PCT) {
        s->active = false;
    }
    return s->active;
}
