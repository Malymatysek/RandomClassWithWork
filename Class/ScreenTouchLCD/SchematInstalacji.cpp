/*
 * SchematInstalacji.cpp
 *
 *  Created on: 27 lis 2018
 *      Author: Matys
 */
#include "ScreenMenagerApp.h"
#include "SchematInstalacji.h"

#include "../L4/CHelper.h"
#include "SlaveCommDriver.h"
#include "CTextResources.h"
#include "CImgData.h"
//#include "helper.h"

//#include <new>
 int16_t SchematInstalacji::value[];

void SchematInstalacji::wyswanie()
{
//Is okej
	if(Down)
	{
	if(posDown<=272)
	{
		posDown += 17;
//			this->setPos(Point(0, 0));
//			this->setSize(Size(480, 36 + posDown));

	this->setPos(Point(0, 272-posDown));
	this->setSize(Size(480,272));
	}
	else
	{
		this->setPos(Point(0, 0));
		this->setSize(Size(480,272));
		Down = false;
		posDown = 0;

	}
	}

}


SchematInstalacji::SchematInstalacji():
clickCallback(this, &SchematInstalacji::buttonClickCallback)
{

	aktywneZawory = 1;
	//todo vv

	podklad.setSize(Size(478,242-36));
	podklad.setPos(Point(1,36));
	podklad.setColor(Color::fromARGB(61, 255, 255, 255));
//	add(&podklad);

	ScreenLayout::MainScreen(1);//todo
	ButtonMenu.setClickCallback(&clickCallback);
	ButtonSwitchScreen.setClickCallback(&clickCallback);
	ButtonSwitchScreen.background.setColor(Color::fromARGB(31, 255, 255, 255));

	lockSwype.setCounterType(CTimer::COUNTER_DSEK);
	lockSwype.start(5);

//-------
	setTouchable(true);
	text = CCommSharedData::trybPracy.getData();

	int szerokosc = 48;
	int wysokosc = 27;

	pompaImage[0] = CImgData::IMG_INSTALACJA_I3_POMPA_1;
	pompaImage[1] = CImgData::IMG_INSTALACJA_I3_POMPA_1;
	pompaImage[2] = CImgData::IMG_INSTALACJA_I3_POMPA_2;
	pompaImage[3] = CImgData::IMG_INSTALACJA_I3_POMPA_3;
	pompaImage[4] = CImgData::IMG_INSTALACJA_I3_POMPA_4;

	trybypracy[0] = CNapisy::IDT_OGRZEWANIE_DOMU;
	trybypracy[1] = CNapisy::IDT_PRIORYTET_BOJLERA;
	trybypracy[2] = CNapisy::IDT_POMPY_ROWNOLEGLE;
	trybypracy[3] = CNapisy::IDT_TRYB_LETNI;

	timer.setCounterUnit(CTimer::COUNTER_DSEK);
	timer.start(20); //timer
	timer2.setCounterUnit(CTimer::COUNTER_SEK);
	timer2.start(2);

	blue.setSize(160, 3);
	blue.setX((480 - 160) / 2);
	blue.setY(235-12);
	blue.setColor(Color::fromRGB(61, 134, 254));
	add(&blue);

	red.setSize(110, 3);
	red.setX((480 - 110) / 2 + 10);
	red.setY(165-12);
	red.setColor(Color::red());
	add(&red);

	//alarmy
	Driver::alarmInfoKey ?
			ButtonAlarms.setVisible(true)
		  : ButtonAlarms.setVisible(false);

	ButtonAlarms.setClickCallback(&clickCallback);

Init();
selekcjaElementow();
rozmieszczenie(aktywneZawory);
setText(text);

strcat(buforTryb, ": ");
strcat(buforTryb, buforPracy);
TrybPracy.setBuffer(buforTryb, sizeof(buforTryb)); //todo
TrybPracy.print(buforTryb);

	Down = true;
}
void SchematInstalacji::rozmieszczenie(int16_t iloscElementow)
{
	int y =12;

	ilosckolumn = screen / (iloscElementow+3);

	for (int i = 1; i < iloscElementow +1; i++)
	{
		elementSchematu[i].setPos(Point(((i+1)*ilosckolumn)  -36  ,68 -y));
	}

	if (iloscElementow == 5)
	{
		elementSchematu[1].setPos(Point(120 -30  -36,68-y));
		elementSchematu[2].setPos(Point(180 -20  -36,68-y));
		elementSchematu[3].setPos(Point(240 -10  -36,68-y));
		elementSchematu[4].setPos(Point(300 +0   -36,68-y));
		elementSchematu[5].setPos(Point(360 +10  -36,68-y));
	}

	pierwszyElement.setPos(Point(elementSchematu[1].getPos().x1   -54  , 159-y));
	if(solar.isVisible())
	{
		ostatniElement.setVisible(false);//todo
		solarBuf.setPos(Point(elementSchematu[iloscElementow].getPos().x1    +34 , 64-y));
	}
	else
	{
	ostatniElement.setPos(Point(elementSchematu[iloscElementow].getPos().x1    +54 , 146-y));
	}
}
void SchematInstalacji::Init()
{
//tryby pracy
	TrybPracy.setSize(Size( 480 , 40 ));
	TrybPracy.setPos(Point( 0 , 40  -3) ) ;
	TrybPracy.setAlign(CGraphicFont::AT_CENTER);
	TrybPracy.setColor(Color::black());
	CTextResources::copyTextToBuffer(buforTryb,CNapisy::IDT_TRYB_PRACY, sizeof(buforTryb));
//zbiornik
	tlo[0].setSize(Size(37,11));
	tlo[0].setPos(Point(52,58+5));
	tlo[0].setColor(Color::fromARGB(121, 255, 255, 255));

	pierwszyElement.setPos(Point(0,0));
	pierwszyElement.setSize(Size(91,95));

	zbiornik.setImage(CImgData::IMG_INSTALACJA_I3_ELEMENTY_INST_34);
//text
	zbiornikTemp.setSize(50,25);
	zbiornikTemp.setPos(12,40);//todo
	zbiornikTemp.setAlign(CGraphicFont::AT_LEFT);

	tempPowrotu.setSize(50,25);
	tempPowrotu.setPos(12,68);//todo
	tempPowrotu.setAlign(CGraphicFont::AT_LEFT);

	pierwszyElement.add(&zbiornik);
//	pierwszyElement.add(&tlo[0]);
	pierwszyElement.add(&zbiornikTemp);
	pierwszyElement.add(&tempPowrotu);
//	add(&pierwszyElement);
//zawory
	for (int i = 1; i < 6; i++)
	{
		tlo[i].setSize(Size(37,24));
		tlo[i].setPos(Point(33,12));
		tlo[i].setColor(Color::fromARGB(121, 255, 255, 255));

		zawory[i].setImage(CImgData::IMG_INSTALACJA_I3_ELEMENTY_INST_32);
		zawory[i].setPos(Point(0, 0));

		elementSchematu[i].setVisible(false);
		elementSchematu[i].setPos(Point(0,0));
		elementSchematu[i].setSize(Size(74,174));
//anime
		pompaZawor[i].setPos(Point(7,39));
		pompaZawor[i].setImage(CImgData::IMG_INSTALACJA_I3_POMPA_1);

//text
		wykrzyknik[i].setSize(25, 25);
		wykrzyknik[i].setPos(22, 9);
		wykrzyknik[i].setPrintCase(CGraphicFont::PR_UPPER);
		wykrzyknik[i].setAlign(CGraphicFont::AT_LEFT);
		snprintf(bufforWyk, sizeof(bufforWyk), "!");
		wykrzyknik[i].setBuffer(bufforWyk, sizeof(bufforWyk));
		wykrzyknik[i].print("%s", bufforWyk);
		wykrzyknik[i].setVisible(false);

		zaworyTemp[i].setSize(50,25);
		zaworyTempZadana[i].setSize(50,25);
		zaworyOtwarciePompy[i].setSize(50,25);

		zaworyTemp[i].setPos(33,7);
		zaworyTempZadana[i].setPos(33,20);//todo
		zaworyOtwarciePompy[i].setPos(33,60);

		zaworyTemp[i].setAlign(CGraphicFont::AT_LEFT);
		zaworyTempZadana[i].setAlign(CGraphicFont::AT_LEFT);
		zaworyOtwarciePompy[i].setAlign(CGraphicFont::AT_LEFT);


		ButtonZadanaZawor[i].setPos(Point(33,7));
		ButtonZadanaZawor[i].setSize(Size(50,50));
		ButtonZadanaZawor[i].setClickCallback(&clickCallback);

		elementSchematu[i].add(&zawory[i]);
		elementSchematu[i].add(&tlo[i]);
		elementSchematu[i].add(&ButtonZadanaZawor[i]);
		elementSchematu[i].add(&zaworyTemp[i]);
		elementSchematu[i].add(&zaworyTempZadana[i]);
		elementSchematu[i].add(&wykrzyknik[i]);
		elementSchematu[i].add(&zaworyOtwarciePompy[i]);
		elementSchematu[i].add(&pompaZawor[i]);
		add(&elementSchematu[i]);
	}

	add(&pierwszyElement);

//kociolCW
	pompaBoiler.setPos(10,13);
	pompaBoiler.setImage(CImgData::IMG_INSTALACJA_I3_POMPA_1);

	kociolCw.setImage(CImgData::IMG_INSTALACJA_I3_ELEMENTY_INST_38);
	ostatniElement.setPos(Point(0,0));
	ostatniElement.setSize(Size(76,112));
	ostatniElement.add(&kociolCw);
//text
	kociolCwTemp.setSize(50,25);
	kociolCwTempZadana.setSize(50,25);

	kociolCwTemp.setPos(32,10);
	kociolCwTempZadana.setPos(32,25);

	kociolCwTemp.setAlign(CGraphicFont::AT_LEFT);
	kociolCwTempZadana.setAlign(CGraphicFont::AT_LEFT);

	ButtonZadanaKociolCw.setSize(Size(50,50));
	ButtonZadanaKociolCw.setPos(Point(32,5));
	ButtonZadanaKociolCw.setClickCallback(&clickCallback);

	ostatniElement.add(&ButtonZadanaKociolCw);
	ostatniElement.add(&kociolCwTemp);
	ostatniElement.add(&kociolCwTempZadana);
	ostatniElement.add(&pompaBoiler);
	add(&ostatniElement);
//solar
	solarBuf.setPos(Point(0,0));
	solarBuf.setSize(Size(111,189));
	solar.setImage(CImgData::IMG_INSTALACJA_I3_ELEMENTY_INST_39);
	solar.setPos(0,0);


	solartemp.setPos(32, 10);
	solartemp.setSize(50, 25);
	solartemp.setAlign(CGraphicFont::AT_LEFT);

	ButtonSolarTemp.setSize(Size(50, 50));
	ButtonSolarTemp.setPos(Point(32, 5));
	ButtonSolarTemp.setClickCallback(&clickCallback);

	solarBuf.add(&solar);
	solarBuf.add(&solartemp);
	solarBuf.add(&ButtonSolarTemp);
	solarBuf.setVisible(false);
	add(&solarBuf);
	//todo

//-----------


	add(&TrybPracy);
}
void SchematInstalacji::selekcjaElementow()
{
//	aktywneZawory=0;
	for(int i = 1 ; i < CCommSharedData::ILOSC_ZAWOROW + 1;i++)
	{
		if(CCommSharedData::zawory[i-1].typZaworu == 1 )///zawor CO
		{
			zawory[i].setImage(CImgData::IMG_INSTALACJA_I3_ELEMENTY_INST_32 );
	        pompaZawor[i].setPos(Point(7,39));
	        zaworyOtwarciePompy[i].setPos(33,60);
	        zaworyTempZadana[i].setPos(33,20);//todo
	        zaworyTemp[i].setVisible(true);
            tlo[i].setVisible(true);
            ButtonZadanaZawor[i].setPos(Point(33,7));


		}
		else if(CCommSharedData::zawory[i-1].typZaworu == 2)//zawor podlogowy
		{
			zawory[i].setImage(CImgData::IMG_INSTALACJA_I3_ELEMENTY_INST_33 );
	        pompaZawor[i].setPos(Point(7,39));
	        zaworyOtwarciePompy[i].setPos(33,60);
	        zaworyTempZadana[i].setPos(33,20);//todo
	        zaworyTemp[i].setVisible(true);
            tlo[i].setVisible(true);
            ButtonZadanaZawor[i].setPos(Point(33,7));


		}
		else if (CCommSharedData::zawory[i-1].typZaworu == 3)//ochrona powrotu
		{
		    zawory[i].setImage(CImgData::IMG_INSTALACJA_I3_ELEMENTY_INST_31 );
			pompaZawor[i].setPos(Point(20,161)); 	///poprawki pozycji
			zaworyOtwarciePompy[i].setPos(Point(16,139));
			zaworyTempZadana[i].setPos(Point(16,126));
			zaworyTemp[i].setVisible(false);
			tlo[i].setVisible(false);
			ButtonZadanaZawor[i].setPos(Point(16,126));
		}
	}
	if (!CCommSharedData::zawory[0].zadanaZaworu.getData() == 0)
	{
		elementSchematu[1].setVisible(true);
		aktywneZawory = 1;

		red.setSize(110,3);
		red.setX((480-110)/2 +10);
		blue.setSize(160,3);
		blue.setX((480-160)/2);

	}
	if (!CCommSharedData::zawory[1].zadanaZaworu.getData() == 0)
	{
		elementSchematu[2].setVisible(true);
		aktywneZawory = 2;

		red.setSize(200,3);
		red.setX((480-200)/2 +10);
		blue.setSize(200,3);
		blue.setX((480-200)/2);
	}
	if (!CCommSharedData::zawory[2].zadanaZaworu.getData() == 0)
	{
		elementSchematu[3].setVisible(true);
		aktywneZawory = 3;

		red.setSize(270,3);
		red.setX((480-270)/2 +10);
		blue.setSize(270,3);
		blue.setX((480-270)/2);
	}
	if (!CCommSharedData::zawory[3].zadanaZaworu.getData() == 0)
		{
			elementSchematu[4].setVisible(true);
			aktywneZawory = 4;

			red.setSize(360, 3);
			red.setX((480 - 360) / 2 + 6);
			blue.setSize(360, 3);
			blue.setX((480 - 360) / 2);
		}
	if (!CCommSharedData::zawory[4].zadanaZaworu.getData() == 0)
		{
			elementSchematu[5].setVisible(true);
			aktywneZawory = 5;

			red.setSize(370,3);
			red.setX((480-370)/2 -10);
			blue.setSize(384,3);
			blue.setX((480-384)/2);
		}
//todo zmieniono odnosniki do danych solara...trzeba wyciagac ze CCommSharedData::styk dla stykow gdzie typ algorytmu = EP_POMPA_SOLARA i EP_ZAWOR_SOLAR
//	if (!CCommSharedData::aktualnaTemperaturaSolara == 0)
//	{
//		solarBuf.setVisible(true);
//	}
//	else
	{
		solarBuf.setVisible(false);
	}

}
void /*int16_t*/ SchematInstalacji::getIloscZaworow()
{
//	int16_t value[5] ={0,0,0,0,0};

	if( CCommSharedData::zawory[0].numerZaworu != 0 )value[0]=1;
	if( CCommSharedData::zawory[1].numerZaworu != 0 )value[1]=2;
	if( CCommSharedData::zawory[2].numerZaworu != 0 )value[2]=3;
	if( CCommSharedData::zawory[3].numerZaworu != 0 )value[3]=4;
	if( CCommSharedData::zawory[4].numerZaworu != 0 )value[4]=5;
//	for(int i = 1 ; i < 6 ; i ++)
//	{
//		if( CCommSharedData::zawory[i].numerZaworu != 0 )
//		{
//			value++ ;
//		}
//	}

//	return value;
}
void SchematInstalacji::animacjaPracyPompy()
{
	if (CCommSharedData::pracaPompyCwu)
	{
			if (cwoIndeks == 5)
			{
				cwoIndeks = 0;
			}
			else
			{
				pompaBoiler.setImage(pompaImage[cwoIndeks]);
				cwoIndeks++;
			}
	}
	for (int i = 1; i < CCommSharedData::ILOSC_ZAWOROW + 1; i++)
	{
		if (CCommSharedData::zawory[i-1].pracaPompy )
		{
				if (zaworIndex[i] == 4)
				{
					zaworIndex[i] = 0;
				}
				else
				{
					pompaZawor[i].setImage(pompaImage[zaworIndex[i]]);
					zaworIndex[i]++;
				}
		}
		if (timer2.isZero())
		{
			if (CCommSharedData::zawory[i - 1].obiegZalaczony.getData() == 0)
			{
				if (wykrzyknik[i].isVisible())
				{
					wykrzyknik[i].setVisible(false);
				}
				else
				{
					wykrzyknik[i].setVisible(true);
				}
			}
			else
			{
				wykrzyknik[i].setVisible(false);
			}
		}
	}
	if (timer2.isZero()) timer2.start(1);
}
void SchematInstalacji::wyswietlanieTemperatur()
{
//	if ( !text == CCommSharedData::trybPracy.getData() )
	{
		CTextResources::copyTextToBuffer(buforTryb, CNapisy::IDT_TRYB_PRACY,		sizeof(buforTryb));
		text = CCommSharedData::trybPracy.getData();
		setText(text);
		strcat(buforTryb, ": ");
		strcat(buforTryb, buforPracy);
		TrybPracy.setBuffer(buforTryb, sizeof(buforTryb));
		TrybPracy.print(buforTryb);
	}

	if(CCommSharedData::aktualnaTemperaturaCo<0)	snprintf(buforzbiornikTemp, sizeof(buforzbiornikTemp), "--°C");
		else
		snprintf(buforzbiornikTemp, sizeof(buforzbiornikTemp), "%i°C", CCommSharedData::aktualnaTemperaturaCo/10);
		zbiornikTemp.setBuffer(buforzbiornikTemp, sizeof(buforzbiornikTemp));
		zbiornikTemp.print("%s", buforzbiornikTemp);

		snprintf(buforPowrotu, sizeof(buforPowrotu), "%i°C", CCommSharedData::aktualnaTemperaturaPowrotu /10);
		tempPowrotu.setBuffer(buforPowrotu,sizeof(buforPowrotu ));
		tempPowrotu.print("%s",buforPowrotu);


	if(CCommSharedData::aktualnaTemperaturaCwu<0)	snprintf(buforzbiornikTemp, sizeof(buforzbiornikTemp), "--°C");
		else
		snprintf(buforKociolCWTemp, sizeof(buforKociolCWTemp), "%i°C", CCommSharedData::aktualnaTemperaturaCwu/10);

		kociolCwTemp.setBuffer(buforKociolCWTemp, sizeof(buforKociolCWTemp));
		kociolCwTemp.print("%s", buforKociolCWTemp);

	if(CCommSharedData::zadanaCwu<0)	snprintf(buforzbiornikTemp, sizeof(buforzbiornikTemp), "--°C");
		else
		 snprintf(buforKociolCWTempZadana, sizeof(buforKociolCWTempZadana), "%i°C", CCommSharedData::zadanaCwu.getData());
		kociolCwTempZadana.setBuffer(buforKociolCWTempZadana, sizeof(buforKociolCWTempZadana));
		kociolCwTempZadana.print("%s", buforKociolCWTempZadana);

	//zawory
		for (int i = 1; i < CCommSharedData::ILOSC_ZAWOROW + 1; i++)
		{
	//Temp Zaworu

			if(CCommSharedData::zawory[i-1].aktualnaTemperaturaZaworu<0)	snprintf(bufforTemp[i], sizeof(bufforTemp[i]), "--°C");
			else snprintf(bufforTemp[i], sizeof(bufforTemp[i]), "%i°C", CCommSharedData::zawory[i-1].aktualnaTemperaturaZaworu/10);

			zaworyTemp[i].setBuffer(bufforTemp[i], sizeof(bufforTemp[i]));
			zaworyTemp[i].print("%s", bufforTemp[i]);


	//Temp Zadana Zaworu °C
			snprintf(bufforTempZadama[i], sizeof(bufforTempZadama[i]), "%i°C", CCommSharedData::zawory[i-1].zadanaZaworu.getData());
			zaworyTempZadana[i].setBuffer(bufforTempZadama[i], sizeof(bufforTempZadama[i]));
			zaworyTempZadana[i].print("%s", bufforTempZadama[i]);


	//Procenty
			snprintf(bufforProcent[i], sizeof(bufforProcent[i]), "%i%%", CCommSharedData::zawory[i-1].stopienOtwrcia);
			zaworyOtwarciePompy[i].setBuffer(bufforProcent[i], sizeof(bufforProcent[i]));
			zaworyOtwarciePompy[i].print("%s", bufforProcent[i]);

		}

}
void  SchematInstalacji::setText(uint16_t id )
{
switch(id)
{
case 0:
    CTextResources::copyTextToBuffer(buforPracy,CNapisy::IDT_OGRZEWANIE_DOMU, sizeof(buforPracy));
	break;
case 1:
	 CTextResources::copyTextToBuffer(buforPracy,CNapisy::IDT_PRIORYTET_BOJLERA, sizeof(buforPracy));
	break;
case 2:
	 CTextResources::copyTextToBuffer(buforPracy,CNapisy::IDT_POMPY_ROWNOLEGLE, sizeof(buforPracy));
	break;
case 3:
	 CTextResources::copyTextToBuffer(buforPracy,CNapisy::IDT_TRYB_LETNI, sizeof(buforPracy));
	break;
default:
	 CTextResources::copyTextToBuffer(buforPracy,CNapisy::IDT_BRAK_KOMUNIKACJI, sizeof(buforPracy));
	break;
}

}
void SchematInstalacji::loop(uint32_t t)
{
	if(lockSwype.isZero() && Down)
	{
	Down=false;
	}

	animacjaPracyPompy();
	wyswietlanieTemperatur();
////
//	aktywneZawory = getIloscZaworow();
//
//	if(aktywneZawory!=aktywneZawory_prv)
//	{
//		aktywneZawory_prv = aktywneZawory;
//		selekcjaElementow();
//		rozmieszczenie(aktywneZawory);
//	}

	CCommSharedData::alarm != 0 ? ButtonAlarms.setVisible(true) : ButtonAlarms.setVisible(false);

	if (CCommSharedData::minuta != minuta)
	{
		minuta = CCommSharedData::minuta;
		odswierzanie(CCommSharedData::godzina, CCommSharedData::minuta,CCommSharedData::dzienTygodnia);


		selekcjaElementow();
		rozmieszczenie(aktywneZawory);
	}
	Driver::alarmInfoKey != 0 ?
			ButtonAlarms.setVisible(true)
		  : ButtonAlarms.setVisible(false);
}
void SchematInstalacji::applyTheme(Theme* t)
{
	ScreenLayout::applyTheme(t);
	ScreenLayoutTheme* lay = &t->screenLayout;

	zbiornikTemp.setColor(Color::black());
	zbiornikTemp.setFont(lay->font11_SE);

	tempPowrotu.setColor(Color::blue());
	tempPowrotu.setFont(lay->font11_SE);

	TrybPracy.setColor(lay->textColor);
	TrybPracy.setFont(lay->font11_SE);

	TP.setColor(lay->textColor);
	TP.setFont(lay->font14_B);

	kociolCwTemp.setColor(Color::black());
	kociolCwTemp.setFont(lay->font11_SE);

	kociolCwTempZadana.setColor(Color::red());
	kociolCwTempZadana.setFont(lay->font11_SE);

	for (int i = 1; i < 6; i++)
	{
		wykrzyknik[i].setColor(lay->textColor);
		wykrzyknik[i].setFont(lay->font14_B);

		zaworyTemp[i].setColor(Color::black());
		zaworyTemp[i].setFont(lay->font11_SE);

		zaworyTempZadana[i].setColor(Color::red());
		zaworyTempZadana[i].setFont(lay->font11_SE);

		zaworyOtwarciePompy[i].setColor(lay->textColor);
		zaworyOtwarciePompy[i].setFont(lay->font11_SE);
	}

	buttonThem.background = lay->buttonBackgroundPress;
	buttonThem.imageColor = lay->textColor;
	buttonThem.textColor = lay->textColor;

	ButtonSwitchScreen.setAppearanceParams(buttonThem,Selectable::SELECTED);

	buttonThem.background = lay->buttonBackground;
	buttonThem.imageColor = lay->textColor;
	buttonThem.textColor = lay->textColor;

	ButtonSwitchScreen.setAppearanceParams(buttonThem,Selectable::NOT_SELECTED);
}
void SchematInstalacji::initParams(void * paramPtr, int paramSize)
{

}
bool SchematInstalacji::handleDrag(DragEventColection* events)
{
	Point xyActual = getObjectPos(events->getEventByIndex(0)->actual); /// na 0 działa, lecz średnio
	Point xyStart = getObjectPos(events->getEventByIndex(0)->start);

	if (xyStart.y1 < xyActual.y1 - 140&&!Down)
	{
		ScreenMenager::getInstance()->changeMainScreen(ScreenMenagerApp::SID_Panels);
		return 1;
	}
	if (xyStart.y1 > xyActual.y1 + 140&&!Down)
	{
		ScreenMenager::getInstance()->changeMainScreen(ScreenMenagerApp::SID_ValuesPreview);
		return 1;
	}
	return 1;
}
void SchematInstalacji::buttonClickCallback(void* caller)
{

	if (Board::autoryzacja.getValue())
	{
		for (uint8_t i = 1; i < CCommSharedData::ILOSC_ZAWOROW + 1; i++)
		{

			if (caller == &ButtonZadanaZawor[i] && CCommSharedData::zawory[i-1].aktualnaTemperaturaZaworu > 0 && !CCommSharedData::zawory[i-1].pogodowka)
			{
				CHelper::editValue(CNapisy::IDT_STOPNI, 1,CNapisy::IDT_ZAWOR,CCommSharedData::zawory[i-1].maxZadana,CCommSharedData::zawory[i-1].minZadana,&CCommSharedData::zawory[i-1].zadanaZaworu);
			}
		}
		if (caller == &ButtonZadanaKociolCw && CCommSharedData::aktualnaTemperaturaCwu > 0)
		{
			CHelper::editValue(CNapisy::IDT_STOPNI, 1, 0, CCommSharedData::maxZadanaCwu, CCommSharedData::minZadanaCwu,	&CCommSharedData::zadanaCwu);
		}

//todo zmieniono odnosniki do danych solara...trzeba wyciagac ze CCommSharedData::styk dla stykow gdzie typ algorytmu = EP_POMPA_SOLARA i EP_ZAWOR_SOLAR
//		if (caller == &ButtonSolarTemp
//				&& CCommSharedData::aktualnaTemperaturaSolara > 0)
//		{
//
//			CHelper::editValue(CNapisy::IDT_STOPNI, 1,
//					CNapisy::IDT_SOLAR_Z_BOJLEREM,
//					CCommSharedData::maxZadanaZbiornika,
//					CCommSharedData::minZadanaZbiornika,
//					&CCommSharedData::zadanaZbiornika);
//
////			CHelper::editValue(CNapisy::IDT_STOPNI, 1, 0, CCommSharedData::maxZadanaCwu, CCommSharedData::minZadanaCwu,	&CCommSharedData::zadanaCwu);
//
//		}
	}

    if (caller == &ButtonMenu)
    {
        CCommSharedData::menu_page = 0;
        CHelper::gotoMenu();
    }

    if (caller == &ButtonAlarms)
    {
        if (Driver::alarmI3)
        {
            CHelper::alarm(CAlarmScreen::PRZYCISK_OKEJ, CCommSharedData::alarm);
        }
        else if (Driver::alarmKomunikacja)
        {
            CHelper::alarm(CAlarmScreen::PRZYCISK_OKEJ, CAlarmScreen::BLAD_KOMUNIKACJI);
        }
        else if (Driver::alarmCzujnik)
        {
            CHelper::alarm(CAlarmScreen::PRZYCISK_OKEJ, CAlarmScreen::ALARM_CZUJNIKA_BEZPRZEWODOWEGO);
        }
    }
    if (caller == &ButtonSwitchScreen)
    {
        ScreenMenager::getInstance()->changeMainScreen(ScreenMenagerApp::SID_ValuesPreview);
    }

}
