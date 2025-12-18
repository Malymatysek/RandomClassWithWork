/*
 * Device.cpp
 *
 *  Created on: 22 lip 2021
 *      Author: Matys
 */

#include "Device.h"

#include "tf/pcb/PCB.h"
#include "app/misc/conf.h"
#include "app/parameters/Parameters.h"
#include "tf/tierx/math/MathFuncs.h"
#include "tf/tierx/New.h"
#include "app/controllers/Communication.h"

Device Device::instance;

Device::Device() : ntcFloorSensor(FLOOR_SENSOR_SAMPLE_COUNT, FLOOR_SENSOR_RESISTOR_VALUE)
{
}
void Device::init()
{
    auto pcb = TF::PCB::getInstance();
    ntcFloorSensor.init(pcb->getADC("FLOOR_SENSOR_ADC_CHANNEL"), TF::PCB::getInstance()->getPin("FLOOR_SENSOR_SUPPLY"), FLOOR_SENSOR_UPDATE_INTERVAL);
    auto i2c = pcb->getI2C("");
    if (i2c->isDeviceReady(0x43 << 1))
    {
        _sensorType = SENSOR_TYPE::ENS210;
    }
    switch (_sensorType)
    {
        case SENSOR_TYPE::NTC:
            ntcSensor = TF::allocNew<NTCSensor>(ROOM_SENSOR_SAMPLE_COUNT);
            ntcSensor->init(pcb->getADC("ROOM_SENSOR_ADC_CHANNEL"),pcb->getPin("ROOM_SENSOR_SUPPLY"), NTC_SENSOR_UPDATE_INTERVAL, NTC_SENSOR_BROKEN_UPDATE_INTERVAL);
            roomSensor = ntcSensor;
            break;
        case SENSOR_TYPE::ENS210:
            ens210 = TF::allocNew<ENS210Sensor>(TEMPERATURE_SENSOR_UPDATE_INTERVAL);
            ensWrapper = TF::allocNew<ENSTemperatureWrapper>(ens210);
            ensHumWrapper = TF::allocNew<ENSHumidityWrapper>(ens210);
            ens210->init(pcb->getI2C(""),pcb->getTick());
            if(!ens210->hasErrors())
            {
                ens210->update();
                while(ens210->isBusy())
                {
                    ens210->update();
                }
            }
            roomSensor = ensWrapper;
            humiditySensor = ensHumWrapper;
            break;
    }
    for(int i = 0; i < 6; i++)
    {
    	ntcFloorSensor.update(); // na potrzeby restartu
    }
}

void Device::update()
{
    switch(_sensorType)
    {
        case SENSOR_TYPE::NTC:
        {
            ntcSensor->update();
        }
        break;
        case SENSOR_TYPE::ENS210:
        {
            ens210->update();
        }
        break;
    }
    ntcFloorSensor.update();
}
bool Device::sensorBroken()
{
    return roomSensor->isBroken();
}

int16_t Device::rawTemperature()
{
    return roomSensor->getBareValue();
}

int16_t Device::temperature()
{
	if(roomSensor->isBroken())
	{
		 return INT16_MAX;
	}
	else
	{
		return  roomSensor->getValue();
	}
}
int16_t Device::getFloorSensorValue()
{
	return ntcFloorSensor.getValue();
}
int16_t Device::temperatureFloor()
{
	if(floorSensorActive())
	{
		if (ntcFloorSensor.isBroken())
		{
			return INT16_MAX;
		}
		return ntcFloorSensor.getValue();
	}
	else
	{
		return INT16_MIN;
	}
}
bool Device::isHumidityAvailable()
{
    return humiditySensor != nullptr;
}

int16_t Device::humidity()
{
    if (humiditySensor->isBroken())
    {
        return INT16_MAX;
    }
    else
    {
        return humiditySensor->getValue();
    }
}
uint8_t Device::battery()
{
    return BATTERY_BROKEN_VALUE;
}
uint32_t Device::registeredAddress()
{
    return Parameters::registeredAddress;
}
void     Device::registeredAddress(uint32_t value)
{
    Parameters::registeredAddress = value;
}
bool  Device::floorSensorActive()
{
	return Parameters::floorSensorActive.getValue();
}
void  Device::floorSensorActive(bool floorState)
{
	Parameters::floorSensorActive.setValue(floorState);
}
void Device::reset()
{
    Parameters::setDefaults();
    Communication::getInstance()->deleteEndpoint();
}
/**
 * ENS210 platform implementation
 */
//extern "C" int I2C_Write(int slave, void *writeBuf, int writeSize)
//{
//    TF::II2C* i2c = TF::PCB::getInstance()->getI2C("");
//
//    if(i2c && i2c->transmitBlockAsync((uint8_t*)writeBuf, (uint32_t)writeSize, (uint16_t)(slave << 1), 0, TF::TTM_Block))
//    {
//        while (i2c->isBusy());
//
//        return I2C_RESULT_OK;
//    }
//
//    return 1;
//}
//
//extern "C" int I2C_Read(int slave, void *writeBuf, int writeSize, void *readBuf, int readSize)
//{
//    TF::II2C* i2c = TF::PCB::getInstance()->getI2C("");
//
//    if(i2c && i2c->transmitBlockAsync((uint8_t*)writeBuf, (uint32_t)writeSize, (uint16_t)(slave << 1), 0, TF::TTM_Block))
//    {
//        while (i2c->isBusy());
//
//        if(i2c->receiveBlockAsync((uint8_t*)readBuf, readSize, (uint16_t)(slave << 1), 0, TF::TTM_Block))
//        {
//            while (i2c->isBusy());
//
//            return I2C_RESULT_OK;
//        }
//    }
//
//    return 1;
//}

extern "C" void WaitMsec(unsigned int millisec)
{
    TF::IDelay* delays = TF::PCB::getInstance()->getDelay("");

    if(delays)
    {
        delays->delayms(millisec);
    }
}


