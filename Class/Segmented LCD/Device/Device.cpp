/*
 * Device.cpp
 *
 *  Created on: 18 sty 2016
 *      Author: Matys
 */

#include "Device.h"
#include "DeviceVariable.h"
#include "Driver.h"
#include "UIManager.h"
#include "rfm22HRD.h"

Device Device::instance;
uint8_t Device::ZASIEG_MIN = 0;

Device::Device() : dateTimeObj(&this->i2c)
{
	this->m_previousWtp3State = FRS_IDLE;
}

void Device::init()
{
	DeviceVariable::init();
	instance.m_adcDriver.init(&instance.m_powerManager);
	instance.m_batteryIndicator.init(&instance.m_adcDriver);
	instance.sensorIdleTimer.setCounterType(CTimer::UNIT_MILISEC);
	instance.sensorIdleTimer.start(10000);

	instance.initSensors();
	instance.sensorState = LowPowerTempSensor::TSS_IDLE;

	switch (PCB_VERSION)
	{
		case PCB_RADIO:
		{
		GPIO_InitTypeDef GPIO_InitStruct;

		/*Configure GPIO pin : podswietlenie_Pin */
		GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_5;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_6, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_5, GPIO_PIN_RESET);

		for (uint8_t i = 0; i < REMOTE_RELAYS; i++)
		{
			instance.m_remoteRelays[i].init();
		}

		instance.m_communicator.setRelays(instance.m_remoteRelays,	REMOTE_RELAYS);

		instance.m_wtp3Devices[0] = &instance.m_communicator;
		wtp_address_gen_init();
		instance.m_wtp3Driver.init(1, instance.m_wtp3Devices, 1,wtp_address_gen_get_address(),instance.m_communicator.getOwnDeviceNumer(),RECEIVE_MODE_AFTER_TX, 170);
		}
		break;

		case PCB_PRZEKAZNIK:
		{
		GPIO_InitTypeDef GPIO_InitStruct;

		/*Configure GPIO pin :  */
		GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
		GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

		GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

		GPIO_InitStruct.Pin = RFM22_SPI_CS_BIT;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
		GPIO_InitStruct.Alternate = 0;
		HAL_GPIO_Init(RFM22_SPI_CS_PORT, &GPIO_InitStruct);
		HAL_GPIO_WritePin(RFM22_SPI_CS_PORT, RFM22_SPI_CS_BIT, GPIO_PIN_SET);

		/*Configure GPIO pin :  */
		GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_5;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_6, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_5, GPIO_PIN_RESET);
		}
		break;

	default:
		break;
	}

	do
	{
		instance.i2c.deinit();
		instance.i2c.init();
	}
	while(!instance.i2c.isReady());

	nieuzywanePiny();

	instance.dateTimeObj.init();
