#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cbs.h"

unsigned char (*validation[2])(float) = {val_indoor, val_engine};

/**
 * @brief Validate the given temp
 * @param float temp
 * @return unsigned char
 */
unsigned char val_indoor(float temp)
{
    // common CSV missing data flag
    if(temp == -999) return STATUS_MISSING_DATA;
    return temp >= 15.0 && temp <= 30.0 ? STATUS_VALID : STATUS_CORRUPT;
}

/**
 * @brief Validate the given temp 
 * @param float temp
 * @return unsigned char
 */
unsigned char val_engine(float temp)
{
    if(temp == -999) return STATUS_MISSING_DATA;
    return temp >= 90.0 && temp <= 150.0 ? STATUS_VALID : STATUS_CORRUPT;
}

/**
 * @brief Show the error message based on the given object_type
 * @param int object_type
 * @return void
 */
void show_error(int object_type)
{
    switch(object_type)
    {
        case 0:
            ERR01;
            exit(1);
        case 1:
            ERR06;
            exit(1);
        case 2:
            ERR06;
            exit(1);
        default:
            ERR00;
            exit(1);
    }
}

/**
 * @brief Validates the status of a single SensorData flag 
 * if the status is valid return 1 otherwise returns false
 * @param int status: The status flaag of the SensorData
 * @param int id: The id of the SensorData
 * @return int
 */
int check_for_sensor_data_error(int status, int id)
{

    if((status & STATUS_VALID) == 1) return 1;
    
    switch(status)
    {        
        case 2:
            ERR02(id);
            break;
        case 4:
            ERR04(id);
            break;
        default:
            ERR03(id);
            break;
    }

    return 0;
}

/**
 * @brief Initialise the ETL Data Structure Wrapper
 * @param struct CBS double pointer
 * @return void
 */
void init_cbs(struct CBS **cbs_ref)
{
    struct CBS *cbs = (struct CBS *)calloc(1, sizeof(struct CBS));
    if(cbs == NULL) show_error(CBS_O);

    cbs->head = NULL;
    cbs->tail = NULL;
    cbs->count = 0;
    
    *cbs_ref = cbs;
}

/**
 * @brief Add a new Sensor recording 
 * @param struct CBS double pointer
 * @param float temp
 * @param int sensor_type
 * @return void
 */
void add_sensor_data(struct CBS **cbs_ref, float temp, int sensor_type)
{
    // set the new id 
    int id = cbs_ref[0]->count + 1;
    // allocate space for the new Sensor
    struct Sensor *sensor = (struct Sensor *)malloc(sizeof(struct Sensor));
    if(sensor == NULL) show_error(SEN_O);
    // instanciate a new SensorData 
    struct SensorData data;
    data.sensor_id = id;
    data.temperature = temp;
    data.status = validation[sensor_type](temp);
    // add the SensorData to the Sensor
    sensor->data.sensor_id = id;
    sensor->data.temperature = temp;
    sensor->data.status = data.status;
    sensor->next = NULL;
    // increment the count 
    cbs_ref[0]->count += 1;

    if(cbs_ref[0]->head == NULL)
    {
        cbs_ref[0]->head = sensor;
        cbs_ref[0]->tail = sensor;
    }
    else
    {
        cbs_ref[0]->tail->next = sensor;
        cbs_ref[0]->tail = sensor;
    }
}

/**
 * @brief Serializes the data and stores the valid and the errors
 * on disk.
 * @param struct CBS double pointer
 * @return void
 */
void serialize_pipeline(struct CBS **cbs_ref)
{
    printf("\n- SensorData Serialization started -------------\n");
    printf("==================================================\n");
    int records = cbs_ref[0]->count;
    int n_errors = 0;
    int n_valid = 0;

    FILE *fbytes = fopen(CLEAN_DATA_PATH, "wb");
    if(fbytes == NULL) show_error(FIL_O);
    
    FILE *ferror = fopen(QUARANTINE_DATA_PATH, "w");
    if(ferror == NULL) show_error(FIL_O);

    struct Sensor *current = cbs_ref[0]->head;

    while(current != NULL)
    {
        if(check_for_sensor_data_error(current->data.status, current->data.sensor_id) == 1)
        {
            printf("Writing SensorData with id: %d\n", current->data.sensor_id);
            fwrite(&current->data, sizeof(struct SensorData), 1, fbytes);
            n_valid += 1;
        }
        else
        {
            printf("[ERROR] Reporting SensorData error with id: %d\n", current->data.sensor_id); 
            fprintf(ferror, 
                    "SensorData id: %d - Temp: %.2f - Status: %d\n", 
                    current->data.sensor_id, current->data.temperature, current->data.status
            );
            n_errors += 1;
        }

        current = current->next;
    }

    fclose(fbytes);
    fclose(ferror);

    printf("==================================================\n");
    printf("Total Records: %d - Valid: %d - Errors: %d\n", records, n_valid, n_errors);
    printf("--------------------------------------------------\n");
}

/**
 * @brief Map the status to a human-readable form
 * @param unsigned char status
 * @param int id
 * @return void
 */
void map_status(unsigned char status, int id)
{
    switch(status)
    {
        case 1:
            printf("SensorData with id '%d' is VALID\n", id);
            break;
        case 2:
            printf("SensorData with id '%d' is MISSING\n", id);
            break;
        case 4:
            printf("SensorData with id '%d' is CORRUPTED\n", id);
            break;
        default:
            exit(1);
    }
}

/**
 * @brief Prints the current status of the SensorData
 * @param struct CBS double pointer
 * @return void
 */
void print_pipeline_status(struct CBS **cbs_ref)
{
    if(cbs_ref[0]->count == 0) return;

    printf("\n- Current CBS SensorData -------------\n");

    struct Sensor *current = cbs_ref[0]->head;

    while(current != NULL)
    {
        printf("====================================\n");
        printf("ID = %d\n", current->data.sensor_id);
        printf("Temp = %.2f\n", current->data.temperature);
        map_status(current->data.status, current->data.sensor_id);
        printf("====================================\n");
        current = current->next;
    }

    printf("---------------------------------------\n");
}

/**
 * @brief Deallocated all previosly allocated objects
 * @param struct CBS double pointer
 * @return void
 */
void free_cbs(struct CBS **cbs_ref)
{
    if(cbs_ref[0]->count == 0) return;
    
    struct Sensor *current = cbs_ref[0]->head;
    struct Sensor *next_node = NULL;

    while(current != NULL)
    {
        next_node = current->next;
        free(current);
        current = next_node;
    }

    free(*cbs_ref);
    *cbs_ref = NULL;
}
