#include <mode-lib-io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <read-text.h>
#include <cJSON.h>

typedef struct {
    char line1[10];
    char line2[10];
    int time;
    int type;
    int duration;
    int repeat;
} ModeEvent;

typedef struct {
    char rule[10];
    char length[10];
    char alert[10];
    char rolling[10];
    int numEvents;
    ModeEvent events[50];
} ModeInfo;

int parseModeLibrary(cJSON *json, char *modeName);

int getCurrentMode(cJSON *json, int *currentMode);

int getModeInfo(cJSON *json, int modeIndex, cJSON **modeInfo);

int getModeEvents(cJSON *json, cJSON *modeInfo, ModeEvents *events, int *numEvents);
