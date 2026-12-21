#define ADRMEM_CLBR1  10
#define ADRMEM_CLBR2  15

#include <EEPROM.h>
#include "data.h"
#include "input.h"
#include "measurer.h"
#include "display.h"
#include "screens.h"
#include "screenManager.h"

Data data;
Link link;
Measurer measurer;
Input input;
Display display;

MenuScreen    menuScreen    = MenuScreen(&display);
MeasureScreen measureScreen = MeasureScreen(&display);
ShowingScreen showingScreen = ShowingScreen(&display);
SettingScreen settingScreen = SettingScreen(&display);


Screen* screens[] = {&menuScreen, &measureScreen, &settingScreen, &showingScreen};
ScreenManager screenManager(screens);

void setup(void) {

//    int lastClbr1;
//    int lastClbr2;
//    EEPROM.get(ADRMEM_CLBR1, lastClbr1);
//    EEPROM.get(ADRMEM_CLBR2, lastClbr2);
//    data.calibrValues.setValues(lastClbr1, lastClbr2);
//    data.calibrValues.saveValues();
    link.init();
    measurer.init();
    display.init();
    screenManager.init();

    appContext.resultValues.prepareForNew();
}

void loop(void) {
    if (measurer.measureIsFinished()) {
        input.update();
    }

    screenManager.update(input, measurer, data);
    measurer.update(data);
    
//    if (data.requestedUpdateEeprom()) {     //разделить?
//        EEPROM.put(ADRMEM_IB, data.amperageValues.value(AmperageValues::ChangeType::IB));
//        EEPROM.put(ADRMEM_IK, data.amperageValues.value(AmperageValues::ChangeType::IK));
//        EEPROM.put(ADRMEM_CLBR1, data.calibrValues.value(CalibrValues::Type::CLBR_1));
//        EEPROM.put(ADRMEM_CLBR2, data.calibrValues.value(CalibrValues::Type::CLBR_2));
//    }
}
