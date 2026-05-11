#ifndef CBS_H
#define CBS_H

#include <stddef.h>

#define STATUS_VALID (1 << 0)
#define STATUS_MISSING_DATA (1 << 1)
#define STATUS_CORRUPT (1 << 2)
// Objects
#define CBS_O 0
// Errors
#define ERR00 fprintf(stderr, "Unsupported object type\n");
#define ERR01 fprintf(stderr, "Could not allocated space for the CBS wrapper\n");

struct SensorData
{
    int sensor_id;
    float temperature;
    unsigned char status;
};

struct Sensor
{
    struct SensorData *sensor_data;
    struct Sensor *next;
};

struct CBS
{
    struct Sensor *head;
    struct Sensor *tail;
    int count;
};


#endif
