/*
 * Device.h
 *
 *  Created on: 18 sty 2019
 *      Author: Matys
 */

#ifndef LIBRARIES_DEVICE_H_
#define LIBRARIES_DEVICE_H_

#include "LowPowerTempSensor.h"
#include "BatteryIndicator.h"
#include "BistableRelay.h"
#include "PowerMgr.h"
#include "AdcDriver.h"
#include "DeviceID.h"
#include "uartDriver.h"
#include "AUartDriver.h"
#include "SlaveCommDriver.h"
#include "CRTCalendar.h"

#include "wtp_address_gen.h"
#include "wtp3driver.h"
#include "IWtp3Device.h"
#include "rfm22bands.h"
#include "rfm22profiles.h"
#include "Relay.h"
#include "RemoteRelayCommunicator.h"
#include "I2C.h"
#include "ENS210Sensor.h"

#include "CBuzzer.h"
#include "pcf8563.h"


class Device {
	static uint8_t ZASIEG_MIN;
	static const uint8_t REMOTE_RELAYS = 6;

public:

	static void init();
	static void factoryReset();

	static Device* 					getInstance(){ return &instance; };
	static LowPowerTempSensor* 		getTempSensor(){ return &instance.m_temperatureSensor; };
	static LowPowerTempSensor* 		getFloorSensor(){ return &instance.m_floorSensor; };
	static BatteryIndicator* 		getBatteryIndicator(){ return &instance.m_batteryIndicator; };
	static PowerMgr* 				getPowerMgr(){ return &instance.m_powerManager; };
	static AUartDriver* 			getAUartDriver(){ return &instance.uartDriver; };
	static CUartDriver* 			getUartDriver(){ return &instance.uartDriver; };
	static pcf8563* 				getDateTimeObj(){ return &instance.dateTimeObj; };
	static SlaveCommDriver*			getRsComm(){ return &instance.m_rsComm; };
	static I2C* 					getI2C(){ return &instance.i2c; };
	static ENS210Sensor*			getENS210(){ return &instance.ens210; };
	static CBuzzer*					getBuzzer(){ return &instance.m_buzzer; };


	static BistableRelay* getRelay()
	{
		return &instance.m_relay;
	};

	static RemoteRelayCommunicator* getCommunication()
	{
		return &instance.m_communicator;
	};

	static Wtp3Driver* getWtp3()
	{
		return &instance.m_wtp3Driver;
	};


	static bool isZoneActive();
	static bool isRadioBusy();
private:

	static Device instance;

public:


	void update();
	void interruptUpdate();
	bool isLowVcc();
	void reloadWatchdog();

	void initSensors();


private:

	Device();
	static void nieuzywanePiny();
	static void	iwdg_init();
	void updateRadio();

	BistableRelay m_relay;

	pcf8563 dateTimeObj;

	CBuzzer m_buzzer;

	void rs_init();

	AdcDriver m_adcDriver;

	PowerMgr m_powerManager;

	BatteryIndicator m_batteryIndicator;

	LowPowerTempSensor m_temperatureSensor;
	LowPowerTempSensor m_floorSensor;

	LowPowerTempSensor::TemperatureSensorState sensorState;
	CTimer sensorIdleTimer;

	CUartDriver uartDriver;
	SlaveCommDriver m_rsComm;

	Relay m_remoteRelays[REMOTE_RELAYS];

	rfm22frame_state_t m_previousWtp3State;

	Wtp3Driver m_wtp3Driver;
	RemoteRelayCommunicator m_communicator;
	IWtp3Device* m_wtp3Devices[1];

	IWDG_HandleTypeDef m_watchdogHandler;

	I2C i2c;
	ENS210Sensor ens210;
};

#endif /* LIBRARIES_DEVICE_H_ */
