#pragma once

enum class Mode {
    NONE,
    MEASURE,
    MEASURE_CELL,
    CALIBRATION,
    SHOW_SAVED
};

enum class MeasureState { 
    READY, 
    EMPTY,
    ERR, 
    PROCESS
};

enum class ErrorType { 
    NONE, 
    WRONG_SEND,
    WRONG_ANSWER,
    NO_ANSWER
};

class ResultValues {
public:
    ResultValues(char* name);
    void setValue(int cell, int value);
    int value(int cell);
    int result(int cell);
    void prepareForNew();
    void setState(MeasureState state);
    MeasureState state();
private:
    char* name_;
    int cells_[30];
    MeasureState currentState_ = MeasureState::EMPTY;
};

class CalibrValues {
public:
    enum Type { CLBR_1, CLBR_2 };
    int savedValue(Type type);
    int tempValue(Type type);
    void setTempValues(int clbr1, int clbr2);
    void saveValues();
    void setState(MeasureState state);
    MeasureState state();
private:
    const int ADRMEM_CLBR1 = 10;
    const int ADRMEM_CLBR2 = 15;
    int savedClbr1_;
    int savedClbr2_;
    int tempClbr1_;
    int tempClbr2_;
    MeasureState savedState_ = MeasureState::EMPTY;
    MeasureState tempState_ = MeasureState::EMPTY;
};

class Timers {
public:
    enum Type { TIMER_1, TIMER_2, TIMER_3, TIMER_4, TIMER_5 };
    void setTimer(Type type, int time);
    void resetTimer(Type type);
    bool timeout(Type type);
    int timeLeft(Type type);
    int timeTimer(Type type);
private:
    bool isCheckedTimeoutTimer(Type type);
    void setCheckedTimeoutTimer(Type type, bool isChecked);
    int timeTimer1_ = 0;
    int timeTimer2_ = 0;
    int timeTimer3_ = 0;
    int timeTimer4_ = 0;
    int timeTimer5_ = 0;
    unsigned int startTimer1_ = 0;
    unsigned int startTimer2_ = 0;
    unsigned int startTimer3_ = 0;
    unsigned int startTimer4_ = 0;
    unsigned int startTimer5_ = 0;
    bool checkedTimeoutTimer1_ = false;
    bool checkedTimeoutTimer2_ = false;
    bool checkedTimeoutTimer3_ = false;
    bool checkedTimeoutTimer4_ = false;
    bool checkedTimeoutTimer5_ = false;
};

extern Timers timers;

class AppContext {
public:
    Mode currentMode = Mode::NONE;
    ResultValues resultValues = ResultValues("Current");
    CalibrValues calibrValues = CalibrValues();
};

extern AppContext appContext;

struct Data {
//    Mode currentMode = Mode::NONE;
    
//    CalibrValues calibrValues = CalibrValues();
//    Timers timers = Timers();

//    bool requestedUpdateEeprom();
//    void updatingEepromRequired();
//    void setProcessPercent(int percent);
//    int processPercent();
//    bool processIsChanged();
//    bool blink = false;
private:
//    bool updateEepromRequest = false;
//    int processPercent_ = 100;
//    bool processChanged_ = false;
};
