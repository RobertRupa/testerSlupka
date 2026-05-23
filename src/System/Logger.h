#pragma once

#include <Arduino.h>

namespace Logger {
    void begin();
    void info(const char *message);
    void warn(const char *message);
    void error(const char *message);
    void i2c(const char *message);
    void ui(const char *message);
    void infof(const char *format, ...);
}
