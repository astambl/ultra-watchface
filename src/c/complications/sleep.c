#include "complications.h"

// Slept last night, "7h32"; "--" with none recorded.
static void sleep_text(char *buf, size_t n) {
  int min = 0;
#if defined(PBL_HEALTH)
  min = health_service_sum_today(HealthMetricSleepSeconds) / 60;
#endif
  if (min > 0) {
    snprintf(buf, n, "%dh%02d", min / 60, min % 60);
  } else {
    snprintf(buf, n, "--");
  }
}

// No bar: "ZZ" for an icon and the time slept.
void comp_sleep_draw(GContext *ctx, const Slot *s) {
  char buf[12];
  sleep_text(buf, sizeof(buf));
  comp_icon_text(ctx, s, "ZZ", GColorLavenderIndigo, buf);
}

// The time slept alone, no ring or caption.
void center_sleep_draw(GContext *ctx, GPoint c) {
  char buf[12];
  sleep_text(buf, sizeof(buf));
  center_text(ctx, buf, c, GColorWhite);
}
