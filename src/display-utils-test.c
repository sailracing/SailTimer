#include <led-matrix-c.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

void formatTime(unsigned int seconds, char *buffer, size_t bufferSize)
{
    unsigned int minutes = seconds / 60;
    unsigned int remainingSeconds = seconds % 60;

    snprintf(buffer, bufferSize, "%u:%02u", minutes, remainingSeconds);
}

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
      led_matrix_delete(matrix);
      return 1;
    }

    struct LedFont *text_font;
    text_font = NULL;
    text_font = load_font("../fonts/5x7.bdf");
    if (text_font == NULL){ 
        fprintf(stderr, "Failed to load font from %s\n", "../font/5x7.bdf");
        led_matrix_delete(matrix);
        return 1;
    }

    struct LedFont *clock_font;
    clock_font = NULL;
    clock_font = load_font("../fonts/10x20.bdf");
    if (clock_font == NULL){ 
        fprintf(stderr, "Failed to load font from %s\n", "../font/spleen-12x24.bdf");
        led_matrix_delete(matrix);
        return 1;
    }

    uint32_t c = 'X';
    int w = character_width_font(clock_font, c) * 4;
    int dw, dh;
    led_canvas_get_size(canvas, &dw, &dh);
    w = (dw - w) / 2;

    int x = 0;
    int y = 0;

    led_canvas_fill(canvas, 0, 0, 0);

    draw_text(canvas, text_font, x, y + baseline_font(text_font), 255, 255, 0, "XXXXXXXXXXXXX", 0);
    y += height_font(text_font);

    draw_text(canvas, text_font, x, y + baseline_font(text_font), 255, 255, 0, "XXXXXXXXXXXXX", 0);
    y += height_font(text_font);

    x = w;
    
    int cd = 360;
    char buf[10];

    while(cd > 0) {
     
        formatTime(cd, buf, sizeof(buf));
     
        led_canvas_subfill(canvas, 0, y, dw, dh - y, 0, 0, 0);

        draw_text(canvas, clock_font, x, y + baseline_font(clock_font), 255, 0, 0, buf, 0);

        sleep(1);

        cd--;
    
    }

    led_canvas_clear(canvas);

    delete_font(text_font);
    delete_font(clock_font);

    led_matrix_delete(matrix);

}