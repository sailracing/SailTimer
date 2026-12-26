#include <led-matrix-c.h>

int init_display(struct RGBLedMatrix *matrix);

int init_fonts(struct LedFont **text_font, struct LedFont **clock_font);

int clear_display(struct LedCanvas *canvas);

int close_fonts(struct LedFont *text_font, struct LedFont *clock_font);