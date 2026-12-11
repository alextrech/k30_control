#define ADRMEM_CLBR1  10
#define ADRMEM_CLBR2  15
#define ADRMEM_IB     20
#define ADRMEM_IK     25

#include "input.h"
#include "measurer.h"
#include "ui.h"
#include "display.h"
#include "data.h"
#include <EEPROM.h>

Input input;
Measurer measurer;
UI ui;
Display display;
Data data;

void setup(void) {

//    int lastIbval;
//    int lastIkval;
//    int lastClbr1;
//    int lastClbr2;
//    EEPROM.get(ADRMEM_IB, lastIbval);
//    EEPROM.get(ADRMEM_IK, lastIkval);
//    EEPROM.get(ADRMEM_CLBR1, lastClbr1);
//    EEPROM.get(ADRMEM_CLBR2, lastClbr2);
//    data.amperageValues.setValue(AmperageValues::ChangeType::IB, lastIbval);
//    data.amperageValues.setValue(AmperageValues::ChangeType::IK, lastIkval);
//    data.calibrValues.setValues(lastClbr1, lastClbr2);
//    data.calibrValues.saveValues();
//    data.resultValues.setValue(Mode::MEASURE_UBE, 0);
//    data.resultValues.setValue(Mode::MEASURE_UKE, 0);
//    data.resultValues.setValue(Mode::CONTROL_IB, 0);
//    data.resultValues.setValue(Mode::CONTROL_IK, 0);


    input.init();
    display.init();
    measurer.init();
}

void loop(void) {
    
    if (measurer.measureIsFinished()) {
        input.update();
        ui.update(input, measurer, data);
    }

    measurer.update(data);

    if (data.processIsChanged()) ui.draw(display, data);
    if (ui.requestedRedrawing()) ui.draw(display, data);
    
//    if (data.requestedUpdateEeprom()) {     //разделить?
//        EEPROM.put(ADRMEM_IB, data.amperageValues.value(AmperageValues::ChangeType::IB));
//        EEPROM.put(ADRMEM_IK, data.amperageValues.value(AmperageValues::ChangeType::IK));
//        EEPROM.put(ADRMEM_CLBR1, data.calibrValues.value(CalibrValues::Type::CLBR_1));
//        EEPROM.put(ADRMEM_CLBR2, data.calibrValues.value(CalibrValues::Type::CLBR_2));
//    }
    
//    Serial.print("currentMode: ");
//    String cm;
//    
//    switch (data.currentMode) {
//    case Mode::NONE:
//        cm = "NONE";
//        break;
//    case Mode::MEASURE_UBE:
//        cm = "MEASURE_UBE";
//        break;
//    case Mode::MEASURE_UKE:
//        cm = "MEASURE_UKE";
//        break;
//    case Mode::SETTING_IB:
//        cm = "SETTING_IB";
//        break;
//    case Mode::SETTING_IK:
//        cm = "SETTING_IK";
//        break;
//    case Mode::AMP_CONTROL:
//        cm = "AMP_CONTROL";
//        break;
//    case Mode::CALIBRATION:
//        cm = "CALIBRATION";
//        break;
//    }
//    Serial.println(cm);
//    
//    Serial.print(String("Ib: ") + data.amperageValues.valueAsStr(Mode::SETTING_IB));
//    Serial.println(String("\tIk: ") + data.amperageValues.valueAsStr(Mode::SETTING_IK));
//    Serial.print(String("Ube: ") + data.resultValues.resultAsStr(Mode::MEASURE_UBE));
//    Serial.println(String("\tUke: ") + data.resultValues.resultAsStr(Mode::MEASURE_UKE));
}
