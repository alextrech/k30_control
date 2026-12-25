#include "screens.h"
#include "display.h"
#include "data.h"

/* ------------------------------------------------------------------------------ *//* Menu */

MenuScreen::MenuScreen(const Display* display) 
    : Screen(display) { 
      
}
    
void MenuScreen::fullDraw() {
    display_->fullDrawMenu();
    numItems_ = 4;
    currentItem_ = 1;
    prevItem_ = 1;
    nextScreen_ = 0;
    isDirty_ = false;
}

void MenuScreen::update() {
    display_->changeMenuItem(currentItem_, prevItem_);
    isDirty_ = false;
}

void MenuScreen::nextItem() {
    prevItem_ = currentItem_;
    if (currentItem_ < numItems_) currentItem_++;
    isDirty_ = true;
}

void MenuScreen::prevItem() {
    prevItem_ = currentItem_;
    if (currentItem_ > 1) currentItem_--;
    isDirty_ = true;
}

void MenuScreen::event() {
    nextScreen_ = currentItem_;
    isDirty_ = true;
}

/* ------------------------------------------------------------------------------ *//* Measure */

MeasureScreen::MeasureScreen(const Display* display) 
    : Screen(display) { 
      
}

void MeasureScreen::fullDraw() {
    display_->fullDrawMeasure();
    numItems_ = 3;
    currentItem_ = 0;
    prevItem_ = 0;
    nextScreen_ = 0;
    currentSet_ = 0;
    currentCell_ = 30;
    nextCell_ = 0;
    isDirty_ = false;
}

void MeasureScreen::update() {
    if (appContext.currentMode == Mode::MEASURE) {
        if (nextCell_ == 1) 
            display_->changeMeasureCell(nextCell_, currentCell_);
        else {
            display_->drawMeasureResult(currentCell_);
            if (appContext.resultValues.state() != MeasureState::ERR) {
                display_->changeMeasureCell(nextCell_, currentCell_);
            }
        }
        Serial.print("changeMeasureCell");
        Serial.print("cur: " + (String)currentCell_);
        Serial.println(" next: " + (String)nextCell_);
    } else if (currentItem_ == 1) {
        display_->changeMeasureSet(currentSet_);
    } else {
        display_->changeMeasureItem(currentItem_);
    }
    isDirty_ = false;
}

void MeasureScreen::nextItem() {
    if (appContext.currentMode == Mode::MEASURE) {
        currentCell_ = nextCell_;
        if (nextCell_ < 30) nextCell_++;    //
        else {
            nextCell_ = 0;
            currentCell_ = 30;
        }

        Serial.print("nextItem");
        Serial.print("cur: " + (String)currentCell_);
        Serial.println(" next: " + (String)nextCell_);
    } else if (currentItem_ == 1) {
        if (currentSet_ < 20) currentSet_++;
    } else {
        if (currentItem_ < numItems_) currentItem_++;
    }
    isDirty_ = true;
}

void MeasureScreen::prevItem() {
    if (appContext.currentMode == Mode::MEASURE) {
        
    } else if (currentItem_ == 1) {
        if (currentSet_ > 1) currentSet_--;
    } else {
        if (currentItem_ > 1) currentItem_--;
    }
    isDirty_ = true;
}

void MeasureScreen::event() {
    if (appContext.currentMode == Mode::MEASURE) {
        nextCell_ = 1;

        Serial.print("event");
        Serial.print("cur: " + (String)currentCell_);
        Serial.println(" next: " + (String)nextCell_);
    } else if (currentItem_ == 1) {
        return;
    } else {
        return;/*проверка item -ов*/
    }
    isDirty_ = true;
}

/* ------------------------------------------------------------------------------ *//* Showing */

ShowingScreen::ShowingScreen(const Display* display) 
    : Screen(display) { 
      
}

void ShowingScreen::fullDraw() {

}

void ShowingScreen::update() {
  
}

void ShowingScreen::nextItem() {
  
}

void ShowingScreen::prevItem() {
  
}

void ShowingScreen::event() {
    
}


/* ------------------------------------------------------------------------------ *//* Setting */


SettingScreen::SettingScreen(const Display* display) 
    : Screen(display) { 
      
}

void SettingScreen::fullDraw() {
    display_->fullDrawSetting();
    numItems_ = 2;
    currentItem_ = 2;
    prevItem_ = 2;
    isDirty_ = false;
}

void SettingScreen::update() {
    if (appContext.currentMode == Mode::CALIBRATION) {
        display_->updateCalibration();
    } else display_->changeCalibrationItem(currentItem_, prevItem_);
    isDirty_ = false;
}

void SettingScreen::nextItem() {
    prevItem_ = currentItem_;
    if (currentItem_ < numItems_) currentItem_++;
    isDirty_ = true;
}

void SettingScreen::prevItem() {
    prevItem_ = currentItem_;
    if (currentItem_ > 1) currentItem_--;
    isDirty_ = true;
}

void SettingScreen::event() {
    if (appContext.currentMode == Mode::NONE) {
        switch (currentItem_) {
            case 1: 
        }
    }
}
