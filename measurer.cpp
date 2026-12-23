#include "measurer.h"
#include "Arduino.h"

void Measurer::init() {
    Serial.begin(9600);
}

void Measurer::update(Data& data) {
    if (!measureFinished_) {
        if (checkResult()) {
            if (err_ == ErrorType::NONE) {
                processResult(data);
                resultReady_ = true;
                if (currentCell_ == 30) {
                    appContext.resultValues.setState(MeasureState::READY);
                    measureFinished_ = true;
                } else {
                    currentCell_++;
                    sendPusk(currentCell_);
                }
            } else {
                appContext.resultValues.setState(MeasureState::ERR);
                resultReady_ = true;
                measureFinished_ = true;
            }
        }
    }
}

void Measurer::startMeasure() {
    if (appContext.resultValues.state() != MeasureState::EMPTY) return      //TODO("что делать в этом случае?")
    appContext.resultValues.setState(MeasureState::PROCESS);
    currentCell_ = 1;
    measureFinished_ = false;
    resultReady_ = false;
    /*currentMeasureId_ = random(1, 30000);*/
    sendPusk(currentCell_/*currentMeasureId_*/);
}



void Measurer::sendPusk(int cell/*int measureId*/) {    
    Packet packet;
    /*packet.measureId = measureId;*/
    packet.mode = appContext.currentMode;
    packet.cell = cell;
//    packet.clbr1 = data.calibrValues.value(CalibrValues::Type::CLBR_1);
//    packet.clbr2 = data.calibrValues.value(CalibrValues::Type::CLBR_2);
    packet.crc = calcCRC(packet);

    while(Serial.available()) Serial.read();   //clear buffer
    Serial.write(reinterpret_cast<uint8_t*>(&packet), sizeof(packet));
    
    timers.setTimer(Timers::Type::TIMER_1, 3000);
}

bool Measurer::checkResult() {
//-test
err_ == ErrorType::NONE;
return true;
//-
    if (timers.timeout(Timers::Type::TIMER_1)) {
        err_ = ErrorType::NO_ANSWER;
        return true;
    } else {
        err_ = listen();
        if (err_ == ErrorType::NONE) {                   //если ошибок нету
            if (inputPacket.error)                       //если измерителю пришел неправильный пакет
                err_ = ErrorType::WRONG_SEND;
            /*if (inputPacket.measureID != currentMeasureID_) 
                err_ = ErrorType::WRONG_ANSWER;*/
            return true;
        } else if (err_ == ErrorType::WRONG_ANSWER) {    //если пришел неправильный пакет
            return true;
        }
    }
    return false;
}


void Measurer::processResult(Data& data) {
    switch (appContext.currentMode) {
        case Mode::MEASURE:
            appContext.resultValues.setValue(currentCell_, inputPacket.result);
//-test
appContext.resultValues.setValue(currentCell_, random(100, 250));
//-
            break;
//        case Mode::MEASURE_CELL:
//            if (err == ErrorType::NONE) {
//                data.resultValues.setValue(data.currentMode, inputPacket.cell, inputPacket.result);
//                data.resultValues.setMeasureState(data.currentMode, MeasureState::OK);
//            } else {
//                data.resultValues.setMeasureState(data.currentMode, MeasureState::ERR, err);
//            }
//            measureFinished = true;
//            break;
//        case Mode::CALIBRATION:
//            if (err == ErrorType::NONE) {
//                data.calibrValues.setMeasureState(MeasureState::OK);
//                data.calibrValues.setValues(inputPacket.clbr1, inputPacket.clbr2);
//            } else {
//                data.calibrValues.setMeasureState(MeasureState::ERR, err);
//                data.timers.setTimer(Timers::Type::TIMER_2, 3000);
//            }
//            break;
    }
//    data.setProcessPercent(100);
}

ErrorType Measurer::listen() {
    while (Serial.available()) {
        uint8_t b = Serial.read();
        if(index_ == 0) {
            if (b != 0xAA) continue;
        }
        reinterpret_cast<uint8_t*>(&inputPacket)[index_++] = b;
        if(index_ == sizeof(Packet)) {
            index_ = 0;
            if(inputPacket.crc == calcCRC(inputPacket))
                return ErrorType::NONE;
            else 
                return ErrorType::WRONG_ANSWER;
        }
    }
    return ErrorType::NO_ANSWER;
}

uint8_t Measurer::calcCRC(const Packet& p) {
    const uint8_t* ptr = reinterpret_cast<const uint8_t*>(&p);
    uint8_t crc = 0;
    for (uint8_t i = 0; i < sizeof(Packet) - 1; i++) {
        crc ^= ptr[i];
    }
    return crc;
}

//void Measurer::sendingRequired() {
//    sendingRequest = true;
//}

bool Measurer::resultIsReady() {
    bool result = resultReady_;
    resultReady_ = false;
    return result;
}

bool Measurer::measureIsFinished() {
    return measureFinished_;
}
