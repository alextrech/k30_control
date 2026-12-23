#pragma once
#include "data.h"

struct StringsContent {
    char* resultString() {
        if (appContext.resultValues.state() == MeasureState::ERR) {
            return "err\0";
        }
        return "  \0";
    }

  
} content;
