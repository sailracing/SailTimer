#include <mode-lib-io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cJSON.h>

int main(void) {

    int result;
    cJSON *json = NULL;
    ModeInfo modeInfo;

    result = parseModeLibrary(&json, "../mode-files/mode-library.json");
    if (result != 0) {
        fprintf(stderr, "Failed to parse mode library.\n");
        return 1;
    }

    int currentMode;
    result = getCurrentMode(json, &currentMode);
    if (result != 0) {
        fprintf(stderr, "Failed to get current mode.\n");
        return 1;
    }

    printf("Current mode: %d\n", currentMode);

    result = getModeInfo(json, currentMode, &modeInfo);
    if (result != 0) {
        fprintf(stderr, "Failed to get mode info.\n");
        return 1;
    }

    printf("Current mode: %d\n", currentMode);
    printf("Mode rule: %s\n", modeInfo.rule);
    printf("Mode length: %d\n", modeInfo.length);
    printf("Mode alert: %s\n", modeInfo.alert);
    printf("Mode rolling: %s\n", modeInfo.rolling);
    printf("Number of events: %d\n", modeInfo.numEvents);

    printf("Events:\n");

    int i;
    for (i = 0; i < modeInfo.numEvents; i++) {
        printf("Event line 1: %s\n", modeInfo.events[i].line1);
        printf("Event line 2: %s\n", modeInfo.events[i].line2);
        printf("Event time: %d\n", modeInfo.events[i].time);
        printf("Event type: %d\n", modeInfo.events[i].type);
        printf("Event duration: %d\n", modeInfo.events[i].duration);
        printf("Event repeat: %d\n", modeInfo.events[i].repeat);
        printf("\n");
    }

    return 0;
}