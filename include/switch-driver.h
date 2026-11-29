#include <stdint.h>
#include <stdbool.h>

#define NUM_SWITCHES        3
#define DEBOUNCE_MS         25

#define MODE_SWITCH        0
#define HORN_SWITCH        1
#define BUZZER_SWITCH      2

typedef struct
{
    bool stableState;       // Current debounced state
    bool lastSample;        // Most recent raw sample
    uint32_t changeTime;    // Time raw input last changed
    bool pressedEvent;      // One-shot press event
    bool releasedEvent;     // One-shot release event

} Debounce_t;

