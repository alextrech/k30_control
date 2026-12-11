#pragma once

class Screen;
class Measurer;
struct Data;

class ScreenManager {
public:
    ScreenManager();
    void update(const Input& input, Measurer& measurer, Data& data);
//    void drawScreen(const Display& display, const Data& data);
//    void updateScreen();
//    bool requestedRedrawing();
private:
    Screen currentScreen_;
    Data &data_;
    Input input_;
    Display display_;
//    void redrawingRequired();
//    bool redrawRequest_ = false;
};
