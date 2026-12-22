#include "data.h"
#include "Arduino.h"

Timers timers;
AppContext appContext;

/*
void ResultValues::setMeasureState(Mode type, MeasureState state, ErrorType err = ErrorType::NONE) {
//    char* targetStr;
    switch (type) {
        case Mode::MEASURE_ALL: 
//            targetStr = ubevalAsStr_; 
            allState = state; 
            break;
//        case Mode::MEASURE_UKE: targetStr = ukevalAsStr_; ukeState_ = state; break;
//        case Mode::CONTROL_IB:  targetStr = ibvalAsStr_;  ibState_ = state; countRepeatMeasureMode = 0; break;
//        case Mode::CONTROL_IK:  targetStr = ikvalAsStr_;  ikState_ = state; countRepeatMeasureMode = 0; break;
    }
  
    switch (state) {
        case MeasureState::OK:
//            setValue(type, 0);
            break;
        case MeasureState::ERR:
//            targetStr[0] = 'e';
//            targetStr[1] = 'r';
//            targetStr[2] = 'r';
//            targetStr[3] = 'o';
//            targetStr[4] = 'r';
//            targetStr[5] = ' ';
//            targetStr[6] = '0' + (int)err;
//            targetStr[7] = '\0';
            break;
        case MeasureState::PROCESS:
//            targetStr[0] = 'p';
//            targetStr[1] = 'r';
//            targetStr[2] = 'o';
//            targetStr[3] = 'c';
//            targetStr[4] = 'e';
//            targetStr[5] = 's';
//            targetStr[6] = 's';
//            targetStr[7] = '\0';
//            if (type == Mode::MEASURE_UBE || type == Mode::MEASURE_UKE) {
//                if (type == lastMeasureMode || lastMeasureMode == Mode::NONE) {
//                    countRepeatMeasureMode++;
//                    lastMeasureMode = type;
//                } else {
//                    countRepeatMeasureMode = 0;
//                    lastMeasureMode = type;
//                }
//            }
            break;
    }
}

void ResultValues::setValue(Mode type, int value) {
    if (value > 999) value = 999;

    switch (type) {
        case Mode::MEASURE_ALL: intToCharArray(value, ubevalAsStr_); break;
//        case Mode::MEASURE_UKE: intToCharArray(value, ukevalAsStr_); break;
//        case Mode::CONTROL_IB:  intToCharArray(value, ibvalAsStr_); break;
//        case Mode::CONTROL_IK:  intToCharArray(value, ikvalAsStr_); break;
    }
}

MeasureState ResultValues::measureState(Mode type) {
    switch (type) {
        case Mode::NONE:        return MeasureState::OK;
        case Mode::MEASURE_All: return allState;
//        case Mode::MEASURE_UKE: return ukeState_;
//        case Mode::CONTROL_IB:  return ibState_;
//        case Mode::CONTROL_IK:  return ikState_;
    }
}

int ResultValues::result(Mode type, int cell) {
    switch (type) {
        case Mode::NONE:        return 0;
        case Mode::MEASURE_All: return measureAllResult[cell-1];
//        case Mode::MEASURE_UKE: return ukevalAsStr_;
//        case Mode::CONTROL_IB:  return ibvalAsStr_;
//        case Mode::CONTROL_IK:  return ikvalAsStr_;
    }
}

//const char* ResultValues::resultAsStr(Mode type) {
//    switch (type) {
//        case Mode::NONE:        return " 0.000";
//        case Mode::MEASURE_UBE: return ubevalAsStr_;
//        case Mode::MEASURE_UKE: return ukevalAsStr_;
//        case Mode::CONTROL_IB:  return ibvalAsStr_;
//        case Mode::CONTROL_IK:  return ikvalAsStr_;
//    }
//}

//void ResultValues::intToCharArray(const int n, char* str) {
//    int val = n;
//    if (val < 0) {
//        val = -val;
//        str[0] = '-';
//    } else
//        str[0] = ' ';
//    
//    str[1] = '0' + (val / 1000);
//    str[2] = '.' ;
//    str[3] = '0' + ((val / 100) % 10);
//    str[4] = '0' + ((val / 10) % 10);
//    str[5] = '0' + (val % 10);
//    str[6] = ' ';
//    str[7] = '\0';
//}
//
//bool ResultValues::isSingle() {
//    return countRepeatMeasureMode >= 5;
//}

*/

