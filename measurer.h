#pragma once
#include "stdint.h"
#include "data.h"

struct Packet {
    uint8_t start = 0xAA;
    bool error = false;
    /*int measureId = 0;*/
    Mode mode = Mode::NONE;
    int clbr1 = 0;
    int clbr2 = 0;
    int cell = 0;
    int result = 0;
    uint8_t crc;
};

class Measurer {
public:
    void init();
    void update(Data& data);
    void startMeasure();
//    void sendingRequired();
    bool measureIsFinished();
    bool resultIsReady();
private:
    int currentCell_ = 0;
//    int errorSendingCount = 0;
    ErrorType err_ = ErrorType::NONE;
    /*int currentMeasureId_ = 0;*/
    bool resultReady_ = false;
    bool measureFinished_ = true;
    bool sendingRequest = false;
    Packet inputPacket;
    void sendPusk(int cell/*int measureId*/);
    bool checkResult();
    void processResult(Data& data);
    ErrorType listen();
    uint8_t index_ = 0;
    uint8_t calcCRC(const Packet& p);
};
