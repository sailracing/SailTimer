#include <led-matrix-c.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int init_display(struct LedCanvas **canvas)
{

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
        
    *canvas = led_matrix_get_canvas(matrix);
    if (*canvas == NULL){
      fprintf(stderr, "Failed to get canvas\n");
      return 1;
    }

    return 0;
}

int init_fonts(struct LedFont **text_font, struct LedFont **clock_font) {
  *text_font = load_font("../font/5x7.bdf");
  if (*text_font == NULL){ 
    fprintf(stderr, "Failed to load font from %s\n", "../font/5x7.bdf");
    return 1;
  }

  *clock_font = load_font("../font/spleen-12x24.bdf");
  if (*clock_font == NULL){ 
    fprintf(stderr, "Failed to load font from %s\n", "../font/spleen-12x24.bdf");
    return 1;
  }

  return 0;
}

int close_fonts(struct LedFont *text_font, struct LedFont *clock_font) {
  if (text_font) {
    delete_font(text_font);
  }
  if (clock_font) {
    delete_font(clock_font);
  }
  return 0;
}

int clear_display(struct LedCanvas *canvas) {
  led_matrix_clear_canvas(canvas);
  return 0;
}