ResultValues::ResultValues(char* name) {
    name_ = name;
    prepareForNew();
}

void ResultValues::setValue(int cell, int value) {
    if (cell >= 1 && cell <= 30) {
        int result = value;
        if (value < 500) result = -500;
        if (value > 500) result = 500;
        cells_[cell] = result;
    }
}

int ResultValues::value(int cell) {
    if (cell >= 1 && cell <= 30) {
        return cells_[cell];
    } else return -888;
}

void ResultValues::prepareForNew() {
    for (int i = 0; i < 30; i++) {
        cells_[i] = 0;
    }
    currentState_ = MeasureState::EMPTY;
}

void ResultValues::setState(MeasureState state) {
    currentState_ = state;
}

MeasureState ResultValues::state() {
    return currentState_;
}


/*
void CalibrValues::setMeasureState(MeasureState state, ErrorType err = ErrorType::NONE) {
    
    calibrState_ = state;
    
    switch (state) {
        case MeasureState::OK:
            setValues(savedClbr1_, savedClbr2_);
            break;
        case MeasureState::ERR:
            clbr1AsStr_[0] = 'e';               clbr2AsStr_[0] = 'e';
            clbr1AsStr_[1] = 'r';               clbr2AsStr_[1] = 'r';
            clbr1AsStr_[2] = 'r';               clbr2AsStr_[2] = 'r';
            clbr1AsStr_[3] = 'o';               clbr2AsStr_[3] = 'o';
            clbr1AsStr_[4] = 'r';               clbr2AsStr_[4] = 'r';
            clbr1AsStr_[5] = ' ';               clbr2AsStr_[5] = ' ';
            clbr1AsStr_[6] = '0' + (int)err;    clbr2AsStr_[6] = '0' + (int)err;
            clbr1AsStr_[7] = '\0';              clbr2AsStr_[7] = '\0';
          break;
        case MeasureState::PROCESS:
            clbr1AsStr_[0] = 'p';               clbr2AsStr_[0] = 'p';
            clbr1AsStr_[1] = 'r';               clbr2AsStr_[1] = 'r';
            clbr1AsStr_[2] = 'o';               clbr2AsStr_[2] = 'o';
            clbr1AsStr_[3] = 'c';               clbr2AsStr_[3] = 'c';
            clbr1AsStr_[4] = 'e';               clbr2AsStr_[4] = 'e';
            clbr1AsStr_[5] = 's';               clbr2AsStr_[5] = 's';
            clbr1AsStr_[6] = 's';               clbr2AsStr_[6] = 's';
            clbr1AsStr_[7] = '\0';              clbr2AsStr_[7] = '\0';
          break;
    }
}

int CalibrValues::value(Type type) {
    if (type == Type::CLBR_1) return clbr1_;
    else                      return clbr2_;
}

void CalibrValues::setValues(int clbr1, int clbr2) {
    if (clbr1 > 9999) clbr1 = 9999;
    else if (clbr1 < 0) clbr1 = 0;
    
    if (clbr2 > 9999) clbr2 = 9999;
    else if (clbr2 < 0) clbr2 = 0;
    
    clbr1_ = clbr1;
    clbr2_ = clbr2;
    intToCharArray(clbr1_, clbr1AsStr_);
    intToCharArray(clbr2_, clbr2AsStr_);
}

void CalibrValues::saveValues() {
    savedClbr1_ = clbr1_;
    savedClbr2_ = clbr2_;
}

MeasureState CalibrValues::measureState() {
    return calibrState_;
}

const char* CalibrValues::valueAsStr(Type type) {
    if (type == Type::CLBR_1) return clbr1AsStr_;
    else                      return clbr2AsStr_;
}

void CalibrValues::intToCharArray(const int n, char* str) {
    str[0] = '0';
    str[1] = '0';
    str[2] = '0' + (n / 1000);
    str[3] = '0' + ((n / 100) % 10);
    str[4] = '0' + ((n / 10) % 10);
    str[5] = '0' + (n % 10);
    str[6] = '\0';
    
    for (int i = 0; i < 6; i++) {
        if (str[i] == '0' && i != 5) str[i] = ' ';
        else break;
    }
}
*/


