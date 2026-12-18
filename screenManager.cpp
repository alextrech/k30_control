#include "screenManager.h"
#include "screens.h"
#include "input.h"
#include "measurer.h"
#include "display.h"
#include "data.h"

ScreenManager::ScreenManager(Screen* const* screens)
    : screens_(screens)
    , currentScreen_(1) { 
    
}

void ScreenManager::init() {
    screens_[currentScreen_]->fullDraw();
}

void ScreenManager::update(const Input& input, Measurer& measurer, Data& data) {

    if (input.buttonPuskPressed()) {
        if (appContext.currentMode == Mode::NONE) {
            if (currentScreen_ == 1) {  //measureScreen
                appContext.currentMode = Mode::MEASURE;
                data.resultValues.prepareForNew();
                screens_[currentScreen_]->event();
                measurer.startMeasure();
            }
        }
    }

//    if (/*данные обновились*/) {
//        redrawingRequired();
//    }

    if (input.encoderHold()) {
        changeScreen(0);
//        redrawingRequired();
    }

    if (input.encoderTurnLeft()) {
        screens_[currentScreen_]->prevItem();
//        redrawingRequired();
    }

    if (input.encoderTurnRight()) {
        screens_[currentScreen_]->nextItem();
//        redrawingRequired();
    }

    if (input.encoderPressed()) {
        screens_[currentScreen_]->event();
//        redrawingRequired();
    }

    if (measurer.resultIsReady()) {
        if (appContext.currentMode == Mode::MEASURE && currentScreen == 1) {  //measureScreen
            screens_[currentScreen_]->nextItem();
        }
    }

    if (screens_[currentScreen_]->isDirty()) {
        if (screens_[currentScreen_]->nextScreen()) {
            changeScreen(screens_[currentScreen_]->nextScreen());
        } else screens_[currentScreen_]->update();
    }
}

void ScreenManager::changeScreen(int screen) {
    currentScreen_ = screen;
    screens_[currentScreen_]->fullDraw();
}
