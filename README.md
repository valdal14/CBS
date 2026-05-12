# C Binary Serializer (CBS) 

CBS is a high-performance, C-based Mini-ETL (Extract, Transform, Load) pipeline. It is designed to read raw sensor telemetry, buffer it into a custom $O(1)$ Linked List, validate data quality in real-time using function pointers, and serialize the data into tightly packed binary formats for high-speed database ingestion.

## 🧠 Architecture
1. **Extractor:** Reads raw textual sensor data (CSV) into RAM.
2. **Validator:** A high-speed function pointer router evaluates temperature thresholds based on sensor type.
3. **Serializer:** Splits the stream using Bitwise logic. 
   - `STATUS_VALID`: Packed directly into a high-density `.bin` file.
   - `STATUS_MISSING` / `STATUS_CORRUPT`: Routed to a human-readable `quarantine.log` for Data Engineering review.

## 📊 Quick Start
You'll need to initialize the core structure, load your data, and execute the pipeline. Here is a minimal example demonstrating how to extract sensor data from a CSV and prepare it for serialization.

```c
#include <stdio.h>
#include <stdlib.h>
#include "cbs.h"

/**
 * @brief Extracts SensorData from a CSV file and loads it into the CBS pipeline.
 *
 * This function opens the CSV file specified by CSV_PATH, reads it line by line,
 * parses the temperature and sensor type, and adds the data to the CBS linked list.
 * 
 * @param cbs_ref Double pointer to the CBS core structure.
 * @return void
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

/**
 * @brief Main execution entry point for the CBS Mini-ETL pipeline.
 *
 * Initializes the CBS structure, triggers the CSV extraction, prints the current
 * pipeline status, executes the invisible stitching phase, serializes the data,
 * and finally frees allocated memory.
 *
 * @return int Returns 0 upon successful execution.
 */
int main(void)
{
    struct CBS *cbs = NULL;
    
    init_cbs(&cbs);
    extract_csv(&cbs);
    print_pipeline_status(&cbs);
    
    printf("LOG: Starting invisible stitching phase (v1.1.0)...\n");
    serialize_pipeline(&cbs);
    
    free_cbs(&cbs);
    
    return 0;
}
```

``` text
- SensorData Serialization started -------------
==================================================
Writing SensorData with id: 1
...
Missing value for sensor id: 5
[ERROR] Reporting SensorData error with id: 5
Writing SensorData with id: 6
Writing SensorData with id: 7
...
Writing SensorData with id: 40
==================================================
Total Records: 40 - Valid: 31 - Errors: 9
--------------------------------------------------
```


## 🛠️ Build & Run
```bash
gcc -O2 -W -Wall main.c cbs.c -o cbs_pipeline
./cbs_pipeline
```

