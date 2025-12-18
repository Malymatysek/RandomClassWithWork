/*
 * RegistrationScreen.cpp
 *
 *  Created on: 7 gru 2018
 *      Author: Matys
 */

#include "RegistrationScreen.h"

#include "../L1Hardware/resources/font/CImgData.h"
#include "font.h"
#include <math.h>

#include "../L3Driver/SlaveCommDriver.h"
#include "../L5UI/libGUI/engine/ScreenMenager.h"
//#include <math.h>
RegistrationScreen::RegistrationScreen()
:
        clickCallback(this, &RegistrationScreen::buttonClickCallback)
{
///wzory matematyczne----------------------
/// x = Xp + cos(a)*r;
/// y = Yp + sin(a)*r;
///---------------------
///
///----------------------------------------
//	float stopnie;
//	float radiany = ( stopnie * M_PI ) / 180.0f;
//	float x , y;
//---
// punkt po środku ekranu x= 240 , y = 136
// działania:
//	x = 240 + cos(( stopnie * M_PI ) / 180.0f) * 50;
//	y = 136 + sin(( stopnie * M_PI ) / 180.0f) * 50;

    exit.setClickCallback(&clickCallback);

    for (int i = 0; i < 6; i++)
    {
        szalonaKropka[i].setPos(Point(0, 0));
        szalonaKropka[i].setImage(CImgData::IMG_FLAT_BALL);

        kontener[i].add(&szalonaKropka[i]);
        kontener[i].setSize(Size(6, 6));
        kontener[i].setPos(Point(240, 136));//480 x 272
        add(&kontener[i]);
    }
//    stopnie[0] = 0;
//    stopnie[1] = 60;
//    stopnie[2] = 120;
//    stopnie[3] = 180;
//    stopnie[4] = 240;
//    stopnie[5] = 300;

    stopnie[0] = 0;
    stopnie[1] = 30;
    stopnie[2] = 60;
    stopnie[3] = 90;
    stopnie[4] = 120;
    stopnie[5] = 150;

    backgroundbar.setVisible(false);
    textHeader.setText(CNapisy::IDT_REJESTRACJA_NOWEGO_MODULU);

    zegar.setCounterUnit(CTimer::COUNTER_SEK);
    zegar.start(15);

    time.setCounterUnit(CTimer::COUNTER_DSEK);
    time.start(2);

    exit.setSize(Size(480, 272));
    exit.setPos(Point(0, 0));

    napis.setSize(Size(480, 60));
    napis.setPos(Point(0, 70));
    napis.setAlign(CGraphicFont::AT_CENTER);
    napis.setText(CNapisy::IDT_REJESTRACJA);

    komunukat.setSize(Size(480, 30));
    komunukat.setPos(Point(0, 190));
    komunukat.setAlign(CGraphicFont::AT_CENTER);
    komunukat.setText(CNapisy::IDT_PROSZE_CZEKAC);

    anuluj.setSize(Size(100, 42));
    anuluj.setPos(Point(240 - 50, 220));
    anuluj.init(CNapisy::IDT_ANULUJ);
    anuluj.text.setY(10);
    anuluj.setClickCallback(&clickCallback);
    anuluj.background.setColor(Color::fromRGB(61, 134, 198));

    add(&exit);
    add(&napis);
    add(&komunukat);
    add(&anuluj);

}
void RegistrationScreen::krecenie()
{
    if (stop)
    {
        for (int i = 0; i < 6; i++)
        {
            if (stopnie[i] > 356)
            {
                stopnie[i] = 0;
            }
            else
            {
                radiany = (stopnie[i] * 3.14f) / 180.0f;
                x = 240 + cos(radiany) * fala[i];
                y = 146 + sin(radiany) * fala[i];

                kontener[i].setPos(Point((int16_t) x, (int16_t) y));
                stopnie[i] += 4;
            }
            if ((int) stopnie[i] % 10 == 0)
            {
                if (fala[i] == 20)
                    zmiana[i] = false;
                if (fala[i] == 8)
                    zmiana[i] = true;

                if (zmiana[i])
                {
                    fala[i]++;
                }
                else
                {
                    fala[i]--;
                }
            }
        }
    }
}
void RegistrationScreen::animacja(uint8_t pixel, uint8_t i)
{
	radiany = (stopnie[i] * 3.14f) / 180.0f;
	x = 240 + cos(radiany) * 20/*fala[i]*/;
	y = 146 + sin(radiany) * 20/*fala[i]*/;

	kontener[i].setPos(Point((int16_t) x, (int16_t) y));
	stopnie[i] += pixel;
}

