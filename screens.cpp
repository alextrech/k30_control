#include "screens.h"
#include "display.h"
#include "data.h"

Screen::Screen(const Display& display, const Data& data) 
    : display_(display)
    , data_(data)
    , numItems_(-1)
    , currentItem_(-1) { 
    fullDraw();        
}
