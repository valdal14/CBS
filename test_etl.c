#include <stdio.h>
#include "cbs.h"

void assert_indoor_temp_valid(void)
{
    float test_temp = 22.5;
    unsigned char status = validation[INDOOR_TEMP](test_temp);
    printf("result = %d\n", status);
    if((status & STATUS_VALID) == 1)
    {
        printf("Passed!\n");
    }
    else
    {
        printf("Failed\n");
    }
}

void assert_indoor_temp_corrupt(void)
{
    float test_temp = 214;
    unsigned char status = validation[INDOOR_TEMP](test_temp);
    printf("result = %d\n", status);
    if((status & STATUS_CORRUPT) == 4)
    {
        printf("Passed!\n");
    }
    else
    {
        printf("Failed\n");
    }
}

void assert_indoor_temp_missing_data(void)
{
    float test_temp = -999;
    unsigned char status = validation[INDOOR_TEMP](test_temp);
    printf("result = %d\n", status);
    if((status & STATUS_MISSING_DATA) == 2)
    {
        printf("Passed!\n");
    }
    else
    {
        printf("Failed\n");
    }
}
