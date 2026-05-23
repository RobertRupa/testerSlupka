#include <Arduino.h>
#include "Core/App.h"

void setup()
{
    App::initialize();
}

void loop()
{
    App::poll();
}
