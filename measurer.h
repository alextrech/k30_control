#pragma once
#include "stdint.h"
#include "data.h"

class Link;

class Measurer {
public:
    Measurer(const Link* link);
    void update(Data& data);
//    void sendingRequired();
    bool measureIsFinished();
private:
    const Link* link_;
//    int errorSendingCount = 0;
//    ErrorType err = ErrorType::NONE;
    bool measureFinished = true;
//    bool sendingRequest = false;
//    Packet inputPacket;
//    void sendPusk(Data& data);
//    bool waitResult(Data& data);
//    void processResult(Data& data);
//    ErrorType listen();
};
