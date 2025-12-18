/*
 * Device.h
 *
 *  Created on: 22 lip 2021
 *      Author: Matys
 */

#ifndef APP_CONTROLLERS_DEVICE_H_
#define APP_CONTROLLERS_DEVICE_H_

#include "NTCSensor/NTCSensor.h"
#include "ENS210/ENS210Sensor.h"
#include "tf/interfaces/IUpdatable.h"
#include "ENS210/ENSHumidityWrapper.h"
#include "ENS210/ENSTemperatureWrapper.h"
#include "IDeviceData.h"
#include "lib/PowerController/IPowerControllable.h"

class Device : public TF::IUpdatable, public IDeviceData
{
    public:
        static constexpr uint8_t HUMIDITY_BROKEN_VALUE = 0xff;
        static constexpr uint8_t BATTERY_BROKEN_VALUE  = 0xff;
    public:
        Device();

        void init();
        void update() override;
        void reset();
        enum class SENSOR_TYPE
        {
            NTC,
            ENS210,
        };
    private:
        NTCSensor ntcFloorSensor;
        ENS210Sensor*         ens210        = nullptr;
        ENSTemperatureWrapper*ensWrapper    = nullptr;
        ENSHumidityWrapper*   ensHumWrapper = nullptr;
        NTCSensor*            ntcSensor     = nullptr;
        TF::ISensor*          roomSensor    = nullptr;
        TF::ISensor*          humiditySensor= nullptr;
        bool ens = false;
        SENSOR_TYPE _sensorType = SENSOR_TYPE::NTC;
    public:
        TF::ISensor* getRoomSensor();
        SENSOR_TYPE getSensorType() const { return _sensorType;}

        bool sensorBroken()                     override;

        int16_t rawTemperature()                override;
        int16_t temperature()                   override;
        int16_t temperatureFloor()              override;

        bool isHumidityAvailable()				override;
        int16_t humidity()                      override;

        uint8_t battery()                       override;

        uint32_t registeredAddress()            override;
        void registeredAddress(uint32_t value)  override;

        bool floorSensorActive() 				override;
        void floorSensorActive(bool floorState) override;

        int16_t getFloorSensorValue();
    public:
        static Device* getInstance(){ return &instance; };

    private:
        static Device instance;
};

#endif /* APP_CONTROLLERS_DEVICE_H_ */
