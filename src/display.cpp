#include "display.h"
#include <SPI.h>

#define TFT_DC   22
#define TFT_CS   17
#define TFT_RST  20
#define TFT_BL   21

Arduino_DataBus *bus = nullptr;
Arduino_GFX *gfx = nullptr;

void display_init()
{
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    // SPI hardware init (RP2040 correct)
    SPI.begin();

    delay(20);

    // HWSPI bus
    bus = new Arduino_SWSPI( 22 /* DC */, 17 /* CS */, 18 /* SCK */, 19 /* MOSI */, GFX_NOT_DEFINED /* MISO */ );

    gfx = new Arduino_SSD1283A(bus, TFT_RST, 0);

    gfx->begin();
    gfx->fillScreen(0x001F);
    gfx->setRotation(2);
    gfx->setCursor(10, 10);
    gfx->println("SSD1283A OK");

    digitalWrite(TFT_BL, LOW);
}