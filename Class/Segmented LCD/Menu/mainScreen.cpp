/*
 * mainScreen.cpp
 *
 *  Created on: 15-01-2016
 *      Author: jarek
 */

#include "mainScreen.h"
#include "lib/SimpleButton/SimpleButton.h"
#include "lib/tf/tierx/math/MathFuncs.h"


Device *TMainScreen::device = Device::getInstance();
UIManager *TMainScreen::uiManager = UIManager::getInstance();
LcdController *TMainScreen::lcdManager = UIManager::getLcd();
ScreenMenager *TMainScreen::screenMenager = ScreenMenager::getInstance();
ParametrComunikation *TMainScreen::parametrComunikation = ParametrComunikation::getInstance();

TMainScreen::TMainScreen():TScreen(false)
{
	locked_perv=false;
	warmedRoom_prev=false;
	trybPracy_prev = 0;

	icons = 0;
	icons_perv  = 0xFF;

	minuty = 0;
	minuty_perv = 0xFFFF;

	mainValue = 0;
	mainValue_perv = 0xFFFF;

	secondValue = 0;
	secondValue_perv = 0xFFFF;

	mainValueType = TMVT_ROOM_TEMP;
	screen = 0;
	redraw = true;

	exitKeyHoldTimer.setCounterType(TF::Timer::UNIT_HUNDRETHS_SEC);
	menuKeyHoldTimer.setCounterType(TF::Timer::UNIT_HUNDRETHS_SEC);
	interuptKeyHoldTimer.setCounterType(TF::Timer::UNIT_HUNDRETHS_SEC);
}

