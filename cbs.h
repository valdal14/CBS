#ifndef CBS_H
#define CBS_H

#include <stddef.h>

#define STATUS_VALID (1 << 0)
#define STATUS_MISSING_DATA (1 << 1)
#define STATUS_CORRUPT (1 << 2)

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

struct LinkedList
{
    struct Sensor *head;
    struct Sensor *tail;
    int count;

};


#endif