void Timers::setTimer(Type type, int time) {
    switch (type) {
        case Type::TIMER_1: timeTimer1_ = time; startTimer1_ = millis(); break;
        case Type::TIMER_2: timeTimer2_ = time; startTimer2_ = millis(); break;
        case Type::TIMER_3: timeTimer3_ = time; startTimer3_ = millis(); break;
        case Type::TIMER_4: timeTimer4_ = time; startTimer4_ = millis(); break;
        case Type::TIMER_5: timeTimer5_ = time; startTimer5_ = millis(); break;
    }
    setCheckedTimeoutTimer(type, false);
}

void Timers::resetTimer(Type type) {
    setTimer(type, timeTimer(type));
}

bool Timers::timeout(Type type) {
    if (isCheckedTimeoutTimer(type)) return false;
    if (timeLeft(type) > timeTimer(type)) {
        setCheckedTimeoutTimer(type, true);
        return true;
    }
    return false;
}

int Timers::timeLeft(Type type) {
    switch (type) {
        case Type::TIMER_1: return (millis() - startTimer1_);
        case Type::TIMER_2: return (millis() - startTimer2_);
        case Type::TIMER_3: return (millis() - startTimer3_);
        case Type::TIMER_4: return (millis() - startTimer4_);
        case Type::TIMER_5: return (millis() - startTimer5_);
    }
}

int Timers::timeTimer(Type type) {
    switch (type) {
        case Type::TIMER_1: return timeTimer1_;
        case Type::TIMER_2: return timeTimer2_;
        case Type::TIMER_3: return timeTimer3_;
        case Type::TIMER_4: return timeTimer4_;
        case Type::TIMER_5: return timeTimer5_;
    }
}

bool Timers::isCheckedTimeoutTimer(Type type) {
    switch (type) {
        case Type::TIMER_1: return checkedTimeoutTimer1_;
        case Type::TIMER_2: return checkedTimeoutTimer2_;
        case Type::TIMER_3: return checkedTimeoutTimer3_;
        case Type::TIMER_4: return checkedTimeoutTimer4_;
        case Type::TIMER_5: return checkedTimeoutTimer5_;
    }
}
void Timers::setCheckedTimeoutTimer(Type type, bool isChecked) {
    switch (type) {
        case Type::TIMER_1: checkedTimeoutTimer1_ = isChecked; break;
        case Type::TIMER_2: checkedTimeoutTimer2_ = isChecked; break;
        case Type::TIMER_3: checkedTimeoutTimer3_ = isChecked; break;
        case Type::TIMER_4: checkedTimeoutTimer4_ = isChecked; break;
        case Type::TIMER_5: checkedTimeoutTimer5_ = isChecked; break;
    }
}



//void Data::updatingEepromRequired() {
//    updateEepromRequest = true;
//}
//
//bool Data::requestedUpdateEeprom() {
//    bool result = updateEepromRequest;
//    updateEepromRequest = false;
//    return result;
//}

//void Data::setProcessPercent(int percent) {
//    processPercent_ = percent;
//    processChanged_ = true;
//}
//
//int Data::processPercent() {
//    return processPercent_;
//}

//bool Data::processIsChanged() {
//    bool t = processChanged_;
//    processChanged_ = false;
//    return t;
//}