//	instance.m_powerManager.init();

}
void Device::iwdg_init()
{
	//iwdg init
	uint32_t IWDG_resetDeviceAfter_miliseconds = 3000;
	uint32_t LSI_Freq = 37000;
	uint32_t IWDG_PRESC = 32;
	uint32_t reload = (IWDG_resetDeviceAfter_miliseconds * (LSI_Freq / IWDG_PRESC)) / 1000;

	instance.m_watchdogHandler.Instance = IWDG;
	instance.m_watchdogHandler.Init.Prescaler = IWDG_PRESCALER_32;
	instance.m_watchdogHandler.Init.Window = IWDG_WINDOW_DISABLE;
	instance.m_watchdogHandler.Init.Reload = reload < 0x0FFF ? reload : 0x0FFF;
	HAL_IWDG_Init(&instance.m_watchdogHandler);
}
void Device::nieuzywanePiny()
{
		  GPIO_InitTypeDef GPIO_InitStruct;
		  /*Configure GPIO pins : A */
		  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_12;
		  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		  GPIO_InitStruct.Pull = GPIO_NOPULL;
		  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		  /*Configure GPIO pins : B */
		  GPIO_InitStruct.Pin = GPIO_PIN_2;
		  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		  GPIO_InitStruct.Pull = GPIO_NOPULL;
		  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		  /*Configure GPIO pins : C */
		  GPIO_InitStruct.Pin = GPIO_PIN_15|GPIO_PIN_14|GPIO_PIN_13|GPIO_PIN_4|GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8;
		  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		  GPIO_InitStruct.Pull = GPIO_NOPULL;
		  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
		   /*Configure GPIO pins : D */
		  GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12|GPIO_PIN_13 |GPIO_PIN_14|GPIO_PIN_15|GPIO_PIN_4|GPIO_PIN_7;
		  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		  GPIO_InitStruct.Pull = GPIO_NOPULL;
		  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
		  /*Configure GPIO pins : E */
		  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6;
		  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		  GPIO_InitStruct.Pull = GPIO_NOPULL;
		  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
		  /*Configure GPIO pins : H */
		  GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_0|GPIO_PIN_1;
		  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
		  GPIO_InitStruct.Pull = GPIO_NOPULL;
		  HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);
}
void Device::initSensors()
{
	LowPowerTempSensor::initStruct* iS = instance.m_temperatureSensor.getInitStruct();

	iS->adcPort = NTC_PORT;
	iS->adcPin = NTC_PIN;
	iS->adcChanell = NTC_ADC_CHANNEL;
	iS->adcHandler = &instance.m_adcDriver;
	iS->pwrPort = NTC_POWER_PORT;
	iS->pwrPin = NTC_POWER_PIN;
	iS->gpioWakeUpTime = 100;
	iS->sensorIdleTime  = 10000;
	iS->useLerp = false;
	instance.m_temperatureSensor.init(iS);

	if( DeviceVariable::EEP_FloorActive.getValue()
	 || DeviceVariable::RAM_FloorSensorCheck )
	{
		iS = instance.m_floorSensor.getInitStruct();
		iS->adcPort = FLOOR_NTC_PORT;
		iS->adcPin = FLOOR_NTC_PIN;
		iS->adcChanell = FLOOR_NTC_ADC_CHANNEL;
		iS->adcHandler = &instance.m_adcDriver;
		iS->pwrPort = NTC_POWER_PORT;
		iS->pwrPin = NTC_POWER_PIN;
		iS->gpioWakeUpTime = 100;
		iS->sensorIdleTime  = 10000;
		iS->useLerp = false;
		instance.m_floorSensor.init(iS);
	}
}

bool Device::isRadioBusy()
{
	return instance.m_powerManager.getLockRadio() || instance.m_wtp3Driver.getFrameState() != FRS_IDLE || instance.m_communicator.isBusy();
}

void Device::update()
{

	HAL_IWDG_Refresh(&m_watchdogHandler);

	instance.m_batteryIndicator.update(UIManager::getInstance()->wygaszony);



	switch(instance.sensorState)
	{
		case LowPowerTempSensor::TSS_IDLE:
		{
			if(instance.sensorIdleTimer.isElapsed())
			{
				HAL_GPIO_WritePin(NTC_POWER_PORT, NTC_POWER_PIN, GPIO_PIN_SET);
				instance.sensorState = LowPowerTempSensor::TSS_GPIO_WAKEUP_AWAITING;
				instance.sensorIdleTimer.start(100);
			}
			break;
		}
		case LowPowerTempSensor::TSS_GPIO_WAKEUP_AWAITING:
		{
			if(instance.sensorIdleTimer.isElapsed())
			{
				instance.sensorState = LowPowerTempSensor::TSS_MEASURMENT;
			}
			break;
		}
		case LowPowerTempSensor::TSS_MEASURMENT:
		{
			instance.m_temperatureSensor.update();
			if(DeviceVariable::EEP_FloorActive
			|| DeviceVariable::RAM_FloorSensorCheck )
			{
				instance.m_floorSensor.update();
			}
			HAL_GPIO_WritePin(NTC_POWER_PORT, NTC_POWER_PIN, GPIO_PIN_RESET);
			instance.sensorState = LowPowerTempSensor::TSS_IDLE;
			instance.sensorIdleTimer.start(10000);
			break;
		}
	}


//	instance.ens210.update();
//
	if(instance.dateTimeObj.update()) //reinint jesli ma bledy
	{
		instance.i2c.deinit();
		instance.i2c.init();
	}

	switch (PCB_VERSION) {

		case PCB_RADIO:
			updateRadio();

			break;
		case PCB_PRZEKAZNIK:

			Driver::isHeatNeeded ? HAL_GPIO_WritePin(GPIOD, GPIO_PIN_6, GPIO_PIN_SET)
						 	 	 : HAL_GPIO_WritePin(GPIOD, GPIO_PIN_6, GPIO_PIN_RESET);
			break;

		default:
			break;
	}
	instance.dateTimeObj.update();

	//instance.m_rsComm.update();
//	instance.m_powerManager.update();
}

