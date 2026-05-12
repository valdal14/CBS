#ifndef CBS_H
#define CBS_H

#include <stddef.h>

// Filenames
#define CSV_PATH "sensors.csv"
#define CLEAN_DATA_PATH "clean_data.bin"
#define QUARANTINE_DATA_PATH "quarantine.log"
// Status Flags
#define STATUS_VALID (1 << 0)
#define STATUS_MISSING_DATA (1 << 1)
#define STATUS_CORRUPT (1 << 2)
// Objects
#define CBS_O 0
#define SEN_O 1
#define FIL_O 2
// Errors
#define ERR00 fprintf(stderr, "Unsupported object type\n");
#define ERR01 fprintf(stderr, "Could not allocated space for the CBS wrapper\n");
#define ERR02(id) fprintf(stderr, "Missing value for sensor id: %d\n", id);
#define ERR03(id) fprintf(stderr, "Invalid status for sensor id: %d\n", id);
#define ERR04(id) fprintf(stderr, "Corrupted value for sensor id: %d\n", id);
#define ERR05 fprintf(stderr, "Could not open file resource, please check permissions or path\n");
#define ERR06 fprintf(stderr, "Could not allocated space for the new Sensor\n");
// Validation functions
#define INDOOR_TEMP 0
#define ENGINE_TEMP 1

struct SensorData
{
    int sensor_id;
    float temperature;
    unsigned char status;
}__attribute__((packed));

struct Sensor
{
    struct SensorData data;
    struct Sensor *next;
};

struct CBS
{
    struct Sensor *head;
    struct Sensor *tail;
    int count;
};

void init_cbs(struct CBS **cbs_ref);
void add_sensor_data(struct CBS **cbs_ref, float temp, int sensor_type);
void serialize_pipeline(struct CBS **cbs_ref);
void free_cbs(struct CBS **cbs_ref);
void print_pipeline_status(struct CBS **cbs_ref);

// Validation Engine 
extern unsigned char (*validation[2])(float);
unsigned char val_indoor(float temp);
unsigned char val_engine(float temp);

// Test functions 
void assert_indoor_temp_valid(void);
void assert_indoor_temp_corrupt(void);
void assert_indoor_temp_missing_data(void);

#endif
