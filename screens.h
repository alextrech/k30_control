#pragma once

class Screen {
public:
    Screen(const Display& display, const Data& data);
    //virtual ~Screen() = default;
    virtual void fullDraw() = 0;
    virtual void nextItem() = 0;
    virtual void prevItem() = 0;
    virtual void event() = 0;
protected: 
    int numItems_;
    int currentItem_;
    const Display display_;
    const Data& data_;
};

class MeasureScreen : public Screen {
public:
    MeasureScreen(const Display& display, const Data& data) 
        : Screen(display, data)
        , numItems_(3)
        , currentItem_(1) { }
    void fullDraw() override {
        display_.drawButton1(data_);
        display_.drawButton2(data_);
        display_.drawButton3(data_);
    }
    void nextItem() override {
          if (currentItem_ < numItems_) currentItem_++;
          //display_.update()
    }
    void prevItem() override {
         if (currentItem_ > 1) currentItem_--;  
         //display_.update()
    }
    void event() override {
        switch (currentItem_) {
          //
        }
    }
};

class showingScreen : public Screen {
  
};

class menuScreen : public Screen {
  
};