void TMainScreen::run()
{
	lcdManager->clerAllIcon();
	while(1)
	{
		auto keys = uiManager->getKeyStarted();
		clickStartedFlag |= keys;

		if(uiManager->backKey.getState() == SimpleButton::RELEASED)
		{
			backKeyEventCompleted = false;
		}
		if(uiManager->exitKey.getState() == SimpleButton::RELEASED)
		{
			exitKeyEventCompleted = false;
		}
		if(uiManager->menuKey.getState() == SimpleButton::RELEASED)
		{
			menuKeyEventCompleted = false;
		}

		loop();
		odswierzanieIkon();

		if(!uiManager->isKeyLock())
		{
//----------------------------------------------------------------------------------------------
//------------------------------------INTERUPT-------------------------------------------------
			if ((keys & UIManager::UP) || (keys & UIManager::DOWN))
			{
				if (uiManager->wygaszony)
				{
					uiManager->wygaszony = false;
				}
				else
				{
					/* Edycja Temperatury zadanej */
					bool goToNext = true;
					goToNext = screenMenager->SetTargetTemperatur
							(
									goToNext,
									parametrComunikation->showTargetTemp(),
									parametrComunikation->editTargetTemp()
							);
					/* Edycja czasu zadanej */
					if (!parametrComunikation->constOnlyMode())
					{
						goToNext =	screenMenager->SetTimeTargetTemperatur
							(
									goToNext,
									parametrComunikation->showMode(),
									parametrComunikation->editMode()
							);
					}
					redraw = true;
				}
			}
//----------------------------------------------------------------------------------------------
//------------------------------------INTERUPT-------------------------------------------------
			else if((UIManager::BACK & clickStartedFlag)
			&& uiManager->backKey.getState() == SimpleButton::PRESSED)
			{
				uiManager->resetTimeOutTimer();
				if (uiManager->wygaszony)
				{
					uiManager->wygaszony = false;
				}
				else if ((uiManager->backKey.getPressedTime() > HOLD_KEY_TIME) && !backKeyEventCompleted )//todo
				{
					backKeyEventCompleted = true;
					redraw = true;
				}
			}
			else if ((UIManager::BACK & clickStartedFlag)
			&& uiManager->backKey.getState() == SimpleButton::FINISHED
			&& uiManager->backKey.getPressedTime() < HOLD_KEY_TIME )
			{
					/* Rejestracja */
					bool goToNext = true;
					goToNext = screenMenager->RegistrationScreen(goToNext,true,true);
					redraw = true;
			}
//----------------------------------------------------------------------------------------------
//-------------------------------------exit-----------------------------------------------------
			else if ((UIManager::EXIT & clickStartedFlag)
			&& uiManager->exitKey.getState() == SimpleButton::PRESSED )
			{
				uiManager->resetTimeOutTimer();
				if (uiManager->wygaszony)
				{
					uiManager->wygaszony = false;
				}
				else if ((uiManager->exitKey.getPressedTime() > HOLD_KEY_TIME) && !exitKeyEventCompleted )
				{


					// ustawic mod na " -1 "
					parametrComunikation->mode(-1); // todo

					exitKeyEventCompleted = true;
					redraw = true;
				}
			}
			else if ((UIManager::EXIT & clickStartedFlag)
			&& uiManager->exitKey.getState() == SimpleButton::FINISHED
			&& uiManager->exitKey.getPressedTime() < HOLD_KEY_TIME )
			{
					mainValueType = TMainValueType(mainValueType + 1);

					if(device->isHumidityAvailable())
					{
						if (mainValueType >= TMVT_COUNT)
						{
							mainValueType = TMainValueType(TMVT_NULL + 1);
						}
					}
					else
					{
						if (mainValueType >= TMVT_HUMIDITY)
						{
							mainValueType = TMainValueType(TMVT_NULL + 1);
						}
					}
					redraw = true;
			}
//----------------------------------------------------------------------------------------------
//--------------------------------------MENU-------------------------------------------------
			else if ((UIManager::MENU & clickStartedFlag)
			&& uiManager->menuKey.getState() == SimpleButton::PRESSED )
			{
					uiManager->resetTimeOutTimer();
					if (uiManager->wygaszony)
					{
						uiManager->wygaszony = false;
					}
					else if ((uiManager->menuKey.getPressedTime() > HOLD_KEY_TIME) && !menuKeyEventCompleted )
					{
						menuKeyEventCompleted = true;
						/* Edycja kalibracji*/
						bool goToNext = true;
						goToNext = screenMenager->CalibrationSensor
								(
										goToNext,
										parametrComunikation->showCalibration(),
										parametrComunikation->editCalibration()
								);
						/* Edycja kalibracji*/
						if(Device::getInstance()->floorSensorActive())
						{
						goToNext = screenMenager->CalibtationFloor
								(
										goToNext,
										parametrComunikation->showCalibrationFloor(),
										parametrComunikation->editCalibrationFloor()
								);
						}
						/* Wersja programu */
						goToNext = screenMenager->Werjsa
								(
										goToNext,
										true,
										false
								);
						/* Ustawienia fabryczne */
						goToNext = screenMenager->FastoryReset
								(
										goToNext,
										true,
										true
								);

                        menuKeyHoldTimer.turnOff();
						redraw = true;
					}
			}
			else if ((UIManager::MENU & clickStartedFlag)
			&& uiManager->menuKey.getState() == SimpleButton::FINISHED
			&& uiManager->menuKey.getPressedTime() < HOLD_KEY_TIME )
			{
					/* Edycja Blokady Ekranu*/
					bool goToNext = true;
					goToNext =	screenMenager->SetLockKey
							(
									goToNext,
									parametrComunikation->editKeyLock(),
									parametrComunikation->showKeyLock()
							);
					redraw = true;
			}
//----------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------
				timerOFF();//dla pewnosci wylaczenie timera
			}

		auto pcb = TF::PCB::getInstance();
		//-------------------------------------------------
		// ikony
//		handWork();			//  ikona pracy recznej
//		ikonLocked(); 		//  ikona blokady,
//		heatCoolStatus();	//  dorobic zabezpiecznie

		//---------------------------------------------------

		minuty =  pcb->getRTC("")->getHours() * 60 + pcb->getRTC("")->getMinutes();
		mainValue = getMainValue();
		secondValue = parametrComunikation->targetTemperature();

		//---------------------------------------------------

		FirstScreenTime			(minuty,		parametrComunikation->showFirstScreen()	);	//czas
		SecondScreenTemp		(mainValue,		parametrComunikation->showSecondScreen() ); //temp
		ThirdScreenTargetTemp	(secondValue,	parametrComunikation->showThirdScreen()	); //zadana

		//------------------------------------------------------

		redraw = false;
	}
}
void TMainScreen::odswierzanieIkon()
{	// ikony
	handWork();			//  ikona pracy recznej
	ikonLocked(); 		//  ikona blokady,
	heatCoolStatus();	//  dorobic zabezpiecznie
}
void TMainScreen::timerOFF()
{
	if (menuKeyHoldTimer.isElapsed())
	{
		menuKeyHoldTimer.turnOff();
	}
	if (exitKeyHoldTimer.isElapsed())
	{
		exitKeyHoldTimer.turnOff();
	}
	if (interuptKeyHoldTimer.isElapsed())
	{
		interuptKeyHoldTimer.turnOff();
	}
}
void TMainScreen::heatCoolStatus()
{
	if (parametrComunikation->coolingMode())
	{
		lcdManager->coolIkon(parametrComunikation->heatStatus());
		lcdManager->warmIkon(false);
	}
	else
	{
		lcdManager->warmIkon(parametrComunikation->heatStatus());
		lcdManager->coolIkon(false);
	}
}
void TMainScreen::ikonLocked()
{
	if ((locked_perv != uiManager->isKeyLock()))
	{
		locked_perv = uiManager->isKeyLock();
		lcdManager->LocketStatus(uiManager->isKeyLock());
	}
}
void  TMainScreen::handWork()
{
	int32_t mode  = parametrComunikation->mode();
	bool costMode = parametrComunikation->constOnlyMode();
	bool timeBool =  (mode < 0); //reka znika gdy czas jest -1

	if( costMode || timeBool )
	{
		lcdManager->trybyPracy(0);
	}
	else
	{
		lcdManager->trybyPracy(2);
	}
}
void TMainScreen::setTime()//nie uzywane
{
	auto pcb = TF::PCB::getInstance();
	if (false)
	{
		if (Parameters::godzina != minuty_perv)
		{
			minuty_perv = Parameters::godzina;
			pcb->getRTC("")->setTime((uint8_t)Parameters::godzina / 60,(uint8_t)Parameters::godzina % 60, 1);
		}
	}
}
void TMainScreen::FirstScreenTime(uint16_t value, bool active)
{
	if (active)
	{
		firstScreen = value;
		if ((firstScreen != firstScreen_perv) || redraw)
		{
			firstScreen_perv = firstScreen;
			uiManager->showTime(value);
		}
	}
	else
	{
		lcdManager->TimeGlyphsOff();
	}
}

