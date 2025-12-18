/*
 * digEditMInMax.cpp
 *
 *  Created on: 11 sty 2022
 *      Author: Matys
 */

#include "digEditMinMax.h"

TEditMinMax::TEditMinMax():TScreen()
{
}
bool TEditMinMax::run(bool typ)
{
	int16_t value ;

	value = typ ? // MIN -> 0   MAX -> 1
			DeviceVariable::EEP_setPointTemperatureMax.getValue() :
			DeviceVariable::EEP_setPointTemperatureMin.getValue();

	bool saveValue = false;
	bool goToNextDlg = false;

	UIManager::getLcd()->SmallGlyphsOff();
	UIManager::getLcd()->TimeGlyphsOff();
	UIManager::getLcd()->clerIcon();

	while(!exit)
	{
		loop();
		checkForExit();

		if (UIManager::getInstance()->getPlusKey()->getImpulse())
		{
			bool max = typ == 0 ?
			DeviceVariable::EEP_setPointTemperatureMax.getValue() <= value
			: value >= 350;

			if(!max) value++; //max 35 stopni lub m

			blink = false;
			blinkTimer.start(SHOW_TIME_AFTER_EDIT);
		}
		else if (UIManager::getInstance()->getMinusKey()->getImpulse())
		{
			bool min = typ == 1 ?
			DeviceVariable::EEP_setPointTemperatureMin.getValue() >= value
			: value <= 50;

			if(!min) value--; //min 5 stopni lub min

			blink = false;
			blinkTimer.start(SHOW_TIME_AFTER_EDIT);
		}
		else if (UIManager::getInstance()->getMenuKey()->getKeyPressed())
		{
			goToNextDlg = true;
			exit = true;
			saveValue = true;
		}
		else if (UIManager::getInstance()->getExitKey()->getKeyPressed())
		{
			saveValue = true;
			exit = true;
		}
		checkBlink();
		typ ? UIManager::getLcd()->ikon(1) : UIManager::getLcd()->ikon(2);

		if (blink)
		{
			UIManager::getLcd()->putLargeGlyphs(LCD_SIGN_EMPTY, LCD_SIGN_EMPTY, LCD_SIGN_EMPTY, false,false);
		}
		else
		{
			UIManager::getInstance()->showTemp(value,0,500,true,true,false);
		}
		if (saveValue)
		{
			typ
			?	DeviceVariable::EEP_setPointTemperatureMax.setValue(value)
			:   DeviceVariable::EEP_setPointTemperatureMin.setValue(value);
			UIManager::getLcd()->clerIcon();
		}
		if(exit) UIManager::getLcd()->clerIcon();
	}
	return goToNextDlg;
}
