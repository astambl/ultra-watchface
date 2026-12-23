#include "complications.h"
#include "../settings.h"
#include "../weather.h"

Slot center_ring(GPoint c) {
  return (Slot){ .center = c, .radius = SUB_R, .thickness = SUB_T,
                 .a0 = DEG_TO_TRIGANGLE(-120), .a1 = DEG_TO_TRIGANGLE(120),
                 .c0 = DEG_TO_TRIGANGLE(-120), .c1 = DEG_TO_TRIGANGLE(120) };
}

void center_gauge(GContext *ctx, GPoint c, int pct, GColor fill) {
  Slot s = center_ring(c);
  slot_arc(ctx, &s, 0, 100, COMP_TRACK);
  if (pct > 0) {
    slot_arc(ctx, &s, 0, clamp_i32(pct, 0, 100), fill);
  }
}

typedef void (*Subdial)(GContext *ctx, GPoint c);

static const Subdial SUBDIAL[COMP_COUNT] = {
  [COMP_STEPS] = center_steps_draw, [COMP_STEPS_TEXT] = center_steps_text_draw,
  [COMP_TEMP] = center_temp_draw, [COMP_TEMP_NOW] = center_temp_now_draw, [COMP_FEELS] = center_feels_draw,
  [COMP_RAIN] = center_rain_draw, [COMP_AQI] = center_aqi_draw,
  [COMP_BATTERY] = center_battery_draw, [COMP_HEART] = center_heart_draw,
  [COMP_DISTANCE] = center_distance_draw, [COMP_ELEVATION] = center_elevation_draw, [COMP_UV] = center_uv_draw,
  [COMP_WEATHER] = center_weather_draw, [COMP_WEATHER_TEMP] = center_weather_temp_draw,
  [COMP_HUMIDITY] = center_humidity_draw,
  [COMP_SUN] = center_sun_draw, [COMP_BEAT] = center_beat_draw,
  [COMP_WIND] = center_wind_draw,
  [COMP_AQI_GAUGE] = center_aqi_gauge_draw, [COMP_UV_GAUGE] = center_uv_gauge_draw,
  [COMP_CALORIES] = center_calories_draw, [COMP_CALORIES_ACTIVE] = center_calories_active_draw,
  [COMP_TIME_SMALL] = center_time_draw, [COMP_TIME_LARGE] = center_time_draw, [COMP_TIME_XL] = center_time_draw,
  [COMP_TIME] = center_time_draw, [COMP_SLEEP] = center_sleep_draw,
  [COMP_ACTIVE] = center_active_draw, [COMP_MOON] = center_moon_draw,
  [COMP_LOCATION] = center_location_draw,
  [COMP_WEEK] = center_week_draw, [COMP_YEAR] = center_year_draw,
  [COMP_MONTH] = center_month_draw, [COMP_DAY] = center_day_draw,
  [COMP_WEEK_PROGRESS] = center_week_progress_draw,
  [COMP_PRESSURE] = center_pressure_draw,
  [COMP_RAIN_HOURLY] = center_rain_hourly_draw,
  [COMP_HOURS] = center_hours_draw, [COMP_HOURS_PLAIN] = center_hours_plain_draw,
  [COMP_MINUTES] = center_minutes_draw, [COMP_MINUTES_PLAIN] = center_minutes_plain_draw,
  [COMP_AMPM] = center_ampm_draw,
  [COMP_ALARM] = center_alarm_draw,
  [COMP_BLUETOOTH] = center_bluetooth_draw, [COMP_QUIET] = center_quiet_draw,
};

static TextSize s_size;  // the subdial being drawn's

// CenterPos `i`'s text size.
static void pick_size(int i) {
  uint8_t id = g_settings.center[i];
  // The sides have no room for it: the hands' pin is in the way.
  if (id == COMP_TIME && (i == CENTER_POS_T || i == CENTER_POS_B) && g_settings.center_huge >> i & 1) {
    s_size = TEXT_HUGE;
    return;
  }
  s_size = id >= COMP_TIME_SMALL && id <= COMP_TIME_XL ? TEXT_SMALL + (id - COMP_TIME_SMALL) : g_settings.center_size >> (2 * i) & 3;
}

