#include "screenManager.h"
#include "input.h"
#include "measurer.h"
#include "display.h"
#include "data.h"

ScreenManager::ScreenManager(Data& data)
    : data_(data)
    , display_()
    , currentScreen_(MenuScreen(data_, display)) { 

}

void ScreenManager::update(const Input& input, Measurer& measurer, Data& data) {

    if (input.buttonPuskPressed()) {
        switch (currentScreen) {
            case Screen::Main:
                data.currentMode = Mode::MEASURE_ALL;
                data.resultValues.setMeasureState(data.currentMode, MeasureState::PROCESS);
//                data.setProcessPercent(10);
                measurer.sendingRequired();
                redrawingRequired();
                break;
//            case Screen::AmperageControl:
//                data.currentMode = Mode::CONTROL_IB;
//                data.resultValues.setMeasureState(data.currentMode, MeasureState::PROCESS);
//                data.setProcessPercent(10);
//                measurer.sendingRequired();
//                redrawingRequired();
//                break;
//            case Screen::Calibration:
//                data.calibrValues.setMeasureState(MeasureState::PROCESS);
//                data.setProcessPercent(10);
//                measurer.sendingRequired();
//                redrawingRequired();
//                break;
        }
    }

    if (/*данные обновились*/) {
        redrawingRequired();
    }

    if (input.encoderHold()) {
        currentScreen = menuScreen(display_, data_);
        redrawingRequired();
    }

    if (input.encoderTurnLeft()) {
//        if (data.amperageValues.currentChange() != AmperageValues::ChangeType::OFF) {
//            data.amperageValues.setValue(data.amperageValues.currentChange(), data.amperageValues.value(data.amperageValues.currentChange()) + (input.holdTurn() ? 10 : 1));
//        } else {
//            if (currentItem == 0) {
//                currentItem = maxItemOnScreen[(int)currentScreen];
//            } else if (currentItem > 1) {
//                currentItem--;
//            } else currentItem = maxItemOnScreen[(int)currentScreen];
//        }
        redrawingRequired();
    }

    if (input.encoderTurnRight()) {
//        if (data.amperageValues.currentChange() != AmperageValues::ChangeType::OFF) {
//            data.amperageValues.setValue(data.amperageValues.currentChange(), data.amperageValues.value(data.amperageValues.currentChange()) - (input.holdTurn() ? 10 : 1));
//        } else {
//            if (currentItem < maxItemOnScreen[(int)currentScreen]) {
//                currentItem++;
//            } else currentItem = 1;
//        }
        redrawingRequired();
    }

    if (input.encoderPressed()) {
//        switch (currentScreen) {
//            case Screen::Main:
//            case Screen::AmperageControl:
//                if (data.amperageValues.currentChange() == AmperageValues::ChangeType::OFF) {
//                    if (currentItem)
//                        data.amperageValues.change(currentItem == 1 ? AmperageValues::ChangeType::IB : AmperageValues::ChangeType::IK);
//                    data.blink = false;
//                    data.timers.setTimer(Timers::Type::TIMER_3, 1000);
//                } else {
//                    currentItem = ((data.amperageValues.currentChange() == AmperageValues::ChangeType::IB) ? 1 : 2);
//                    data.amperageValues.change(AmperageValues::ChangeType::OFF);
//                    data.updatingEepromRequired();
//                }
//                redrawingRequired();
//                break;
////            case Screen::SettingAmperage:
////                data.updatingEepromRequired();
////                currentItem = (data.currentMode == Mode::SETTING_IB ? 1 : 2);
////                data.currentMode = Mode::NONE;
////                currentScreen = Screen::Main;
////                redrawingRequired();
////                break;
//            case Screen::Menu:
//                switch (currentItem) {
//                    case 1: //measure
//                        currentItem = 0;
//                        data.currentMode = Mode::NONE;
//                        currentScreen = Screen::Main;
//                        break;
//                    case 2: //amperage control
//                        currentItem = 0;
//                        data.currentMode = Mode::NONE;
//                        currentScreen = Screen::AmperageControl;
//                        break;
//                    case 3: //calibration
//                        currentItem = 3;
//                        data.currentMode = Mode::CALIBRATION;
//                        currentScreen = Screen::Calibration;
//                        data.calibrValues.setMeasureState(MeasureState::OK);
//                    break;
//                }
//                redrawingRequired();
//                break;
//            case Screen::Calibration:
//                switch (currentItem) {
//                    case 1: //Сброс
//                        data.calibrValues.setMeasureState(MeasureState::OK);
//                        data.calibrValues.setValues(0, 0);
//                        currentItem = 3;
//                        break;
//                    case 3: //ОК
//                        data.updatingEepromRequired();
//                        data.calibrValues.saveValues();
//                    case 2: //Отмена
//                        data.currentMode = Mode::NONE;
//                        currentScreen = Screen::Main;
//                        currentItem = 0;
//                        break;
//                }
//                redrawingRequired();
//                break;
//        }
    }
}

void UI::draw(const Display& display, const Data& data) {
    while (UIStateManager.isInvalidate()) {

        //рисовать/обновлять
      
    }
}

void UI::redrawingRequired() {
    redrawRequest = true;
}

bool UI::requestedRedrawing() {
    bool result = redrawRequest;
    redrawRequest = false;
    return result;
}
