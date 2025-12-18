/*
 * mainScreen.h
 *
 *  Created on: 15-01-2016
 *      Author: jarek
 */

#ifndef MAINSCREEN_H_
#define MAINSCREEN_H_

#include "stdint.h"

#include "../controllers/ParametrComunikation.h"
#include "TScreen.h"
#include "tf/tierx/Timer.h"
#include "controllers/Communication.h"
#include "lib/UIManager/UIManager.h"
#include "ScreenMenager.h"
class TMainScreen : public TScreen
{
public:
	static Device *device;
	static UIManager *uiManager;
	static LcdController *lcdManager;
	static ScreenMenager *screenMenager;
	static ParametrComunikation *parametrComunikation;
//	static const uint16_t HOLD_KEY_TIME = 100;
	static const uint16_t HOLD_KEY_TIME = 1000;
private:
	typedef enum TMainValueType
	{
		TMVT_NULL = 0,
		TMVT_ROOM_TEMP = 1,
		TMVT_FLOOR_TEMP = 2,
		TMVT_HUMIDITY = 3,

		TMVT_COUNT
	};
enum RodzajPrzycisku
{
	KLIK = 0,
	PRESS = 1
};
	bool locked_perv;
	bool warmedRoom_prev;
	uint8_t trybPracy_prev;

	uint8_t icons;
	uint8_t icons_perv;

	uint16_t minuty;
	uint16_t minuty_perv;

	uint16_t mainValue;
	uint16_t mainValue_perv;

	uint16_t secondValue;
	uint16_t secondValue_perv;

	TMainValueType mainValueType;

	uint16_t getMainValue();

	void timerOFF();

	bool backKeyEventCompleted = 0;
	bool exitKeyEventCompleted = 0;
	bool menuKeyEventCompleted = 0;

	uint16_t firstScreen = 0;
	uint16_t firstScreen_perv = 0;

	uint16_t secondScreen = 0;
	uint16_t secondScreen_perv = 0;

	uint16_t thirdScreen = 0;
	uint16_t thirdScreen_perv = 0;

	uint8_t   clickStartedFlag = 0;
	void odswierzanieIkon();
	void FirstScreenTime(uint16_t value, bool active = true);
	void SecondScreenTemp(uint16_t value, bool active = true);
	void ThirdScreenTargetTemp(uint16_t value, bool active = true);
	void setTime();
	void ikonLocked();
	void heatCoolStatus();
	void handWork();
	bool screen;
	bool redraw;

	TF::Timer menuKeyHoldTimer;
	TF::Timer exitKeyHoldTimer;
	TF::Timer interuptKeyHoldTimer;
	TF::Timer lockTimer;
public:
	TMainScreen();
	void run();
};


#endif /* MAINSCREEN_H_ */
