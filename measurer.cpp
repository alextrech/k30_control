#include "measurer.h"
#include "Arduino.h"

Measurer::Measurer() { 
    Serial.begin(9600);
}

//void Measurer::update(Data& data) {
//    if (sendingRequest) {
//	      sendingRequest = false;
//        while(Serial.available()) Serial.read();   //clear buffer
//        sendPusk(data);
//        errorSendingCount = 0;
//        measureFinished = false;
//        Timers.setTimer(Timers::Type::TIMER_1, 3000);
//        data.setProcessPercent(20);
//    }
//
//    if (!measureFinished) {
//        //int percent = 20 + (data.timers.lastTime(Timers::Type::TIMER_1)) / (data.timers.timeTimer(Timers::Type::TIMER_1)/70);
//        //data.setProcessPercent(percent);
//        if (waitResult(data)) {
//            processResult(data);
//        }
//    }
//}
//
//void Measurer::sendPusk(Data& data) {
//    Packet packet;
//    packet.mode = data.currentMode;
////    packet.clbr1 = data.calibrValues.value(CalibrValues::Type::CLBR_1);
////    packet.clbr2 = data.calibrValues.value(CalibrValues::Type::CLBR_2);
////    packet.u_ib = data.amperageValues.value(AmperageValues::ChangeType::IB);
////    packet.u_ik = data.amperageValues.value(AmperageValues::ChangeType::IK);
//    packet.crc = calcCRC(packet);
//    
//    Serial.write(reinterpret_cast<uint8_t*>(&packet), sizeof(packet));
//}
//
//bool Measurer::waitResult(Data& data) {
//    if (Timers.timeout(Timers::Type::TIMER_1)) {
//        err = ErrorType::NO_ANSWER;
//        return true;
//    } else {
//        err = listen();
//        if (err == ErrorType::NONE) {                   //если ошибок нету
//            if(inputPacket.error) {                       //если измерителю пришел неправильный пакет
//                if (errorSendingCount < 3) {
//                    errorSendingCount++;
//                    sendingRequired();
//                } else {                                    //если отправляли уже 3 раза
//                    err = ErrorType::WRONG_SEND;
//                    return true;
//                }
//            } else {
//                if (inputPacket.mode != data.currentMode)
//                    err = ErrorType::WRONG_PACKET;
//                else
//                    err = ErrorType::NONE;
//                return true;
//            }
//        } else if (err == ErrorType::WRONG_PACKET) {    //если пришел неправильный пакет
//            err = ErrorType::WRONG_PACKET;
//            return true;
//        }
//    }
//    return false;
//}
//
//void Measurer::processResult(Data& data) {
//    switch (data.currentMode) {
//        case Mode::MEASURE_ALL:
//            if (err == ErrorType::NONE) {
//                data.resultValues.setValue(data.currentMode, inputPacket.cell, inputPacket.result);
//                if (inputPacket.cell >= 30) {
//                    data.resultValues.setMeasureState(data.currentMode, MeasureState::OK);
//                    measureFinished = true;
//                }
//            } else {
//                data.resultValues.setMeasureState(data.currentMode, MeasureState::ERR, err);
//                measureFinished = true;
//            }
//            break;
//        case Mode::MEASURE_CELL:
//            if (err == ErrorType::NONE) {
//                data.resultValues.setValue(data.currentMode, inputPacket.cell, inputPacket.result);
//                data.resultValues.setMeasureState(data.currentMode, MeasureState::OK);
//            } else {
//                data.resultValues.setMeasureState(data.currentMode, MeasureState::ERR, err);
//            }
//            measureFinished = true;
//            break;
////        case Mode::CALIBRATION:
////            if (err == ErrorType::NONE) {
////                data.calibrValues.setMeasureState(MeasureState::OK);
////                data.calibrValues.setValues(inputPacket.clbr1, inputPacket.clbr2);
////            } else {
////                data.calibrValues.setMeasureState(MeasureState::ERR, err);
////                data.timers.setTimer(Timers::Type::TIMER_2, 3000);
////            }
////            break;
//    }
////    data.setProcessPercent(100);
//}
//
//ErrorType Measurer::listen() {
//    while (Serial.available()) {
//        uint8_t b = Serial.read();
//        if(index_ == 0) {
//            if (b != 0xAA) continue;
//        }
//        reinterpret_cast<uint8_t*>(&inputPacket)[index_++] = b;
//        if(index_ == sizeof(Packet)) {
//            index_ = 0;
//            if(inputPacket.crc == calcCRC(inputPacket))
//                return ErrorType::NONE;
//            else 
//                return ErrorType::WRONG_PACKET;
//        }
//    }
//    return ErrorType::NO_ANSWER;
//}
//
//uint8_t Measurer::calcCRC(const Packet& p) {
//    const uint8_t* ptr = reinterpret_cast<const uint8_t*>(&p);
//    uint8_t crc = 0;
//    for (uint8_t i = 0; i < sizeof(Packet) - 1; i++) {
//        crc ^= ptr[i];
//    }
//    return crc;
//}
//
//void Measurer::sendingRequired() {
//    sendingRequest = true;
//}
//
//bool Measurer::measureIsFinished() {
//    return measureFinished;
//}
