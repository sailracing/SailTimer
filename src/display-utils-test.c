#include <display-utils.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {

    struct RGBLedMatrixOptions options;   
    memset(&options, 0, sizeof(options));
    options.rows = 32;
    options.cols = 64;
    options.chain_length = 1;
    options.pwm_bits = 1;

    struct RGBLedMatrix *matrix;
    matrix = led_matrix_create_from_options(&options, NULL, NULL);
    if (matrix == NULL) {
        fprintf(stderr, "Failed to create LED matrix\n");
        return 1;
    }
     
    struct LedCanvas *canvas;
    canvas = led_matrix_get_canvas(matrix);
    if (canvas == NULL){
      fprintf(stderr, "Failed to get canvas\n");
      return 1;
    }

    led_canvas_fill(canvas, 255, 0, 0);

    sleep(1);

    struct LedFont *text_font;
    text_font = NULL;
    text_font = load_font("../fonts/5x7.bdf");
    if (text_font == NULL){ 
        fprintf(stderr, "Failed to load font from %s\n", "../font/5x7.bdf");
        led_matrix_delete(matrix);
        return 1;
    }

    led_canvas_fill(canvas, 0, 255, 0);

    sleep(1);
    
    struct LedFont *clock_font;
    clock_font = NULL;
    clock_font = load_font("../fonts/spleen-12x24.bdf");
    if (clock_font == NULL){ 
        fprintf(stderr, "Failed to load font from %s\n", "../font/spleen-12x24.bdf");
        led_matrix_delete(matrix);
        return 1;
    }

    led_canvas_fill(canvas, 0, 0, 255);

    sleep(1);

    int x = 0;
    int y = 0;

    led_canvas_fill(canvas, 0, 0, 0);

    fprintf(stderr, "baseline %d\n", baseline_font(text_font));
    fprintf(stderr, "height %d\n", height_font(text_font));
    
    fprintf(stderr, "baseline %d\n", baseline_font(clock_font));
    fprintf(stderr, "height %d\n", height_font(clock_font));
    
    draw_text(canvas, text_font, x, y + baseline_font(text_font), 255, 255, 0, "Hello", 0);
//    y += height_font(text_font);

    draw_text(canvas, text_font, x, y + baseline_font(text_font), 255, 255, 0, "World", 0);
//    y += height_font(text_font);

    draw_text(canvas, clock_font, x, y + baseline_font(clock_font), 255, 0, 0, "12:34", 0);

    sleep(10);

    led_canvas_fill(canvas, 0, 255, 255);

    sleep(1);

    led_canvas_clear(canvas);

    delete_font(text_font);
    delete_font(clock_font);

    led_matrix_delete(matrix);

}