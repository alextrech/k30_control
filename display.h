#pragma once
#include <TFT_eSPI.h>

struct Data;
enum class Mode;

class Display {
public:
    Display();
    void init();
    void drawMain(int selectedItem, const Data& data);
    void updateCell(int cellNum, const Data& data);
private:
    
    TFT_eSPI tft;
};
