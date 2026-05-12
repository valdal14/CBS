# C Binary Serializer (CBS) 

CBS is a high-performance, C-based Mini-ETL (Extract, Transform, Load) pipeline. It is designed to read raw sensor telemetry, buffer it into a custom $O(1)$ Linked List, validate data quality in real-time using function pointers, and serialize the data into tightly packed binary formats for high-speed database ingestion.

## 🧠 Architecture
1. **Extractor:** Reads raw textual sensor data (CSV) into RAM.
2. **Validator:** A high-speed function pointer router evaluates temperature thresholds based on sensor type.
3. **Serializer:** Splits the stream using Bitwise logic. 
   - `STATUS_VALID`: Packed directly into a high-density `.bin` file.
   - `STATUS_MISSING` / `STATUS_CORRUPT`: Routed to a human-readable `quarantine.log` for Data Engineering review.

## 🛠️ Build & Run
```bash
gcc -O2 -W -Wall main.c cbs.c -o cbs_pipeline
./cbs_pipeline
```

