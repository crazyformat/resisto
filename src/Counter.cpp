#include "Counter.h"

Counter::Counter()
{
    recordCount = 0;
}

void Counter::setup()
{
    if (!LittleFS.begin(true))
    {
        Serial.println("LittleFS Mount Failed!");
        return;
    }
    Record lastRecord = getLastRecord();
    if (lastRecord.count != 0 && lastRecord.timestamp != 0)
    {
        Serial.printf(
            "Restored %d records from file, last record: count=%d, timestamp=%d",
            recordCount, lastRecord.count, lastRecord.timestamp);
        currentCount = lastRecord.count;
    }
    else
    {
        Serial.println("No records found, starting counter from 0");
        currentCount = 0;
    }
}

void Counter::incCounter(unsigned long timestamp)
{
    recordCount++;
    currentCount++;
    saveRecord(currentCount, timestamp);
}

uint8_t Counter::get_count()
{
    return currentCount;
}

void Counter::saveRecord(uint8_t count, unsigned long timestamp)
{
    // Read existing records
    Record *records = readRecords();

    // Add new record
    if (recordCount < MAX_RECORDS)
    {
        records[recordCount].count = count;
        records[recordCount].timestamp = timestamp;
        recordCount++;
    }
    else
    {
        // Shift records (FIFO behavior)
        memmove(records, records + 1, (MAX_RECORDS - 1) * sizeof(Record));
        records[MAX_RECORDS - 1].count = count;
        records[MAX_RECORDS - 1].timestamp = timestamp;
    }

    // Save updated records
    auto file = LittleFS.open(FILE_PATH, "w");
    if (file)
    {
        file.write((uint8_t *)records, sizeof(records));
        file.close();
        Serial.println("Wrote new record to file");
    }
    else
    {
        Serial.println("Failed to write to file");
    }
}

// Function to read records and return a dynamically allocated array
Record *Counter::readRecords()
{
    Record *records = new Record[MAX_RECORDS]; // Dynamically allocate array
    File file = LittleFS.open(FILE_PATH, "r");

    if (file)
    {
        recordCount = file.readBytes((char *)records, sizeof(Record) * MAX_RECORDS) / sizeof(Record);
        file.close();
    }
    else
    {
        Serial.println("No records found.");
        recordCount = 0;
    }

    return records;
}

Record Counter::getLastRecord()
{
    Record lastRecord;
    Record *records = readRecords();
    if (records && recordCount > 0)
    {
        lastRecord = records[recordCount - 1];
        delete[] records;
        return lastRecord;
    }
    else
    {
        Serial.println("No records found");
        return {0, 0};
    }
}