void RegistrationScreen::dobijanie()
{
	for (int i = 0; i < 6; i++)
	{
		if (stopnie[i] > 230 && stopnie[i] < 320)
		{
			state = SLOW;
		}
		else if (stopnie[i] > 140 && stopnie[i] < 230) //
		{
			state = NAKURWIATOR;
		}
		else if (stopnie[i] > 60 && stopnie[i] < 140)
		{
			state = FAST;
		}
		else if (stopnie[i] > 0 && stopnie[i] < 60)
		{
			state = MEDIUM;
		}
		else
		{
			state = MEDIUM;
		}
		switch (state)
		{
		case SLOW:
			animacja(1, i);
			break;

		case MEDIUM:
			animacja(4, i);
			break;

		case FAST:
			animacja(5, i);
			break;
		case NAKURWIATOR:
			animacja(6, i);
			break;
		}
		if (stopnie[i] >= 360)
		{
			stopnie[i] = 0;
		}
	}
}
void RegistrationScreen::loop(uint32_t t)
{

//    krecenie();
    dobijanie();
    if (RS.editType == REJESTRACJA_RS ?
                                        Driver::getSlaveCommDriver()->isRegistrationComplete() :
                                        Driver::getRemoteSensor()->isRegistered())
    {
        stop = false;

        komunukat.setText(CNapisy::IDT_REJESTRACJA_MODULU_PRZEBIEGLA_POMYSLNIE);
        anuluj.text.setText(CNapisy::IDT_OK);
        anuluj.text.setColor(Color::green());
        switch (RS.editType)
        {
            case REJESTRACJA_RS:
                Driver::getSlaveCommDriver()->stopRegistration();
            break;
            case REJESTRACJA_CZUJNIKA_TEMP:
                Driver::getRemoteSensor()->setRegistration(false);
//                Driver::getRemoteSensor()->getDeviceNumber();
            break;
            default:
                break;
        }
    }
    else
    {
        if (zegar.isZero())
        {
            stop = false;
            komunukat.setText(CNapisy::IDT_BLAD_REJESTRACJI_MODULU);
            anuluj.text.setText(CNapisy::IDT_WYJSCIE);
            anuluj.text.setColor(Color::red());
            switch (RS.editType)
            {
                case REJESTRACJA_RS:
                    Driver::getSlaveCommDriver()->stopRegistration();
                break;
                case REJESTRACJA_CZUJNIKA_TEMP:
                    Driver::getRemoteSensor()->setRegistration(false);
                break;
                default:
                    break;
            }
        }
    }
}

void RegistrationScreen::applyTheme(Theme* t)
{
    ScreenLayout::applyTheme(t);
    ScreenLayoutTheme* lay = &t->screenLayout;
    napis.setColor(lay->textColor);
    napis.setFont(lay->font24_L);

    komunukat.setColor(lay->textColor);
    komunukat.setFont(lay->font11_SE);

    anuluj.text.setFont(lay->font14_B);
    anuluj.text.setColor(Color::white());

    buttonBackground.background = lay->textColorpress2;
    buttonBackground.textColor = lay->textColor180;
    anuluj.setAppearanceParams(buttonBackground, Selectable::SELECTED);

    buttonBackground.background = lay->textColor2;
    buttonBackground.textColor = lay->textColor180;
    anuluj.setAppearanceParams(buttonBackground, Selectable::NOT_SELECTED);

    for (int i = 0; i < 6; i++)
    {
        szalonaKropka[i].setColorAndAlpha(lay->textColor);
    }
}
void RegistrationScreen::initParams(void * paramPtr, int paramSize)
{
    SRegistration mode;
    mode = *(SRegistration*) paramPtr;

    RS.editType = mode.editType;

    switch (RS.editType)
    {
        case REJESTRACJA_RS:
            Driver::rs_init();
            Driver::getSlaveCommDriver()->startRegistration();
        break;
        case REJESTRACJA_CZUJNIKA_TEMP:
            Driver::getRemoteSensor()->setRegistration(true);
        break;
        default:
            break;
    }

}
void RegistrationScreen::internalInit()
{

}
void RegistrationScreen::buttonClickCallback(void* caller)
{
    if (caller == &anuluj)
    {
        Driver::getSlaveCommDriver()->stopRegistration();
        Driver::getRemoteSensor()->setRegistration(false);
        ScreenMenager::getInstance()->setupScreenPop();
    }
    if (caller == &exit)
    {
        Driver::getSlaveCommDriver()->stopRegistration();
        Driver::getRemoteSensor()->setRegistration(false);
    }
}
