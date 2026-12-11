#pragma once
#include <EncButton.h>

class Input {
public:
    Input();
    void init();
    void update();
    bool buttonPuskPressed();
    bool encoderHold();
    bool encoderTurnLeft();
    bool encoderTurnRight();
    bool holdTurn();
    bool encoderPressed();
    bool hideTimeOut();
private:
    EncButton control;
    Button puskBtn;
};
