#pragma once

class Display;

class Screen {
public:
    Screen(const Display* display)
        : display_(display)
        , numItems_(-1)
        , currentItem_(-1) 
        , prevItem_(-1) 
        , isDirty_(false)
        , nextScreen_(0) {   
    }
    //virtual ~Screen() = default;
    virtual void fullDraw() = 0;
    virtual void update();
    virtual void nextItem() = 0;
    virtual void prevItem() = 0;
    virtual void event() = 0;
    bool isDirty() { return isDirty_; }
    int nextScreen() { return nextScreen_; }
protected: 
    int numItems_;
    int currentItem_;
    int prevItem_;
    bool isDirty_;
    int nextScreen_;
    const Display* display_;
};

/* ------------------------------------------------------------------------------ *//* Menu */

class MenuScreen : public Screen {
public:
    MenuScreen(const Display* display);
    void fullDraw() override;
    void update() override;
    void nextItem() override;
    void prevItem() override;
    void event() override;
};

/* ------------------------------------------------------------------------------ *//* Measure */

class MeasureScreen : public Screen {
public:
    MeasureScreen(const Display* display);
    void fullDraw() override;
    void update() override;
    void nextItem() override;
    void prevItem() override;
    void event() override;
private: 
    int currentSet_;
    int currentCell_;
    int nextCell_;
};

/* ------------------------------------------------------------------------------ *//* Showing */

class ShowingScreen : public Screen {
public:
    ShowingScreen(const Display* display);
    void fullDraw() override;
    void update() override;
    void nextItem() override;
    void prevItem() override;
    void event() override;
};

/* ------------------------------------------------------------------------------ *//* Setting */

class SettingScreen : public Screen {
public:
    SettingScreen(const Display* display);
    void fullDraw() override;
    void update() override;
    void nextItem() override;
    void prevItem() override;
    void event() override;
};
