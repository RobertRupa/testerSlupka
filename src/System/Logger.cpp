#include "System/Logger.h"
#include <stdarg.h>

namespace Logger {

    static void logPrefix(const char *prefix, const char *message)
    {
        Serial.print(prefix);
        Serial.print(" ");
        Serial.println(message);
    }

    void begin()
    {
        if (!Serial) {
            Serial.begin(115200);
        }
        delay(10);
        Serial.println("[INFO] Logger started");
    }

    void info(const char *message)
    {
        logPrefix("[INFO]", message);
    }

    void warn(const char *message)
    {
        logPrefix("[WARN]", message);
    }

    void error(const char *message)
    {
        logPrefix("[ERROR]", message);
    }

    void i2c(const char *message)
    {
        logPrefix("[I2C]", message);
    }

    void ui(const char *message)
    {
        logPrefix("[UI]", message);
    }

    void infof(const char *format, ...)
    {
        char buffer[128];
        va_list args;
        va_start(args, format);
        vsnprintf(buffer, sizeof(buffer), format, args);
        va_end(args);
        info(buffer);
    }
}
