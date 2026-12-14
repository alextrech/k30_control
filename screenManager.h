#pragma once

class Screen;
class Measurer;
class Input;
class Display;
struct Data;

class ScreenManager {
public:
    ScreenManager(Screen* const* screens);
    void update(const Input& input, Measurer& measurer, Data& data);
private:
    Screen* const* screens_;
    int currentScreen_;
    Data& data_;
    Input& input_;
    Display& display_;

    void changeScreen(int screen);
    //    void updateScreen();
};
