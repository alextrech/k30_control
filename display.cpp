#include "display.h"
#include "data.h"

Display::Display() {
    tft.init();
    tft.setRotation(1);                       // 480x320
    tft.fillScreen(TFT_BLACK);
}

void Display::init() {
  
}

void Display::drawMain(int selectedItem, const Data& data) {
    int colon = 56;
    int stroke = 47;
    int backgroudColor = TFT_BLACK;
    int textPadding = tft.textWidth("000", 4);
    int lastPosX = -100;
    int lastPosY = -100;
    int item = 0;
    for (int i = 0; i < 5; i++) {
        for (int k = 0; k < 6; k++) {
            int posx = startLine+20+colon*k;
            int posy = 60+stroke*i;
            if (item == 30) item = 1;
            else item++;
            int value = random(10, 300);
            if (value >= 200) {
                backgroudColor = TFT_RED;
            } else {
                backgroudColor = TFT_BLACK;
            }

            tft.fillRect(posx-27, posy-10, 54, 45, backgroudColor);
            tft.setTextColor(TFT_LIGHTGREY, backgroudColor);
            tft.setTextPadding(0);
            tft.drawNumber(item, posx, posy, 2);
            tft.setTextColor(TFT_WHITE, backgroudColor);
            tft.setTextPadding(textPadding);
            tft.drawNumber(value, posx, posy+22, 4);
            tft.drawRect(lastPosX-27, lastPosY-10, 54, 45, TFT_BLACK);
            tft.drawRect(posx-27, posy-10, 54, 45, TFT_YELLOW);
            //delay(30);
            lastPosX = posx;
            lastPosY = posy;
        }
    }
    tft.drawRect(lastPosX-27, lastPosY-10, 54, 45, TFT_BLACK);
}
