#include "display.h"
#include "stringsContent.h"

void Display::init() {
    tft.init();
    tft.setRotation(3);                       // 480x320
    tft.fillScreen(TFT_BLACK);
}

/* ------------------------------------------------------------------------------ *//* Menu */

void Display::fullDrawMenu() {
    tft.fillScreen(TFT_BLACK);    //TODO("вынести в функцию с частичной очисткой")
    drawPersistent();
    drawHeader();
    drawFooter();
    drawMenuItem(1, true);
    drawMenuItem(2, false);
    drawMenuItem(3, false);
    drawMenuItem(4, false);
}

void Display::changeMenuItem(int nextItem, int prevItem) {
    drawMenuItem(prevItem, false);
    drawMenuItem(nextItem, true);
}

void Display::drawMenuItem(int item, bool isSelected) {

    int x;
    int y;
    int w;
    int h;
    int color;
    char* name;

    if (isSelected)
        color = TFT_YELLOW;
    else
        color = TFT_DARKGREY;

    switch (item) {
        case 1: 
            x = constants.start; y = 60;
            w = 250; h = 100;
            name = "measure\0";
            break;
        case 2: 
            x = 275 + 20; y = 60;
            w = constants.end - x; h = 100;
            break;
        case 3: 
            x = constants.start; y = 180;
            w = 300; h = 100;
            name = "calibration\0";
            break;
        case 4: 
            x = 325 + 20; y = 180;
            w = constants.end - x; h = 100;
            break;
    }
    //tft.drawRoundRect(x, y, w, h, 15, color);
    tft.drawRect(x, y, w, h, color);
    tft.drawString(name, x + 10, y + 20, 2);
}

/* ------------------------------------------------------------------------------ *//* Measure */

void Display::fullDrawMeasure() {
    tft.fillScreen(TFT_BLACK);    //TODO("вынести в функцию с частичной очисткой")
    drawPersistent();
    drawHeader();
    drawFooter();
    for (int i = 1; i <= 30; i++) {
        drawMeasureCell(i, false);
        tft.drawNumber(i, getXCell(i) + 5, getYCell(i) + 10, 2);
    }
}

void Display::drawMeasureResult(int cell) {
    tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    tft.setTextPadding(tft.textWidth("000", 4));
    if (appContext.resultValues.state() == MeasureState::ERR)
        tft.drawString("err\0", getXCell(cell) + 5, getYCell(cell) + 30, 4);
    else
        tft.drawNumber(appContext.resultValues.value(cell), getXCell(cell) + 5, getYCell(cell) + 30, 4);
}

void Display::changeMeasureCell(int nextCell, int prevCell) {
    drawMeasureCell(prevCell, false);
    if (nextCell != 0)
        drawMeasureCell(nextCell, true);
}

void Display::drawMeasureCell(int cell, bool isSelected) {

    int color;
    
    if (isSelected)
        color = TFT_YELLOW;
    else
        color = TFT_DARKGREY;

    //tft.drawRoundRect(getXCell(cell), getYCell(cell), 54, 45, 4, color);
    tft.drawRect(getXCell(cell), getYCell(cell), 54, 45, color);
}

int Display::getXCell(int cell) {
    return constants.start + 56 * ((cell-1)%6);
}

int Display::getYCell(int cell) {
    return 49 + 47 * ((cell-1)/6);
}

void Display::changeMeasureSet(int set) {
  
}

void Display::changeMeasureItem(int item) {
  
}

/* ------------------------------------------------------------------------------ *//* Setting */