static int size_cap(TextSize size) {
  Slot s = { .size = size };
  return comp_text_cap(&s, COMP_TEXT + 2);
}

void center_text(GContext *ctx, const char *txt, GPoint c, GColor color) {
  // At 3 radii wide a side one still clears the hands' pin and, but for a px, the ring.
  int room = 3 * SUB_R * draw_zoom_pct() / 100;
  int xl = size_cap(TEXT_XL), fits = comp_fit("00:00", xl, room);
  int cap = size_cap(s_size) * fits / xl;
  if (s_size == TEXT_HUGE) {
    room = room * 3 / 2;  // above or below the pin: the chord of the center there
  }
  // Cut short below 3/4 of its size, but never one that is whole at the normal size.
  int min = cap * 3 / 4, normal = size_cap(TEXT_NORMAL) * fits / xl * 3 / 4;
  char buf[48];
  snprintf(buf, sizeof(buf), "%s", txt);
  if (min > normal && comp_fit(buf, cap, room) >= normal) {
    min = normal;
  }
  int size = comp_clip(buf, cap, min, room);
  text_draw_px(ctx, buf, c, size, color);
}

// The subdial at CenterPos `i`.
static GPoint subdial_at(GPoint c, int i) {
  const GPoint at[CENTER_POS_COUNT] = {
    GPoint(c.x, c.y - SUB_D), GPoint(c.x - SUB_D, c.y), GPoint(c.x + SUB_D, c.y), GPoint(c.x, c.y + SUB_D),
  };
  return at[i];
}

bool center_has_seconds(void) {
  for (int i = 0; i < CENTER_POS_COUNT; i++) {
    if (g_settings.center[i] == COMP_SECONDS || g_settings.center[i] == COMP_SECONDS_PLAIN) {
      return true;
    }
  }
  return false;
}

void center_seconds_draw(GContext *ctx, GPoint c, int sec, bool running, GColor color) {
  for (int i = 0; i < CENTER_POS_COUNT; i++) {
    uint8_t id = g_settings.center[i];
    if (id == COMP_SECONDS || id == COMP_SECONDS_PLAIN) {
      char buf[4] = "--";
      if (running) {
        snprintf(buf, sizeof(buf), id == COMP_SECONDS ? "%02d" : "%d", sec);
      }
      pick_size(i);
      center_text(ctx, buf, subdial_at(c, i), color);
    }
  }
}

void center_draw(GContext *ctx, GPoint c) {
  for (int i = 0; i < CENTER_POS_COUNT; i++) {
    uint8_t id = g_settings.center[i];
    GPoint at = subdial_at(c, i);
    pick_size(i);
    if (id == COMP_CUSTOM) {
      center_custom_draw(ctx, at, g_settings.center_text[i]);
    } else if (id == COMP_ZONE) {
      center_zone_draw(ctx, at, g_settings.zone[SLOT_POS_COUNT + i], g_settings.center_text[i]);
    } else if (id == COMP_CALENDAR) {
      center_date_draw(ctx, at, g_settings.zone[SLOT_POS_COUNT + i]);
    } else if (id == COMP_COUNTDOWN) {
      center_countdown_draw(ctx, at, g_settings.zone[SLOT_POS_COUNT + i], g_settings.center_text[i]);
    } else if (id == COMP_CALENDAR_PLAIN) {
      center_date_draw(ctx, at, DATE_WEEKDAY);
    } else if (api_index(id) >= 0) {
      center_api_draw(ctx, at, api_index(id));
    } else if (id < COMP_COUNT && SUBDIAL[id]) {
      SUBDIAL[id](ctx, at);
    }
  }
}
