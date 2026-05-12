#include "cbs.h"

/**
 * @brief Mock the extraction of the data 
 * @param struct CBS double pointer
 * @return void
 */
void extract_data(struct CBS **cbs_ref)
{
    add_sensor_data(cbs_ref, 17.0, INDOOR_TEMP);
    add_sensor_data(cbs_ref, 27.34, INDOOR_TEMP);
    add_sensor_data(cbs_ref, 17.98, INDOOR_TEMP);
    // invalid data mock 
    add_sensor_data(cbs_ref, -999.0, ENGINE_TEMP);
    add_sensor_data(cbs_ref, 800, INDOOR_TEMP);
}

int main(void)
{
    struct CBS *cbs = NULL;
    init_cbs(&cbs);
    extract_data(&cbs);
    print_pipeline_status(&cbs);
    serialize_pipeline(&cbs);
    free_cbs(&cbs);
    return 0;
}
