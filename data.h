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
//    const char* resultAsStr(Mode type);
//    bool isSingle();
private:
    char* name_;
    int cells_[30];
//    void intToCharArray(const int n, char* str);
//    char ubevalAsStr_[8] = "be.0000";
//    Mode lastMeasureMode = Mode::NONE;
//    int countRepeatMeasureMode = 5;
    MeasureState currentState_ = MeasureState::EMPTY;
};

/*
class CalibrValues {
public:
    enum Type { CLBR_1, CLBR_2 };
    void setMeasureState(MeasureState state, ErrorType err = ErrorType::NONE);
    int value(Type type);
    void setValues(int clbr1, int clbr2);
    void saveValues();
    MeasureState measureState();
    const char* valueAsStr(Type type);
private:
    void intToCharArray(const int n, char* str);
    int clbr1_;
    int clbr2_;
    char clbr1AsStr_[8] = "calibr1";
    char clbr2AsStr_[8] = "calibr2";
    int savedClbr1_;
    int savedClbr2_;
    MeasureState calibrState_ = MeasureState::OK;
};
*/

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
