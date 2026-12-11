#include "screenManager.h"
#include "screens.h"
#include "input.h"
#include "measurer.h"
#include "display.h"
#include "data.h"

ScreenManager::ScreenManager(Data& data)
    : data_(data)
    , input_()
    , display_()
    , currentScreen_(MenuScreen(data_, display)) { 

}

void ScreenManager::update(const Input& input, Measurer& measurer, Data& data) {

    if (input.buttonPuskPressed()) {
        //статус::иззмерение
        currentScreen_.event();
    }

//    if (/*данные обновились*/) {
//        redrawingRequired();
//    }

    if (input.encoderHold()) {
        currentScreen_ = menuScreen(display_, data_);
//        redrawingRequired();
    }

    if (input.encoderTurnLeft()) {
        currentScreen_.prevItem();
//        redrawingRequired();
    }

    if (input.encoderTurnRight()) {
        currentScreen_.nextItem();
//        redrawingRequired();
    }

    if (input.encoderPressed()) {
        currentScreen_.event();
//        redrawingRequired();
    }
}

//void UI::redrawingRequired() {
//    redrawRequest = true;
//}
//
//bool UI::requestedRedrawing() {
//    bool result = redrawRequest;
//    redrawRequest = false;
//    return result;
}
