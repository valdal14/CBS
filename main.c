#include <stdio.h>
#include <stdlib.h>
#include "cbs.h"

/**
 * @brief Extract SensorData from a csv file
 * @param struct CBS double pointer
 * return void
 */
void extract_csv(struct CBS **cbs_ref)
{
    FILE *csv = fopen(CSV_PATH, "r");
    if(csv == NULL) exit(1);
    
    char line[256];
    float temp = 0;
    int type = 0;

    while(fgets(line, sizeof(line), csv) != NULL)
    {
        sscanf(line, "%f,%d", &temp, &type);
        if(type == 0) add_sensor_data(cbs_ref, temp, INDOOR_TEMP);
        if(type == 1) add_sensor_data(cbs_ref, temp, ENGINE_TEMP);
    }

    fclose(csv);
}

int main(void)
{
    struct CBS *cbs = NULL;
    init_cbs(&cbs);
    extract_csv(&cbs);
    print_pipeline_status(&cbs);
    serialize_pipeline(&cbs);
    free_cbs(&cbs);
    return 0;
}
