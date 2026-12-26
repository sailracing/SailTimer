#include "display-utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {

    struct LedCanvas matrix;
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

    draw_text(&matrix, text_font, "Hello", x, y);
    y += test_font_height(text_font);
    draw_text(&matrix, text_font, "World", x, y);
    y += test_font_height(text_font);

    draw_text(&matrix, clock_font, "12:34", x, y);

    sleep(10);

    if(close_fonts(text_font, clock_font)) != 0) {
        fprintf(stderr, "Failed to close fonts\n");
        return 1;
    }

    return 0;
}