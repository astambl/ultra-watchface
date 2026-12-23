#include "complications.h"

// The user's text curved along the arc's middle, shrunk to fit it (on the ring, cut short).
void comp_custom_draw(GContext *ctx, const Slot *s, const char *txt) {
  char buf[48];
  int size = comp_fit_text(s, buf, sizeof(buf), txt, comp_text_cap(s, COMP_TEXT + 2), comp_text_room(s));
  text_draw_along(ctx, buf, slot_mid(s, 0), s->center, size, GColorWhite);
}

void center_fit_text(GContext *ctx, const char *txt, GPoint c, int size, int width, GColor color) {
  text_draw(ctx, txt, c, comp_fit(txt, size, width), color);
}

// Monogram (4 characters at most, see Settings).
void center_custom_draw(GContext *ctx, GPoint c, const char *txt) {
  center_text(ctx, txt, c, GColorWhite);
}
