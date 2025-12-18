/*
 * ScreenMenager.h
 *
 *  Created on: 17 lis 2020
 *      Author: matys
 */

#ifndef APP_SCREENS_SCREENMENAGER_H_
#define APP_SCREENS_SCREENMENAGER_H_

#include "parameters/ParametersNormal.h"
#include "Screens.h"

class ScreenMenager
{
public:
	ScreenMenager();

	static bool RegistrationScreen		(bool next, bool active, bool edit );
	static bool FastoryReset			(bool next, bool active, bool edit );
	static bool CalibrationSensor		(bool next, bool active, bool edit );
	static bool CalibtationFloor		(bool next, bool active, bool edit );
	static bool SetTargetTemperatur		(bool next, bool active, bool edit );
	static bool SetTimeTargetTemperatur	(bool next, bool active, bool edit );
	static bool SetLockKey				(bool next, bool active, bool edit );
	static bool Werjsa					(bool next, bool active, bool edit );
	//------Dodatkowe--------------------------------------------------------------------------------
	static bool UstawieniaGodziny		(bool next, bool active, bool edit );
	static bool ustawieniaMinuty		(bool next, bool active, bool edit );

private:
	//todo testowo
	static bool onOff;
	static bool onOff_prev;

	//todo  testowo
	static int32_t value;
	static int32_t value_prev;
	static int32_t targetTemp_prev;

	static ScreenMenager instance;
public:
	static ScreenMenager* getInstance()
	{
		return &instance;
	};
};

#endif /* APP_SCREENS_SCREENMENAGER_H_ */
