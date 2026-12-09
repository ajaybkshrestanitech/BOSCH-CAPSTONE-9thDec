/* Host unit tests (gcc on the build agent). Output: JUnit XML for PublishTestResults. */
#include <stdio.h>
#include <string.h>
#include "wheel_speed.h"
#include "abs_logic.h"

static int fails, total; static char xml[8192]; static size_t pos;
#define CHECK(name, cond) do { total++; int ok_ = (cond); if (!ok_) fails++; \
    printf("%s %s\n", ok_ ? "PASS" : "FAIL", name); \
    pos += (size_t)snprintf(xml + pos, sizeof xml - pos, "<testcase classname=\"wheelguard\" name=\"%s\">%s</testcase>", \
        name, ok_ ? "" : "<failure message=\"assert\"/>"); } while (0)

int main(void)
{
    /* 48 pulses = 1 rev = 1.95 m in 100 ms -> 19.5 m/s = 70.2 km/h */
    CHECK("REQ_WG_01_speed_one_rev_100ms", ws_speed_dkmh(48, 100) == 702);
    CHECK("REQ_WG_01_zero_window_is_safe", ws_speed_dkmh(10, 0) == 0);
    CHECK("REQ_WG_01_saturates", ws_speed_dkmh(0xFFFFFFFFu, 1) == 0xFFFF);
    CHECK("REQ_WG_03_slip_25pct", abs_slip_pct(800, 600) == 25);
    CHECK("REQ_WG_03_no_slip_when_faster", abs_slip_pct(500, 600) == 0);
    abs_state_t s = { false };
    CHECK("REQ_WG_03_activates_above_20pct", abs_update(&s, 800, 600, true) == true);
    CHECK("REQ_WG_04_hysteresis_holds_at_15pct", abs_update(&s, 800, 680, true) == true);
    CHECK("REQ_WG_04_releases_below_10pct", abs_update(&s, 800, 760, true) == false);
    CHECK("REQ_WG_05_inactive_below_5kmh", abs_update(&s, 40, 10, true) == false);
    CHECK("REQ_WG_06_inactive_without_brake", abs_update(&s, 800, 400, false) == false);

    FILE *f = fopen("test-results.xml", "w");
    if (f) { fprintf(f, "<testsuite name=\"wheelguard\" tests=\"%d\" failures=\"%d\">%s</testsuite>\n", total, fails, xml); fclose(f); }
    printf("%d tests, %d failures\n", total, fails);
    return fails ? 1 : 0;
}
