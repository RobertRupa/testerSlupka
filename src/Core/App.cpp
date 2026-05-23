#include <Arduino.h>
#include "Core/App.h"
#include "Core/TaskScheduler.h"
#include "HAL/Display.h"
#include "HAL/Buttons.h"
#include "HAL/PCF8575.h"
#include "UI/ScreenManager.h"
#include "System/AppState.h"
#include "System/Config.hpp"
#include "System/Logger.h"

namespace App {

    enum class BootPhase {
        Splash,
        Scan,
        Complete
    };

    namespace {
        BootPhase s_bootPhase = BootPhase::Splash;
        uint32_t s_bootStartMs = 0;
        uint8_t s_scanAddress = Config::PCF8575_ADDRESS_START;
        uint8_t s_scanCount = 0;
    }

    static void bootTick()
    {
        AppState::Data &state = AppState::instance();
        uint32_t now = millis();

        switch (s_bootPhase) {
            case BootPhase::Splash:
                if ((now - s_bootStartMs) >= Config::BOOT_SPLASH_MS) {
                    s_bootPhase = BootPhase::Scan;
                    s_scanAddress = Config::PCF8575_ADDRESS_START;
                    s_scanCount = 0;
                    Display::showScanProgress(0, 0, 0);
                    Logger::info("Starting PCF8575 address scan");
                }
                break;

            case BootPhase::Scan:
                if (s_scanAddress > Config::PCF8575_ADDRESS_END) {
                    s_bootPhase = BootPhase::Complete;
                    state.bootComplete = true;
                    state.activeScreen = AppState::Screen::Home;
                    state.connectionDirty = true;
                    Logger::infof("PCF8575 scan complete: %u device(s) found", state.detectedCount);
                    ScreenManager::onBootComplete();
                    return;
                }

                {
                    uint8_t address = s_scanAddress;
                    bool found = PCF8575::validate(address);
                    if (found && state.detectedCount < Config::PCF8575_MAX_DEVICES) {
                        state.detectedAddresses[state.detectedCount++] = address;
                        Logger::i2c("Device found");
                        Logger::infof("- address 0x%02X", address);
                    }
                    ++s_scanCount;
                    ++s_scanAddress;
                    Display::showScanProgress(s_scanAddress - Config::PCF8575_ADDRESS_START,
                                              Config::PCF8575_ADDRESS_END - Config::PCF8575_ADDRESS_START + 1,
                                              state.detectedCount);
                }
                break;

            case BootPhase::Complete:
                break;
        }
    }

    void initialize()
    {
        Serial.begin(115200);
        Logger::begin();
        Logger::infof("Firmware %s starting", Config::FIRMWARE_VERSION);

        Display::init();
        Buttons::init();
        PCF8575::init();
        AppState::reset();
        ScreenManager::initialize();
        Scheduler::init();

        Scheduler::schedule(Config::BUTTON_SCAN_INTERVAL_MS, Buttons::tick);
        Scheduler::schedule(Config::UI_UPDATE_INTERVAL_MS, ScreenManager::update);
        Scheduler::schedule(Config::UI_POLL_INTERVAL_MS, ScreenManager::poll);
        Scheduler::schedule(Config::CONNECTION_POLL_INTERVAL_MS, ScreenManager::refreshConnection);
        Scheduler::schedule(Config::BOOT_TASK_INTERVAL_MS, bootTick);

        s_bootPhase = BootPhase::Splash;
        s_bootStartMs = millis();
        Display::showBootSplash();
    }

    void poll()
    {
        Scheduler::poll();
    }
}
