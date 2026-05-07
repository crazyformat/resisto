#include <Arduino.h>
#include <LittleFS.h>
#define FILE_PATH "/data.bin"
#define MAX_RECORDS 1000 // Maximum stored records

struct Record
{
    uint8_t count;
    unsigned long timestamp;
};

class Counter
{
public:
    Counter(); // Constructor

    void setup();
    void saveRecord(uint8_t count, unsigned long timestamp);
    Record *readRecords();
    Record getLastRecord();
    void incCounter(unsigned long timestamp);
    uint8_t get_count();

private:
    int recordCount;
    int currentCount;
};
