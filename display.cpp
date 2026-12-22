#include "display.h"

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

    if (isSelected)
        color = TFT_YELLOW;
    else
        color = TFT_DARKGREY;

    switch (item) {
        case 1: 
            x = constants.start; y = 60;
            w = 250; h = 100;
            break;
        case 2: 
            x = 275 + 20; y = 60;
            w = constants.end - x; h = 100;
            break;
        case 3: 
            x = constants.start; y = 180;
            w = 300; h = 100;
            break;
        case 4: 
            x = 325 + 20; y = 180;
            w = constants.end - x; h = 100;
            break;
    }
    tft.drawRoundRect(x, y, w, h, 15, color);
}

/* ------------------------------------------------------------------------------ *//* Measure */

void Display::fullDrawMeasure() {
    tft.fillScreen(TFT_BLACK);    //TODO("вынести в функцию с частичной очисткой")
    drawPersistent();
    drawHeader();
    drawFooter();
    for (int i = 1; i <= 30; i++) {
        drawMeasureCell(i, false);
    }
}

void Display::prepareForMeasure() {
    drawMeasureCell(1, true);
}

void Display::completeMeasure() {
    //set result cell 30
    drawMeasureCell(30, false);
}

void Display::drawMeasureResult(int cell) {
    //set result cell
    drawMeasureCell(cell, false);
    drawMeasureCell(cell + 1, true);
}

void Display::changeMeasureSet(int set) {
  
}

void Display::changeMeasureItem(int item) {
  
}

void Display::drawMeasureCell(int cell, bool isSelected) {

    int x = constants.start + 56 * ((cell-1)%6);
    int y = 49 + 47 * ((cell-1)/6);
    int color;
    
    if (isSelected)
        color = TFT_YELLOW;
    else
        color = TFT_DARKGREY;

    tft.drawRoundRect(x, y, 54, 45, 4, color);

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
