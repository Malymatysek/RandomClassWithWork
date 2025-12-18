/*
 * Screens.cpp
 *
 *  Created on: 18 lis 2020
 *      Author: matys
 */

#include "Screens.h"
#include "ParametrComunikation.h"

#include "../controllers/Communication.h"
//==============================================================================================================
Screens::Screens(uint8_t typDialoga, bool dostepDoEdycji)
//==============================================================================================================
{
	CzasRejestracji.setCounterUnit(Timer::UNIT_MILISEC);
	rodzajEkranu = typDialoga;
	mozliwaEdycja = dostepDoEdycji;
}
//==============================================================================================================
void Screens::init()
//==============================================================================================================
{
	CzasRejestracji.start(500);//czas na 2klik

	intValuePrev = *intValue;
	timeZadanaPrev = *timeZadana;
	boolValuePrev = *boolValue;
	if (timeZadanaPrev == 1441)
	{
		timeZadanaPrev = 25; // con
	}
	else if (timeZadanaPrev == -1)
	{
		timeZadanaPrev = -1; //off
	}
	else
	{
		timeZadanaPrev = timeZadanaPrev / 60; //0h-24h
		timeZadanaPrev++;
	}
}
//==============================================================================================================
bool Screens::run()
//==============================================================================================================
{
	ClearScreen();//Zawsze na poczatku
	init();

	while (!exit)
	{
		loop();
		checkForExit();
		checkBlink();
		exitScreen();



		ScreenMenager(rodzajEkranu);
		SetValue(saveValue);
		exitIconClear(exit);

	}
	return goNext;
}
//==============================================================================================================
void Screens::ScreenMenager(uint8_t idEkranu)
//==============================================================================================================
{
	switch (idEkranu)
	{
		case BLOKADA_EKRANU:
		{
			SmallText();
			SetIkons(Kludka);
			(blink && mozliwaEdycja) ? SleepScreen(LargeScreen) :ShowYesNo(boolValuePrev);// ShowBoolScreen(boolValuePrev);
			if(mozliwaEdycja) EditBool(boolValuePrev);
		}
		break;

		case TEMPERATURA_ZADANA:
		{

			(blink && mozliwaEdycja) ? SleepScreen(SmallScreen) : ShowTempSmall(intValuePrev);
			if(mozliwaEdycja)
			{
				EditInt32(intValuePrev);

				if(intValuePrev > ParametrComunikation::getInstance()->targetTemperatureMaximum())
				   intValuePrev = ParametrComunikation::getInstance()->targetTemperatureMaximum();
				if(intValuePrev < ParametrComunikation::getInstance()->targetTemperatureMinimum())
				   intValuePrev = ParametrComunikation::getInstance()->targetTemperatureMinimum();
			}
		}
		break;

		case CZAS_TEMP_ZADANEJ:
		{
//			SetIkons(Null);
			(blink && mozliwaEdycja) ? SleepScreen(SmallScreen) : ShowTimeTempSmall(timeZadanaPrev);
			if(mozliwaEdycja)
			{
				EditInt32(timeZadanaPrev);
				if (timeZadanaPrev > 25)
					timeZadanaPrev = 25;
				if (timeZadanaPrev < -1)
					timeZadanaPrev = -1;
			}
		}
		break;

		case KALIBRACJA:
		{
			SmallText();//todo
			SetIkons(Null);
			(blink && mozliwaEdycja) ? SleepScreen(LargeScreen) : ShowTempLarge(intValuePrev);
			if (mozliwaEdycja)
			{
				EditInt32(intValuePrev);
				if (intValuePrev < -100)
					intValuePrev = -100;
				if (intValuePrev > 100)
					intValuePrev = 100;
			}
		}
		break;
		case KALIBRACJA_FLOOR:
		{
			SmallText();//todo
			SetIkons(Null);
			SetIkons(Podloga);
			(blink && mozliwaEdycja) ? SleepScreen(LargeScreen) : ShowTempLarge(intValuePrev);
			if (mozliwaEdycja)
			{
				EditInt32(intValuePrev);
				if (intValuePrev < -100)
					intValuePrev = -100;
				if (intValuePrev > 100)
					intValuePrev = 100;
			}
		}
		break;
		case REJESTRACJA:
		{
			rejestracja();
		}
		break;
		case WERSJA:
		{
			SmallText();
			ShowWersjaProgramu();
		}
		break;
		case USTAWIENIA_FAB:
		{
			SmallText();
			(blink && mozliwaEdycja) ? SleepScreen(LargeScreen) :ShowYesNo(boolValuePrev);// ShowFabryczne(boolValuePrev);
			if(mozliwaEdycja) EditBool(boolValuePrev);
		}
		break;

		case USTAWIENIE_GODZINY:
		{
			(blink && mozliwaEdycja) ? ShowTimeScreen(intValuePrev):UIManager::getInstance()->showTime(intValuePrev) /*SleepScreen(TimeScreen)*/;//todo
			if(mozliwaEdycja) EditInt32(godzina);
			intValuePrev	= (godzina * 60) + minuta;
		}
		break;
		case USTAWIENIE_MINUTY:
		{
			(blink && mozliwaEdycja) ? ShowTimeScreen(intValuePrev): UIManager::getInstance()->showTime(intValuePrev) /*SleepScreen(TimeScreen)*/ ;//todo
			if(mozliwaEdycja) EditInt32(minuta);
			intValuePrev	= (godzina * 60) + minuta;
		}

		break;
	}
}
//==============================================================================================================
void  Screens::SetValue(bool save)
//==============================================================================================================
{
		if( (rodzajEkranu ==  USTAWIENIE_GODZINY)
		 || (rodzajEkranu ==  USTAWIENIE_MINUTY ) )  //todo
		{
			 auto pcb = TF::PCB::getInstance();
			 pcb->getRTC("")->setTime(godzina,minuta,1);
			 *intValue  = (godzina * 60) + minuta;
		}
		if (save)
		{
			*intValue = intValuePrev;
			*boolValue = boolValuePrev;

			if(timeZadanaPrev == -1)
			{
				*timeZadana = -1;
			}
			else
			{
				timeZadanaPrev < 25 ? 				// if
			   *timeZadana = timeZadanaPrev * 60:	// true
			   *timeZadana = 1441 ;			 	// false
			}
		}
		if(rodzajEkranu ==  REJESTRACJA && typ == rejestracja_RS)
		{
			Communication::getInstance()->restartEndPoint(); //todo
		}
}
//==============================================================================================================
void Screens::EditInt32(int32_t &value)
//==============================================================================================================
{
	if (UIManager::getInstance()->upKey.getImpulse())
	{
		value++;
		UIManager::getInstance()->resetTimeOutTimer();
		blink = false;
		blinkTimer.start(SHOW_TIME_AFTER_EDIT);
	}
	else if (UIManager::getInstance()->downKey.getImpulse())
	{
		value--;
		UIManager::getInstance()->resetTimeOutTimer();
		blink = false;
		blinkTimer.start(SHOW_TIME_AFTER_EDIT);
	}
}
//==============================================================================================================
void Screens::EditBool(bool &stan)
//==============================================================================================================
{
	auto keys = UIManager::getInstance()->getKeyStarted();

	if (UIManager::UP & keys)
	{
		stan = true;
		UIManager::getInstance()->resetTimeOutTimer();
		blink = false;
		blinkTimer.start(SHOW_TIME_AFTER_EDIT);
	}
	else if (UIManager::DOWN & keys)
	{
		stan = false;
		UIManager::getInstance()->resetTimeOutTimer();
		blink = false;
		blinkTimer.start(SHOW_TIME_AFTER_EDIT);
	}
}
//==============================================================================================================
void Screens::ShowTimeScreen(int32_t value)
//==============================================================================================================
{
	if (rodzajEkranu ==USTAWIENIE_GODZINY  )
	{
		UIManager::getLcd()->putTimeGlyphs(LCD_SIGN_EMPTY, LCD_SIGN_EMPTY,(value % 60) / 10, (value % 60) % 10);
	}
	else if (rodzajEkranu == USTAWIENIE_MINUTY)
	{
		UIManager::getLcd()->putTimeGlyphs((value / 600) % 10,(value / 60) % 10, LCD_SIGN_EMPTY, LCD_SIGN_EMPTY)				;
	}
}
//==============================================================================================================
void Screens::ShowTempSmall(int32_t value)
//==============================================================================================================
{
	UIManager::getInstance()->showTempSmall((int16_t)value);
}
//==============================================================================================================
void Screens::ShowYesNo(bool stan)
//==============================================================================================================
{
	if (stan)
	{
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_Y, LCD_SIGN_E, LCD_SIGN_S,	false, false);
	}
	else
	{
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_n, 0, LCD_SIGN_EMPTY, false,false);
	}
}
//==============================================================================================================
void Screens::ShowBoolScreen(bool stan)
//==============================================================================================================
{
	if (stan)
	{
		UIManager::getLcd()->putLargeGlyphs(0, LCD_SIGN_n, LCD_SIGN_EMPTY,	false, false);
	}
	else
	{
		UIManager::getLcd()->putLargeGlyphs(0, LCD_SIGN_F, LCD_SIGN_F, false,false);
	}
}
//==============================================================================================================
void Screens::ShowFabryczne(bool stan)
//==============================================================================================================
{
	if (stan)
	{
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_F, 0, 1, false, false,false);
	}
	else
	{
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_F, 0, 0, false, false,false);
	}
}
//==============================================================================================================
void Screens::ShowTimeTempSmall(int32_t value)
//==============================================================================================================
{
//	value / 60;
	if(value == -1)
	{
		UIManager::getLcd()->putSmallGlyphs(0, LCD_SIGN_F, LCD_SIGN_F,false, false);
	}
	else
	if (value < 10)
	{
		UIManager::getLcd()->putSmallGlyphs(LCD_SIGN_EMPTY, value, LCD_SIGN_H,false, false);
	}
	else if (value == 25)
	{
		UIManager::getLcd()->putSmallGlyphs(LCD_SIGN_C, LCD_SIGN_o, LCD_SIGN_n,false, false);
	}
	else
	{
		UIManager::getLcd()->putSmallGlyphs(value / 10, value % 10, LCD_SIGN_H,false, false);
	}
}
//==============================================================================================================
void Screens::ShowTempLarge(int32_t value)
//==============================================================================================================
{
	 if(value < -99)// dla kalibracji -10.0
	{
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_DASH, 1,	0, false, true, true, false);
	}
	else if (value < 0)
	{
		int16_t valuePlus = value * (-1);
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_DASH, valuePlus / 10,	valuePlus % 10, true, true, true, false);
	}
	else if(value > 99) // dla kalibracji 10.0
	{
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_EMPTY, 1,	0, false, true, true, false);
	}
	else
	{
		UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_EMPTY, value / 10,value % 10, true, true, true, false);
	}
}
//==============================================================================================================
void  Screens::SleepScreen(uint8_t id)
//==============================================================================================================
{
	switch (id)
	{
	case 0:
		UIManager::getLcd()->TimeGlyphsOff();
		break;
	case 1:
		UIManager::getLcd()->LargeGlyphsOff();
		break;
	case 2:
		UIManager::getLcd()->SmallGlyphsOff();
		break;
	}
}
//==============================================================================================================
void Screens::ClearScreen()
//==============================================================================================================
{
	if (rodzajEkranu > 1)
	{
		UIManager::getLcd()->TimeGlyphsOff();
		UIManager::getLcd()->LargeGlyphsOff();
		UIManager::getLcd()->SmallGlyphsOff();
		UIManager::getLcd()->clerAllIcon();
	}
}
//==============================================================================================================
void Screens::exitScreen()
//==============================================================================================================
{
	auto keys = UIManager::getInstance()->getKeyStarted();
	clickStartedFlag |= keys;

	if ((UIManager::EXIT & clickStartedFlag)
	&& UIManager::getInstance()->exitKey.getState() == SimpleButton::FINISHED
	&& UIManager::getInstance()->exitKey.getPressedTime() < 1000)
	{
		exit = true;  		// wyjscie z ekranu
		goNext = false; 	// kolejny ekran
		saveValue = false; 	// zapisywanie ustawien
	}
	else if ((UIManager::MENU & clickStartedFlag)
	&& UIManager::getInstance()->menuKey.getState() == SimpleButton::FINISHED
	&& UIManager::getInstance()->menuKey.getPressedTime() < 1000)
	{
		exit = true;
		goNext = true;
		saveValue = true;
	}
	else if(exit)//todo
	{
		UIManager::getInstance()->lastKeyActionTimer.start(UIManager::LAST_KEY_ACTION_TIMER);
		exit = true;
		saveValue = true;
		goNext = true;
	}

}
//==============================================================================================================
void Screens::SetIkons(uint8_t id, bool clear)
//==============================================================================================================
{
	UIManager::getLcd()->ikon(id, clear);
}
//==============================================================================================================
void Screens::rejestracja()
//==============================================================================================================
{
	switch(state)
	{
		case state_typ_rejestracji:
		{
			if(CzasRejestracji.isElapsed())
			{
				   UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_r,LCD_SIGN_e,6, false, false);
				Communication::getInstance()->deleteEndpoint();

				adressRejestracji = Device::getInstance()->registeredAddress(); //todo
				Device::getInstance()->registeredAddress(0);

				LoaderAnimation::init();

				CzasRejestracji.start(2*1000); //czas 2s
				typ = rejestracja_RS;
				state = state_init;
			}
			else if((UIManager::getInstance()->getKeyStarted() & UIManager::BACK) != 0 )
			{
				UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_F,LCD_SIGN_L,0, false, false);
				LoaderAnimation::init();

				CzasRejestracji.start(2*1000); //czas 2s
				typ = floor_sensor;
				state = state_init;
			}
		}
		break;
		case state_init:
		{
			LoaderAnimation::loop(); //animacja

			if(CzasRejestracji.isZero())
			{
				CzasRejestracji.start(8*1000); //czas rejestracji 8s
				UIManager::getInstance()->lastKeyActionTimer.start(UIManager::LAST_KEY_ACTION_TIMER);//by ekran nie gasl

				if(typ == rejestracja_RS)
				{
					Communication::getInstance()->startRegistration(); //start rejestracji
					state = state_loop;
				}
				else if(typ == floor_sensor)
				{
					state = state_loop;
				}
			}
		}
		break;
		case state_loop:
		{
			LoaderAnimation::loop(); //animacja

			if(typ == rejestracja_RS)
			{
				if (Communication::getInstance()->regestrationComplit())
				{

					UIManager::getInstance()->lastKeyActionTimer.start(UIManager::LAST_KEY_ACTION_TIMER);
					if (CzasRejestracji.isElapsed())
					{
							LoaderAnimation::stop();

							UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_E, LCD_SIGN_r,LCD_SIGN_r, false, false);
							Communication::getInstance()->deleteEndpoint();
							Communication::getInstance()->stopRegistration();

							Device::getInstance()->registeredAddress(adressRejestracji); // todo

							CzasRejestracji.start(2000);
							state = state_exit;
					}
				}
				else
				{
					LoaderAnimation::stop();

					UIManager::getLcd()->putLargeGlyphs(5, LCD_SIGN_c,5, false,	false);
					Communication::getInstance()->setAdress();			//todo
					Communication::getInstance()->stopRegistration();	//todo
					CzasRejestracji.start(2000);
					state = state_exit;
				}
			}
			else if(typ == floor_sensor)
			{
				UIManager::getInstance()->lastKeyActionTimer.start(UIManager::LAST_KEY_ACTION_TIMER);

				if( Device::getInstance()->getFloorSensorValue() > 0
				&&	Device::getInstance()->getFloorSensorValue() != INT16_MAX)
				{
					LoaderAnimation::stop();
					Device::getInstance()->floorSensorActive(true);
					UIManager::getLcd()->putLargeGlyphs(5, LCD_SIGN_c,5, false,	false);
					CzasRejestracji.start(2000);
					state = state_exit;
				}
				else if(CzasRejestracji.isElapsed())
				{
					LoaderAnimation::stop();
					Device::getInstance()->floorSensorActive(false);
					UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_E, LCD_SIGN_r,LCD_SIGN_r, false, false);
					CzasRejestracji.start(2000);
					state = state_exit;
				}
			}
		}
		break;
		case state_exit:
		{
			if(CzasRejestracji.isElapsed())
			{
				exit = true;
			}
		}
		break;
	}
}
//==============================================================================================================
void Screens::exitIconClear(bool exit)
//==============================================================================================================
{
	if(exit)
	{
		switch(rodzajEkranu)
		{
			case BLOKADA_EKRANU: SetIkons(Kludka,true); break;
			//usuwanie ikonek od poszczegolnych ekranow
		}

	}
}
//==============================================================================================================
void Screens::SmallText()
//==============================================================================================================
{
	switch (rodzajEkranu)
	{
		case KALIBRACJA:
			UIManager::getLcd()->putSmallGlyphs(LCD_SIGN_C, LCD_SIGN_A, LCD_SIGN_L,	false, false);
		break;
		case KALIBRACJA_FLOOR:
			UIManager::getLcd()->putSmallGlyphs(LCD_SIGN_C, LCD_SIGN_A, LCD_SIGN_L,false, false);
		break;
		case BLOKADA_EKRANU:
			UIManager::getLcd()->putSmallGlyphs(LCD_SIGN_L, LCD_SIGN_o, LCD_SIGN_c,false, false);
		break;
		case WERSJA :
			UIManager::getLcd()->putSmallGlyphs(LCD_SIGN_U, LCD_SIGN_E, LCD_SIGN_r,false, false);
		break;
		case USTAWIENIA_FAB:
			UIManager::getLcd()->putSmallGlyphs(LCD_SIGN_F, LCD_SIGN_A, LCD_SIGN_b,false, false);
		break;
	}
}
//==============================================================================================================
void Screens::ShowWersjaProgramu()
//==============================================================================================================
{
	UIManager::getLcd()->putLargeGlyphs(wer1, wer2, wer3, false, false, false);
}
void Screens::skladowaCzasu()
{
	 godzina = intValuePrev / 60;
	 minuta = intValuePrev % 60;
}
