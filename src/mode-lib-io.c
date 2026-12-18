#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stderr.h>
#include <read-text.h>
#include <cJSON.h>
#include <mode-lib-io.h>

int parseModeLibrary(cJSON **json, char *modeName) {
    // Read the JSON file into a string
    char *json_string = read_text_file(modeName);
    if (json_string == NULL) {
        fprintf(stderr, "Failed to read JSON file.\n");
        return 1;
    }

    // Parse the JSON string
    *json = cJSON_Parse(json_string);
    if (*json == NULL) {
        fprintf(stderr, "Failed to parse JSON.\n");
        free(json_string);
        return 1;
   }

    return 0;
}

int getCurrentMode(cJSON *json, int *currentMode)
{
    cJSON *mode = cJSON_GetObjectItemCaseSensitive(json, "current mode");
    if (!cJSON_IsNumber(mode))
    {
        fprintf(stderr, "Failed to get current mode.\n");
        return -1;      // field missing or wrong type
    }

    *currentMode = mode->valueint;

    return 0;
}

int getModeInfo(cJSON *json, int modeIndex, ModeInfo *modeInfo)
{
    cJSON *modes = cJSON_GetObjectItemCaseSensitive(json, "mode dictionary");
    if (!cJSON_IsArray(modes))
    {
        fprintf(stderr, "Failed to get mode dictionary.\n");
        return -1;      // field missing or wrong type
    }

    cJSON *mode = cJSON_GetArrayItem(modes, modeIndex - 1);
    if (!cJSON_IsObject(mode))
    {
        fprintf(stderr, "Failed to get mode at index %d.\n", modeIndex);
        return -1;      // field missing or wrong type
    }

    strncpy(modeInfo->rule, cJSON_GetObjectItemCaseSensitive(mode, "rule")->valuestring, sizeof(modeInfo->rule) - 1);
    modeInfo->rule[sizeof(modeInfo->rule) - 1] = '\0';
    strncpy(modeInfo->length, cJSON_GetObjectItemCaseSensitive(mode, "length")->valuestring, sizeof(modeInfo->length) - 1);
    modeInfo->length[sizeof(modeInfo->length) - 1] = '\0';
    strncpy(modeInfo->alert, cJSON_GetObjectItemCaseSensitive(mode, "alert")->valuestring, sizeof(modeInfo->alert) - 1);
    modeInfo->alert[sizeof(modeInfo->alert) - 1] = '\0';
    strncpy(modeInfo->rolling, cJSON_GetObjectItemCaseSensitive(mode, "rolling")->valuestring, sizeof(modeInfo->rolling) - 1);
    modeInfo->rolling[sizeof(modeInfo->rolling) - 1] = '\0';

    cJSON *eventsArray = cJSON_GetObjectItemCaseSensitive(mode, "events");
    if (!cJSON_IsArray(eventsArray))
    {
        fprintf(stderr, "Failed to get events array for mode at index %d.\n", modeIndex);
        return -1;      // field missing or wrong type
    }

    int result = getModeEvents(eventsArray, modeInfo->events, &modeInfo->numEvents);
    if (result != 0)
    {
        fprintf(stderr, "Failed to get mode events for mode at index %d.\n", modeIndex);
        return result;  // propagate error from getModeEvents
    }

    return 0;
}

int getModeEvents(cJSON *modeInfo, ModeEvent *events, int *numEvents)
{
    cJSON *eventsArray = cJSON_GetObjectItemCaseSensitive(modeInfo, "events");
    if (!cJSON_IsArray(eventsArray))
    {
        return -1;      // field missing or wrong type
    }

    int count = cJSON_GetArraySize(eventsArray);
    if (count > 50) {
        count = 50; // Limit to 50 events
    }

    for (int i = 0; i < count; i++)
    {
        cJSON *eventItem = cJSON_GetArrayItem(eventsArray, i);
        if (!cJSON_IsObject(eventItem))
        {
            return -1; // field missing or wrong type
        }

        cJSON *line1 = cJSON_GetObjectItemCaseSensitive(eventItem, "line1");
        cJSON *line2 = cJSON_GetObjectItemCaseSensitive(eventItem, "line2");
        cJSON *time = cJSON_GetObjectItemCaseSensitive(eventItem, "time");
        cJSON *type = cJSON_GetObjectItemCaseSensitive(eventItem, "type");
        cJSON *duration = cJSON_GetObjectItemCaseSensitive(eventItem, "duration");
        cJSON *repeat = cJSON_GetObjectItemCaseSensitive(eventItem, "repeat");

        if (!cJSON_IsString(line1) || !cJSON_IsString(line2) || !cJSON_IsNumber(time) ||
            !cJSON_IsNumber(type) || !cJSON_IsNumber(duration) || !cJSON_IsNumber(repeat))
        {
            return -1; // field missing or wrong type
        }

        strncpy(events[i].line1, line1->valuestring, sizeof(events[i].line1) - 1);
        events[i].line1[sizeof(events[i].line1) - 1] = '\0';
        strncpy(events[i].line2, line2->valuestring, sizeof(events[i].line2) - 1);
        events[i].line2[sizeof(events[i].line2) - 1] = '\0';
        events[i].time = time->valueint;
        events[i].type = type->valueint;
        events[i].duration = duration->valueint;
        events[i].repeat = repeat->valueint;
    }

    *numEvents = count;
    return 0;
}