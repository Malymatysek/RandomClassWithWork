/*
 * ST_1004_0_A.h
 *
 *  Created on: 18 lip 2019
 *      Author: Matys
 */

#ifndef PLATFORM_APP_ST_1004_0_A_PCB_ST_1004_0_A_H_
#define PLATFORM_APP_ST_1004_0_A_PCB_ST_1004_0_A_H_

#include "SimpleDelays/SimpleDelays.h"
#include "TouchSensorController/TouchSensorController.h"
#include "TouchSensorController/touchables/TouchButtonManager.h"
#include "TouchSensorController/utils/TSCGroup.h"
#include "lib/LiquidCrystalDisplay/LiquidCrystalDisplay.h"
#include "lib/PowerController/IPowerManager.h"
#include "lib/utilitiesL0/Watchdog.h"
#include "tf/Platform.h"
#include "tf/pcb/PCB.h"
#include "tf/platform/L0/ADC.h"
#include "tf/platform/L0/ADCChannel.h"
#include "tf/platform/L0/ADCInterrupter.h"
#include "tf/platform/L0/CRC.h"
#include "tf/platform/L0/DeviceID.h"
#include "tf/platform/L0/I2C.h"
#include "tf/platform/L0/I2CInterrupter.h"
#include "tf/platform/L0/InternalEEPROM.h"
#include "tf/platform/L0/IrqPin.h"
#include "tf/platform/L0/Pin.h"
#include "tf/platform/L0/SPI.h"
#include "tf/platform/L0/SysTickInterrupter.h"
#include "tf/platform/L0/System.h"
#include "tf/tierx/Timer.h"
#include "tf/tierx/dim.h"
#include "tf/tierx/ignore.h"

#include <string.h>

#include "../../../../lib/tf/platform/L0/RTC.h"
#include "../../ST-1003_2_1_H/config/hal.h"
using namespace TF;

class ST_1004_2_B : public PCB
{
    friend class PCB;

public:
    void             init() override;
    ASystem*         getSystem() override;
    Tick*            getTick() override;
    ISPI*            getSPI(const char* id) override;
    II2C*            getI2C(const char* id) override;
    IBoolValue*      getPin(const char* id) override;
    AExternalMemory* getEEPROM(const char* id) override;
    IADCChannel*     getADC(const char* id) override;
    AExternalMemory* getExternalMemory(const char* id) override;
    IRTC*            getRTC(const char* id) override;
    IDelay*          getDelay(const char* id) override;
    ICRC*            getCRC(const char* id) override;
    void             update() override;
    bool             addSystickDelegate(ISysTickInterrupter* del) override;
    Object*          getObject(const char* id) override;
    virtual ~ST_1004_2_B(){};

public: /* IRQ HANDLERS */
    void               irq(IRQn_Type type);
    static ST_1004_2_B instance;

    ST_1004_2_B();
private:
    System         system;
    Tick           tick;
    SimpleDelays   delays;
    InternalEEPROM eeprom;
    CRC_SUM        crc;
    Watchdog       watchdog;
    DeviceID       deviceID;
    RTC_CLOCK 	   rtc;

    LiquidCrystalDisplay lcd;

    IrqPin backSwitch;

    SPI spi;
    Pin spiSck;
    Pin spiMosi;
    Pin spiMiso;

    I2C i2c;
    Pin i2cSda;
    Pin i2cScl;

    Pin    rfmCs;
    Pin    rfmSdn;
    IrqPin rfmIrq;

    Pin                   roomSensorInput;
    Pin                   roomSensorSupply;
    ADCChannel            roomSensorChannel;
    Pin                   floorSensorInput;
    Pin                   floorSensorSupply;
    ADCChannel            floorSensorChannel;
    ADCChannel            batterySensorChannel;
    ADConverter           adc;
    TSCGroup              touchPads[2];
    TouchSensorController tsc;

//    static constexpr TouchButton::Config buttonConfigDefault{ 100, 1000, 40, 30, 10 };
    static constexpr TouchButton::Config lpButtonConfig{ 100, 1000, 20, 15, 10 };

    TouchButtonManagerExtended<4, 2>     tbm;
    TouchButtonManager<2> lpTbm;

    TF::AverageFilter filter[2];
    int32_t           samplesArr1[4];
    int32_t           samplesArr2[4];
    TouchButton       touchLowPower[2];
    static void powerChangeDelegate(IPowerManager::MODE enterMode, bool firstTime);
    void pinOff();
};

#endif /* PLATFORM_APP_ST_1004_0_A_PCB_ST_1004_0_A_H_ */