void TMainScreen::SecondScreenTemp(uint16_t value, bool active)
{
	if (active)
	{
		secondScreen = value;
		if ((secondScreen != secondScreen_perv) || redraw)
		{
			secondScreen_perv = secondScreen;
			uiManager->showTemp(value);
			lcdManager->switchSensor(mainValueType-1);//todo do przerobienia
		}
	}
	else
	{
		lcdManager->LargeGlyphsOff();
	}
}

void TMainScreen::ThirdScreenTargetTemp(uint16_t value, bool active)
{
	if (Parameters::registeredAddress == 0 || ParametrComunikation::getInstance()->targetTemperature() == 0) active = false;
	if (active)
	{
		thirdScreen = value;
		if ((thirdScreen != thirdScreen_perv) || redraw)
		{
			thirdScreen_perv = thirdScreen;
			uiManager->showTempSmall(value);
		}
	}
	else
	{
		lcdManager->SmallGlyphsOff();
	}
}

uint16_t TMainScreen::getMainValue()
{
	uint16_t returnValue = 0;
	switch (mainValueType)
	{
		case TMVT_ROOM_TEMP:
			returnValue = device->temperature() + parametrComunikation->calibration();
			break;

		case TMVT_HUMIDITY:
			if(device->isHumidityAvailable())
			{
				returnValue = device->humidity();
			}
			else
			{
				returnValue = INT16_MAX;
			}
			break;

		case TMVT_FLOOR_TEMP:
			if(Device::getInstance()->floorSensorActive())
			{
				returnValue = device->temperatureFloor() + parametrComunikation->calibrationFloor();
			}
			else
			{
				mainValueType = TMVT_HUMIDITY;
//				mainValueType = mainValueType + 1;
			}
			break;

		default:
			break;
	}
	return returnValue;
}