void Device::rs_init()
{
	//uart init
	__USART2_CLK_ENABLE();
   	CUartDriver::TInitUartStruct *UART_InitStruct = uartDriver.getInitUartStruct();
   	UART_InitStruct->NVIC_IRQChannel = USART2_IRQn;
   	UART_InitStruct->baudRate = 9600;
   	UART_InitStruct->usart = USART2;
   	UART_InitStruct->portRx = GPIOA;
   	UART_InitStruct->bitRx = GPIO_PIN_15;
   	UART_InitStruct->portTx = GPIOA;
   	UART_InitStruct->bitTx = GPIO_PIN_2;
   	UART_InitStruct->alternate = GPIO_AF4_USART2;

   	instance.uartDriver.initHardware(UART_InitStruct);
   	instance.m_rsComm.init(&uartDriver);
}

void Device::interruptUpdate()
{
	instance.m_rsComm.updateFromInterupt();
	instance.m_buzzer.SysTickHandler();
}

bool Device::isZoneActive()
{
	return ((DeviceVariable::RAM_setPointTemperature != 2000)
			&& Device::getRsComm()->isConnectedFlag);
}

bool Device::isLowVcc()
{
	bool lowVcc = m_batteryIndicator.getMilivolts() <= ( m_batteryIndicator.getLowBatteryTreshold() );
	if(PCB_VERSION == PCB_DWUSTANOWY)
	{
		lowVcc = false;
	}
	return lowVcc;
}

void Device::reloadWatchdog()
{
	HAL_IWDG_Refresh(&m_watchdogHandler);
}

void Device::factoryReset()
{
	DeviceVariable::setDefaults();
	if(PCB_VERSION == PCB_RADIO)
	{
		ZASIEG_MIN = 0;
		instance.m_communicator.factoryReset();
		UIManager::getLcd()->putRangeIcons(0);
	}
	Driver::init();
}

void Device::updateRadio()
{
	for(uint8_t i=0; i<REMOTE_RELAYS; i++)
		{
			m_remoteRelays[i].update(Driver::isHeatNeeded);

			if (m_remoteRelays[i].isRegistered())
			{
				ZASIEG_MIN = m_remoteRelays[0].getSygnal();

				if(ZASIEG_MIN >  m_remoteRelays[i].getSygnal() )
				{
					ZASIEG_MIN = m_remoteRelays[i].getSygnal();
				}

				UIManager::getInstance()->showRangeLevel(ZASIEG_MIN);
			}
		}
		rfm22frame_state_t currentFrameState = m_wtp3Driver.getFrameState();

		if(currentFrameState != m_previousWtp3State)
		{
			m_previousWtp3State = currentFrameState;
		}

		m_communicator.update();
		m_wtp3Driver.update();

}

/**
 * ENS210 platform implementation
 */
extern "C" int I2C_Write(int slave, void *writeBuf, int writeSize)
{
	return Device::getInstance()->getI2C()->write(slave, writeBuf, writeSize);
}

extern "C" int I2C_Read(int slave, void *writeBuf, int writeSize, void *readBuf, int readSize)
{
	return Device::getInstance()->getI2C()->read(slave, writeBuf, writeSize, readBuf, readSize);
}

extern "C" void WaitMsec(unsigned int millisec)
{
	HAL_Delay(millisec);
}
