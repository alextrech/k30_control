#pragma once

class Screen;
class Measurer;
class Input;
class Display;
struct Data;

class ScreenManager {
public:
    ScreenManager(Screen* const* screens);
    void init();
    void update(const Input& input, Measurer& measurer, Data& data);
private:
    Screen* const* screens_;
    int currentScreen_;
    void changeScreen(int screen);
    //    void updateScreen();
};
