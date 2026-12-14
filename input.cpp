#include "input.h"

Input::Input()
    : control(5, 7, 9)
    , puskBtn(3) {

}

void Input::init() {
    control.setTimeout(4000);
    control.setHoldTimeout(1000);
}

void Input::update() {
    control.tick();
    puskBtn.tick();
}

bool Input::buttonPuskPressed() {
    return puskBtn.click();
}

bool Input::encoderHold() {
    return control.hold();
}

bool Input::encoderTurnLeft() {
    return control.turn() && (control.left() || control.leftH());
}

bool Input::encoderTurnRight() {
  return true;
    return control.turn() && (control.right() || control.rightH());
}

bool Input::holdTurn() {
    return control.pressing();
}

bool Input::encoderPressed() {
    return control.click();
}

bool Input::hideTimeOut() {
    return control.timeout();
}
