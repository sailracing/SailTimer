#include "display-utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {

    struct LedCanvas *matrix;
    if (init_display(&matrix) != 0) {
        fprintf(stderr, "Failed to initialize display\n");
        return 1;
    }
    
    struct LedFont *text_font;
    struct LedFont *clock_font;
    if (init_fonts(&text_font, &clock_font) != 0) {
        fprintf(stderr, "Failed to initialize fonts\n");
        return 1;
    }

    int x = 0;
    int y = 0;

    draw_text(matrix, text_font, x, y + baseline_font(text_font), 255, 255, 0, "Hello", 0);
    y += height_font(text_font);

    draw_text(matrix, text_font, x, y + baseline_font(text_font), 255, 255, 0, "World", 0);
    y += height_font(text_font);

    draw_text(matrix, clock_font, x, y + baseline_font(clock_font), 255, 0, 0, "12:34", 0);

    sleep(10);

    led_canvas_clear(matrix);

    if(close_fonts(text_font, clock_font) != 0) {
        fprintf(stderr, "Failed to close fonts\n");
        return 1;
    }

    return 0;
}