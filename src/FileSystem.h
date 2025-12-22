#pragma once
#include <Arduino.h>
#include <LittleFS.h>
#include <FS.h>

class FileSystem {
public:
    static bool init() {
        // Mount LittleFS, format if failed
        // Using "littlefs" partition label to match partitions.csv
        if (!LittleFS.begin(true, "/littlefs", 10, "littlefs")) {
            Serial.println("LittleFS Mount Failed");
            return false;
        }
        Serial.println("LittleFS Mounted Successfully");
        
        Serial.printf("Total space: %llu bytes\n", LittleFS.totalBytes());
        Serial.printf("Used space: %llu bytes\n", LittleFS.usedBytes());
        return true;
    }

    static void writeFile(const char * path, const char * message) {
        Serial.printf("Writing file: %s\n", path);
        File file = LittleFS.open(path, FILE_WRITE);
        if(!file) {
            Serial.println("Failed to open file for writing");
            return;
        }
        if(file.print(message)) {
            Serial.println("File written");
        } else {
            Serial.println("Write failed");
        }
        file.close();
    }

    static String readFile(const char * path) {
        Serial.printf("Reading file: %s\n", path);
        File file = LittleFS.open(path);
        if(!file || file.isDirectory()) {
            Serial.println("Failed to open file for reading");
            return String();
        }
        String content = file.readString();
        file.close();
        return content;
    }
};
