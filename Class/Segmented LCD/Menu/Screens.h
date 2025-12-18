/*
 * EditValue.h
 *
 *  Created on: 30 paü 2020
 *      Author: matys
 */

#ifndef APP_SCREENS_EDITVALUE_H_
#define APP_SCREENS_EDITVALUE_H_

#include "stdint.h"
#include "TScreen.h"
#include "Animation/LoaderAnimation.h"
#include "controllers/Communication.h"


class Screens: public TScreen
{
public:
	Screens(uint8_t typDialoga = 0, bool dostepDoEdycji = 0);
	enum
	{
		ODCZYT = 0,
		EDYCJA = 1,
	};

private:
	enum
	{
		TimeScreen 	= 0,
		LargeScreen = 1,
		SmallScreen = 2,
	};
	enum
	{
		Reka 		= 0,
		Slonce 		= 1,
		Ksiezyc 	= 2,
		Snierzynka 	= 3,
		Plomien 	= 4,
		Procent 	= 5,
		Histereza 	= 6,
		Max 		= 7,
		Min 		= 8,
		Podloga 	= 9,
		Kludka 		= 10,
		Krople 		= 11,
		Null 		= 55,
	};
	enum
	{
		rejestracja_RS,
		floor_sensor
	}typ ;
	enum
	{
		state_typ_rejestracji,
		state_init,
		state_loop,
		state_exit
	} state = state_typ_rejestracji;

	int32_t *intValue 		= nullptr;
	int32_t *timeZadana 	= nullptr;
	bool *boolValue 		= nullptr;

	int32_t intValuePrev 	= 0;
	int32_t timeZadanaPrev 	= 0;
	bool boolValuePrev		= 0;

	int32_t godzina = 0;
	int32_t minuta = 0;
public:
	enum
	{
		TEMPERATURA_ZADANA  = 0,
		CZAS_TEMP_ZADANEJ 	= 1,
		BLOKADA_EKRANU 		= 2,
		KALIBRACJA 			= 3,
		KALIBRACJA_FLOOR 	= 4,
		REJESTRACJA			= 5,
		WERSJA				= 6,
		USTAWIENIA_FAB		= 7,
		USTAWIENIE_GODZINY,
		USTAWIENIE_MINUTY,
	};

	void tempZadana(int32_t &temperatura)		{ intValue = &temperatura;};
	void nakladkaCzasowa(int32_t &czasNakladki)	{ timeZadana = &czasNakladki; };
	void kalibracja(int32_t &kalibracja)		{ intValue = &kalibracja;  };
	void blokadaEkranu(bool &blokadaEkranu)		{ boolValue = &blokadaEkranu; };
	void ustawieniafabryczne(bool &fabryczne)	{ boolValue = &fabryczne; };
	//===================================================
	void ustawieniaGodziny(int32_t &godzina) 	{ intValue = &godzina; init(); skladowaCzasu(); };
	void ustawienieMinuty(int32_t &minuta)		{ intValue = &minuta; init(); skladowaCzasu(); };
	//===================================================

	void rejestracja();
	void werjsaProgramu(uint8_t jeden,uint8_t dwa, uint8_t trzy)
	{ wer1 = jeden; wer2 = dwa; wer3 = trzy; };

	bool run();
private:
	bool mozliwaEdycja = 1;
	bool goNext = true;
	bool saveValue = true;

	uint8_t rodzajEkranu = 0;
	uint8_t clickStartedFlag = 0;
	uint32_t adressRejestracji = 0;

	TF::Timer CzasRejestracji;
	uint8_t wer1=1,
			wer2=0,
			wer3=0;

	void init();
	void skladowaCzasu();
	//===================================================
	void ScreenMenager(uint8_t idEkranu);
	//===================================================
	void ShowTempLarge(int32_t value);
	void ShowTempSmall(int32_t value);
	void ShowTimeTempSmall(int32_t value);
	void ShowTimeScreen(int32_t value);
	void ShowBoolScreen(bool stan);
	void ShowFabryczne(bool stan);
	void ShowYesNo(bool stan);
	void ShowWersjaProgramu();
	void SmallText();
	//===================================================
	void EditInt32(int32_t &value);
	void EditBool(bool &stan);
	//===================================================
	void SetIkons(uint8_t id, bool clear = false );//todo
	void SetValue(bool save);
	void SleepScreen(uint8_t id);
	void ClearScreen();
	void exitScreen();
	void exitIconClear(bool exit);

	//===================================================
	//===================================================
};

#endif /* APP_SCREENS_EDITVALUE_H_ */
