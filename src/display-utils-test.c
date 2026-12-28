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

/*
    if(minutes == 0)
    {
        snprintf(buffer, bufferSize, "%02u", remainingSeconds);
    }
    else
    {
        snprintf(buffer, bufferSize, "%u:%02u", minutes, remainingSeconds);
    }
 */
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

    uint32_t widest_char = 'X';
    int char_width, text_width;
    int canvas_width, canvas_height;
    int x = 0;
    int y = 0;

    led_canvas_get_size(canvas, &canvas_width, &canvas_height);
    led_canvas_fill(canvas, 0, 0, 0);
    char_width = character_width_font(clock_font, widest_char);

    draw_text(canvas, text_font, x, y + baseline_font(text_font), 255, 255, 0, "CLASS FLAG UP", 0);
    y += height_font(text_font);

    draw_text(canvas, text_font, x, y + baseline_font(text_font), 255, 255, 0, "AT 5:00", 0);
    y += height_font(text_font);

    int current_time = 90;
    char buf[10];

    while(current_time >= 0) {
     
        formatTime(current_time, buf, sizeof(buf));
     
        text_width = char_width * strlen(buf);
        x = (canvas_width - text_width) / 2;

        led_canvas_subfill(canvas, 0, y, canvas_width, canvas_height - y, 0, 0, 0);

        draw_text(canvas, clock_font, x, y + baseline_font(clock_font), 255, 0, 0, buf, 0);

        sleep(1);

        current_time--;
    
    }

    led_canvas_clear(canvas);

    delete_font(text_font);
    delete_font(clock_font);

    led_matrix_delete(matrix);

}