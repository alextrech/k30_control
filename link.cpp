#include "link.h"
#include "Arduino.h"

void Link::init() {
    Serial.begin(9600);
}

//void Link::update(Data& data) {
//    if (sendingRequest) {
//        sendingRequest = false;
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

void Link::sendPusk(Data& data) {
//    Packet packet;
//    packet.mode = data.currentMode;
////    packet.clbr1 = data.calibrValues.value(CalibrValues::Type::CLBR_1);
////    packet.clbr2 = data.calibrValues.value(CalibrValues::Type::CLBR_2);
//    packet.crc = calcCRC(packet);
//    
//    Serial.write(reinterpret_cast<uint8_t*>(&packet), sizeof(packet));
}

bool Link::waitResult(Data& data) {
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
//                err = ErrorType::NONE;
//                return true;
//            }
//        } else if (err == ErrorType::WRONG_PACKET) {    //если пришел неправильный пакет
//            err = ErrorType::WRONG_PACKET;
//            return true;
//        }
//    }
    return false;
}

ErrorType Link::listen() {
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
                return ErrorType::WRONG_PACKET;
        }
    }
    return ErrorType::NO_ANSWER;
}
