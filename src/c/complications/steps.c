#include "complications.h"
#include "../settings.h"

static int32_t steps_today(void) {
#if defined(PBL_HEALTH)
  return health_service_sum_today(HealthMetricStepCount);
#else
  return 0;
#endif
}

int step_pct(void) {
  int goal = g_settings.step_goal > 0 ? g_settings.step_goal : 10000;
  return steps_today() * 100 / goal;
}

// "6,240".
static void steps_text(char *buf, size_t n) {
  int32_t steps = steps_today();
  if (steps >= 1000) {
    snprintf(buf, n, "%d,%03d", (int)(steps / 1000), (int)(steps % 1000));
  } else {
    snprintf(buf, n, "%d", (int)steps);
  }
}

// The count alone, like the Text complication.
void comp_steps_text_draw(GContext *ctx, const Slot *s) {
  char buf[12];
  steps_text(buf, sizeof(buf));
  comp_custom_draw(ctx, s, buf);
}

void center_steps_text_draw(GContext *ctx, GPoint c) {
  char buf[12];
  steps_text(buf, sizeof(buf));
  center_text(ctx, buf, c, GColorWhite);
}

void comp_steps_draw(GContext *ctx, const Slot *s) {
  char buf[12];
  steps_text(buf, sizeof(buf));
  comp_fill_gauge(ctx, s, step_pct(), GColorGreen, COMP_TRACK, buf, ICON_RUNNER);
}

// Step goal around the ring, the count in the middle, a runner in the gap. No
// thousands comma as in a corner: the digits stay larger.
void center_steps_draw(GContext *ctx, GPoint c) {
  char buf[12];
  snprintf(buf, sizeof(buf), "%d", (int)steps_today());
  center_gauge(ctx, c, step_pct(), GColorGreen);
  center_fit_text(ctx, buf, GPoint(c.x, c.y - 1), SUB_TEXT + 1, 2 * SUB_R - SUB_T - 4, GColorWhite);
  text_draw(ctx, ICON_RUNNER, GPoint(c.x, c.y + SUB_LOW + 2), 10, GColorGreen);
}
