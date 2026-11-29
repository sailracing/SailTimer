#include <switch-driver.h>
#include <stdint.h>
#include <time.h>
#include <stdbool.h>
#include <stdio.h>
#include <i2c-driver.h>
#include <i2c-utils.h>

int main()
{
    int i2c_file;
    int result;
    uint32_t now;

    // Initialize I2C
    result = init_io(&i2c_file);
    if (result < 0)
    {
        fprintf(stderr, "Failed to initialize I2C.\n");
        return -1;
    }

    while(1)
    {
        now = GetMilliseconds();

        Debounce_Update(i2c_file, now);

        if(SwitchPressed(MODE_SWITCH))
        {
            fprintf(stdout, "Mode Switch pressed\n");
        }

        if(SwitchPressed(HORN_SWITCH))
        {
            fprintf(stdout, "Horn Switch pressed\n");
        }

        if(SwitchPressed(BUZZER_SWITCH))
        {
            fprintf(stdout, "Buzzer Switch pressed\n");
        }

        // Other application processing here
    }
}