void Display::fullDrawSetting() {
    tft.fillScreen(TFT_BLACK);    //TODO("вынести в функцию с частичной очисткой")
    drawPersistent();
    drawHeader();
    drawFooter();

    tft.drawRect(constants.start, 60, constants.end - constants.start, 100, TFT_DARKGREY);
    
    tft.setTextColor(TFT_LIGHTGREY);
    tft.drawString("caliration", constants.start + 10, 80, 2);

    tft.drawString("channel 1:", constants.start + 10, 110, 4);
    tft.drawString("channel 2:", constants.start + 10, 140, 4);

    tft.drawString("current", 165, 80, 2);
    tft.setTextDatum(CR_DATUM);
    tft.drawString("measured", constants.end - 10, 80, 2);
    tft.setTextDatum(CL_DATUM);

    tft.setTextColor(TFT_WHITE);
    tft.drawNumber(356, 165, 110, 4);
    tft.drawNumber(268, 165, 140, 4);

    tft.setTextDatum(CR_DATUM);
    tft.setTextColor(TFT_SKYBLUE);
    tft.drawString("---", constants.end - 10, 110, 4);
    tft.drawString("---", constants.end - 10, 140, 4);
    
    tft.setTextDatum(CC_DATUM);
    tft.setTextColor(TFT_RED);
    tft.drawString("Cancel", xCntrClbrBtnCNCL, yCntrClbrBtns, 2);
    tft.setTextColor(TFT_GREENYELLOW);
    tft.drawString("Save", xCntrClbrBtnSAVE, yCntrClbrBtns, 2);
    
    tft.setTextDatum(CL_DATUM);

    
}

void Display::updateCalibration() {
    
}

void Display::changeCalibrationIten(int nextItem, int prevItem) {
    drawCalibrationItem(prevItem, false);
    drawCalibrationItem(nextItem, true);
}

void Display::drawCalibrationItem(int item, bool isSelected) {
    switch (item) {
        case 1: 
            tft.drawRect(xCntrClbrBtnCNCL-50, yCntrClbrBtns-15, 100, 30, isSelected ? TFT_RED : TFT_DARKGREY);
            break;
        case 2: 
            tft.drawRect(xCntrClbrBtnSAVE-50, yCntrClbrBtns-15, 100, 30, isSelected ? TFT_GREENYELLOW : TFT_DARKGREY);
            break;
    }
}

/* ------------------------------------------------------------------------------ *//* Persist */

void Display::drawHeader() {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextDatum(ML_DATUM);
    tft.drawString("K30", constants.start, 20, 2);
}

void Display::drawFooter() {
  
}

void Display::drawPersistent() {
    tft.drawLine(constants.start, 40, constants.end, 40, TFT_DARKGREY);
    tft.drawLine(constants.start, 290, constants.end, 290, TFT_DARKGREY);
}

//void Display::drawMain() {
//    int colon = 56;
//    int stroke = 47;
//    int backgroudColor = TFT_BLACK;
//    int textPadding = tft.textWidth("000", 4);
//    int lastPosX = -100;
//    int lastPosY = -100;
//    int item = 0;
//    for (int i = 0; i < 5; i++) {
//        for (int k = 0; k < 6; k++) {
//            int posx = startLine+20+colon*k;
//            int posy = 60+stroke*i;
//            if (item == 30) item = 1;
//            else item++;
//            int value = random(10, 300);
//            if (value >= 200) {
//                backgroudColor = TFT_RED;
//            } else {
//                backgroudColor = TFT_BLACK;
//            }
//
//            tft.fillRect(posx-27, posy-10, 54, 45, backgroudColor);
//            tft.setTextColor(TFT_LIGHTGREY, backgroudColor);
//            tft.setTextPadding(0);
//            tft.drawNumber(item, posx, posy, 2);
//            tft.setTextColor(TFT_WHITE, backgroudColor);
//            tft.setTextPadding(textPadding);
//            tft.drawNumber(value, posx, posy+22, 4);
//            tft.drawRect(lastPosX-27, lastPosY-10, 54, 45, TFT_BLACK);
//            tft.drawRect(posx-27, posy-10, 54, 45, TFT_YELLOW);
//            //delay(30);
//            lastPosX = posx;
//            lastPosY = posy;
//        }
//    }
//    tft.drawRect(lastPosX-27, lastPosY-10, 54, 45, TFT_BLACK);
//}
