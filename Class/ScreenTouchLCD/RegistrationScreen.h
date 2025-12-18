/*
 * RegistrationScreen.h
 *
 *  Created on: 7 gru 2018
 *      Author: Matys
 */

#ifndef DIALOGS_REGISTRATIONSCREEN_H_
#define DIALOGS_REGISTRATIONSCREEN_H_

#include "Driver.h"
#include <stdint.h>
#include "SlaveCommDriver.h"
#include "TouchField.h"
#include "ScreenLayout.h"
#include "TextButton.h"

class RegistrationScreen: public ScreenLayout
{
protected:

	Callback<RegistrationScreen> clickCallback;

public:

struct	SRegistration
{
	uint8_t editType;
	bool statusRejestracji;
}RS;



	RegistrationScreen();
	void loop(uint32_t t);
	void applyTheme(Theme* t);
	void initParams(void * paramPtr, int paramSize);
	void internalInit();
private:

enum
{
	REJESTRACJA_RS = 0 ,
	REJESTRACJA_CZUJNIKA_TEMP = 1
};
enum
{
	SLOW,
	MEDIUM,
	FAST,
	NAKURWIATOR,

} state = SLOW;
	bool stop = true;
	TextButton anuluj;
	TextField napis;
	TextField komunukat;
	TouchField exit;

	Image szalonaKropka[6];
	Container kontener[6];

	CTimer time,zegar;


	uint8_t fala[6]={20,20,20,20,20,20};
	bool zmiana[6];
	float stopnie[6];
	float radiany=0;
	float x=0 , y=0;
	bool wlacznik=1;

	TextButton::AppearanceParams buttonBackground;

	void krecenie();
	void dobijanie();
//	void warunki();
	void animacja(uint8_t pixel, uint8_t i);
	void buttonClickCallback(void* caller);
};

#endif /* DIALOGS_REGISTRATIONSCREEN_H_ */
