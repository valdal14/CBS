#include <stdio.h>
#include <stdlib.h>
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
        default:
            ERR00;
            exit(1);
    }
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

int main(void)
{
    struct CBS *cbs = NULL;
    init_cbs(&cbs);
    
    // testing the validation
    assert_indoor_temp_valid();
    assert_indoor_temp_corrupt();
    assert_indoor_temp_missing_data();

    free(cbs);
    return 0;
}
