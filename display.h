#pragma once
#include <TFT_eSPI.h>

struct Data;
enum class Mode;

class Display {
public:
    void init();
    /* Menu */
    void fullDrawMenu();
    void changeMenuItem(int nextItem, int prevItem);
    //
    /* Measure */
    void fullDrawMeasure();
    void changeMeasureCell(int nextCell, int prevCell);
    void drawMeasureResult(int cell);
    int getXCell(int cell);
    int getYCell(int cell);
    void changeMeasureSet(int set);
    void changeMeasureItem(int item);
    //
    /* Setting */
    void fullDrawSetting();
    void updateCalibration();
    void changeCalibrationItem(int item, bool isSelected);
private:
    void drawPersistent();
    void drawHeader();
    void drawFooter();
    /* Menu */
    void drawMenuItem(int item, bool isSelected);
    //
    /* Measure */
    void drawMeasureCell(int cell, bool isSelected);
    TFT_eSPI tft;
    /* Setting */
    void drawCalibrationItem(int item, bool isSelected);
    //

    struct Constants {
        const int start = 25;
        const int end = 479 - start;
        const int xCntrClbrBtnSAVE = end - 50;
        const int xCntrClbrBtnCNCL = end - 110;
        const int yCntrClbrBtns = 290 - 15 - 10;
    } constants;
};
