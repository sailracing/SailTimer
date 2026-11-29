#include <stdint.h>
#include <stdbool.h>

#define NUM_SWITCHES        3
#define DEBOUNCE_MS         25

#define MODE_SWITCH_MASK        1
#define HORN_SWITCH_MASK        2
#define BUZZER_SWITCH_MASK      4

#define MODE_SWITCH     0
#define HORN_SWITCH     1
#define BUZZER_SWITCH   2

typedef struct
{
    bool stableState;       // Current debounced state
    bool lastSample;        // Most recent raw sample
    uint32_t changeTime;    // Time raw input last changed
    bool pressedEvent;      // One-shot press event
    bool releasedEvent;     // One-shot release event

} Debounce_t;

void Debounce_Init(uint32_t now);
void Debounce_Update(int i2c_file, uint32_t nowMs);
bool SwitchIsPressed(uint8_t sw);
bool SwitchPressed(uint8_t sw);
bool SwitchReleased(uint8_t sw);
uint64_t GetMilliseconds(void);