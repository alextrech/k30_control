#pragma once

enum class Mode {
    NONE,
    MEASURE_ALL,
    MEASURE_CELL,
    CALIBRATION,
    SHOW_SAVED
};

enum class MeasureState { 
    OK, 
    ERR, 
    PROCESS 
};

enum class ErrorType { 
    NONE, 
    WRONG_SEND,
    WRONG_PACKET,
    NO_ANSWER
};

struct CellsPack {
//    CellsPack(string name) {
//      name = string
//    }
//    
//private:
    string name = "nonamed";
    int cellsResult[30] = 0;
};

class ResultValues {
public:
    void setMeasureState(Mode type, MeasureState state, ErrorType err = ErrorType::NONE);
    void setValue(Mode type, int cell, int value);
    MeasureState measureState(Mode type);
    int result(Mode type, int cell);
//    const char* resultAsStr(Mode type);
//    bool isSingle();
private:
//    void intToCharArray(const int n, char* str);
//    char ubevalAsStr_[8] = "be.0000";
    CellsPack allResult = CellsPack();
    MeasureState allState = MeasureState::OK;
//    Mode lastMeasureMode = Mode::NONE;
//    int countRepeatMeasureMode = 5;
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

object Timers {
public:
    enum Type { TIMER_1, TIMER_2, TIMER_3, TIMER_4, TIMER_5 };
    void setTimer(Type type, int time);
    void resetTimer(Type type);
    bool timeout(Type type);
    int lastTime(Type type);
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

object AppStateManager {
public:

private:
    int currentMeasureCell = 0;
    Mode currentMode = Mode::NONE;
};

struct Data {
//    Mode currentMode = Mode::NONE;
//    ResultValues resultValues = ResultValues();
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
