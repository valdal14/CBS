#include <stdio.h>
#include <stdlib.h>
#include "cbs.h"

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
    printf("count = %d\n", cbs->count);
    free(cbs);
    return 0;
}
