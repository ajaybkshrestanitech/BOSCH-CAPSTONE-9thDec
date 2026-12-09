#ifndef ABS_LOGIC_H
#define ABS_LOGIC_H
#include <stdbool.h>
#include <stdint.h>

#define ABS_SLIP_ON_PCT     20u   /* REQ-WG-03: activate above 20 % slip */
#define ABS_SLIP_OFF_PCT    10u   /* REQ-WG-04: hysteresis, release below 10 % */
#define ABS_MIN_SPEED_DKMH  50u   /* REQ-WG-05: inactive below 5 km/h */

typedef struct { bool active; } abs_state_t;

uint8_t abs_slip_pct(uint16_t v_ref, uint16_t v_wheel);
bool abs_update(abs_state_t *s, uint16_t v_ref, uint16_t v_wheel, bool braking);

#endif
