#include <switch-driver.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <i2c-utils.h>

Debounce_t switches[NUM_SWITCHES];

uint64_t GetMilliseconds(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ((uint64_t)ts.tv_sec * 1000ULL) +
           ((uint64_t)ts.tv_nsec / 1000000ULL);
}

void Debounce_Init(uint32_t now)
{
    for(int i = 0; i < NUM_SWITCHES; i++)
    {
        switches[i].stableState  = false;
        switches[i].lastSample   = false;
        switches[i].changeTime   = now;
        switches[i].pressedEvent = false;
        switches[i].releasedEvent = false;
    }
}

void Debounce_Update(int i2c_file, uint32_t nowMs)
{
    unsigned char switch_value;
    bool raw[NUM_SWITCHES];

    if (read_switches(i2c_file, &switch_value) < 0)
    {
        fprintf(stderr, "Failed to read switches from I2C device.\n");
        return;
    }

    fprintf(stdout, "Switch value read: 0x%02X\r", switch_value);

    raw[0] = !(switch_value & MODE_SWITCH_MASK);     // GPB0
    raw[1] = !(switch_value & HORN_SWITCH_MASK);     // GPB1
    raw[2] = !(switch_value & BUZZER_SWITCH_MASK);   // GPB2

    for(int i = 0; i < NUM_SWITCHES; i++)
    {
        if(raw[i] != switches[i].lastSample)
        {
            switches[i].lastSample = raw[i];
            switches[i].changeTime = nowMs;
        }

        if(raw[i] != switches[i].stableState)
        {
            if((nowMs - switches[i].changeTime) >= DEBOUNCE_MS)
            {
                switches[i].stableState = raw[i];

                if(raw[i])
                    switches[i].pressedEvent = true;
                else
                    switches[i].releasedEvent = true;
            }
        }
    }
}

bool SwitchIsPressed(uint8_t sw)
{
    if(sw >= NUM_SWITCHES)
        return false;

    return switches[sw].stableState;
}

bool SwitchPressed(uint8_t sw)
{
    if(sw >= NUM_SWITCHES)
        return false;

    if(switches[sw].pressedEvent)
    {
        switches[sw].pressedEvent = false;
        return true;
    }

    return false;
}

bool SwitchReleased(uint8_t sw)
{
    if(sw >= NUM_SWITCHES)
        return false;

    if(switches[sw].releasedEvent)
    {
        switches[sw].releasedEvent = false;
        return true;
    }

    return false;
}