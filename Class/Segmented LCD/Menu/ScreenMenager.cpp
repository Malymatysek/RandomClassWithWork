/*
 * ScreenMenager.cpp
 *
 *  Created on: 17 lis 2020
 *      Author: matys
 */

#include "ScreenMenager.h"

#include "controllers/ParametrComunikation.h"

ScreenMenager ScreenMenager::instance;

bool ScreenMenager::onOff;
bool ScreenMenager::onOff_prev;

int32_t ScreenMenager::value;
int32_t ScreenMenager::value_prev;
int32_t ScreenMenager::targetTemp_prev;

ScreenMenager::ScreenMenager()
{
	onOff = 0;
	onOff_prev = 0;
	value = 0;
	value_prev = 0;
	targetTemp_prev = 200;// todo ??
}
bool ScreenMenager::RegistrationScreen(bool next, bool active, bool edit )
{
	if (active)
	{
		if (next)
		{
			Screens Rejestracja { Screens::REJESTRACJA, edit };
			next = Rejestracja.run();
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}
	return next;
}
bool ScreenMenager::FastoryReset(bool next, bool active, bool edit )
{
	if (active)
	{
		if (next)
		{
			onOff = Parameters::setFactoryDefaults;

			Screens Fabryczne { Screens::USTAWIENIA_FAB, edit };
			Fabryczne.ustawieniafabryczne(onOff);
			next = Fabryczne.run();

			Parameters::setFactoryDefaults.setValue(onOff);

			if (Parameters::setFactoryDefaults)
			{
				Device::getInstance()->reset();
				Parameters::setFactoryDefaults.setValue(false);
			}
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}
	return next;
}
bool ScreenMenager::CalibrationSensor(bool next, bool active, bool edit )
{
	active = !(Parameters::registeredAddress == 0);

	if (active)
	{
		if (next)
		{
			value = ParametrComunikation::getInstance()->calibration();
			value_prev = value;

			Screens Kalibracja { Screens::KALIBRACJA, edit };
			Kalibracja.kalibracja(value);
			next = Kalibracja.run();

			if (value != value_prev)
			{
				ParametrComunikation::getInstance()->calibration(value);
			}
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}
	return next;
}
bool ScreenMenager::CalibtationFloor(bool next, bool active, bool edit )
{
	active = !(Parameters::registeredAddress == 0);

	if (active)
	{
		if (next)
		{
			value = ParametrComunikation::getInstance()->calibrationFloor();
			value_prev = value;

			Screens Kalibracja { Screens::KALIBRACJA_FLOOR, edit };
			Kalibracja.kalibracja(value);
			next = Kalibracja.run();

			if (value != value_prev)
			{
				ParametrComunikation::getInstance()->calibrationFloor(value);
			}
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}
	return next;
}
bool ScreenMenager::SetTargetTemperatur(bool next, bool active, bool edit )
{
	bool nextprev = next;
	active = !(Parameters::registeredAddress == 0)
		  && !(ParametrComunikation::getInstance()->targetTemperature() == 0); // ukrywanie przy zadanej 0

	if (active)
	{
		if (next)
		{
			value = ParametrComunikation::getInstance()->targetTemperature();
			value_prev = value;

			Screens TempZadana { Screens::TEMPERATURA_ZADANA, edit };
			TempZadana.tempZadana(value);
			nextprev = TempZadana.run();

			if(!nextprev) return false; //exit koñczy edycje

			if(ParametrComunikation::getInstance()->constOnlyMode() && value != value_prev) //todo
			{
				ParametrComunikation::getInstance()->mode_and_temperature(1441 , value);
			}
			else
			{
				targetTemp_prev = value; // zapisujemy na pozniej
			}
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}
	return next;
}
bool ScreenMenager::SetTimeTargetTemperatur(bool next, bool active, bool edit )
{
	bool nextprev = next;
	active = !(Parameters::registeredAddress == 0)
	 	  && !(ParametrComunikation::getInstance()->targetTemperature() == 0); // ukrywanie przy zadanej 0

	if (active)
	{
		if (next)
		{
			value = ParametrComunikation::getInstance()->mode();
			value_prev = value;

			Screens CzasTempZadana { Screens::CZAS_TEMP_ZADANEJ, edit };
			CzasTempZadana.nakladkaCzasowa(value);
			nextprev = CzasTempZadana.run();

			if(!nextprev) return false; //exit koñczy edycje

			if(value <= 0) //dla OFF i 0h
			{
				ParametrComunikation::getInstance()->mode(value); // 0h
			}
			else
			{
				ParametrComunikation::getInstance()->mode_and_temperature(value, targetTemp_prev);
			}
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}

	return next;
}
bool ScreenMenager::SetLockKey(bool next, bool active, bool edit )
{
	if (active)
	{
		if (next)
		{
			onOff = ParametrComunikation::getInstance()->keyLock();
			onOff_prev = onOff;

			Screens BlokadaEkranu { Screens::BLOKADA_EKRANU, edit };
			BlokadaEkranu.blokadaEkranu(onOff);
			next = BlokadaEkranu.run();

			if (onOff != onOff_prev)
			{
				ParametrComunikation::getInstance()->keyLock(onOff);
			}
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}
	return next;
}
bool ScreenMenager::Werjsa(bool next, bool active, bool edit )
{
	if (active)
	{
		if (next)
		{
			Screens ShowVersion{ Screens::WERSJA, edit };
			ShowVersion.werjsaProgramu(SOFTWARE_VERSION_MAJOR, SOFTWARE_VERSION_MINOR, SOFTWARE_VERSION_REVISION);
			next = ShowVersion.run();
		}
		else
		{
			next = false;
		}
	}
	else
	{
		next = true;
	}
	return next;
}
bool ScreenMenager::UstawieniaGodziny(bool next, bool active, bool edit )
{
//	if (active)
//		{
//			if (next)
//			{
//				int32_t value =Parameters::godzina;
//				Screens UstawieniaGodziny{ Screens::USTAWIENIE_GODZINY, Screens::EDYCJA };
//				UstawieniaGodziny.ustawieniaGodziny(value); //todo
//				next = UstawieniaGodziny.run();
//				if(value != Parameters::godzina)
//				{
//					Parameters::godzina.setValue(value);
//				}
//			}
//			else
//			{
//				next = false;
//			}
//		}
//		else
//		{
//			next = true;
//		}
		return next;
}
bool ScreenMenager::ustawieniaMinuty(bool next, bool active, bool edit  )
{
//	if (active)
//		{
//			if (next)
//			{
//				int32_t value =Parameters::godzina;
//				Screens UstawieniaMinuty{ Screens::USTAWIENIE_MINUTY, Screens::EDYCJA };
//				UstawieniaMinuty.ustawienieMinuty(value); //todo
//				next = UstawieniaMinuty.run();
//				if(value != Parameters::godzina)
//				{
//					Parameters::godzina.setValue(value);
//				}
//			}
//			else
//			{
//				next = false;
//			}
//		}
//		else
//		{
//			next = true;
//		}
		return next;
}
