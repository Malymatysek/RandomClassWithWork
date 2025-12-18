/*
 * SchematInstalacji.h
 *
 *  Created on: 27 lis 2018
 *      Author: Matys
 */

#ifndef DIALOGS_SCHEMATINSTALACJI_H_
#define DIALOGS_SCHEMATINSTALACJI_H_

#include <ext_mem.h>
#include <stdint.h>
#include "AbstractCallback.h"
#include "TextButton.h"

#include "ScreenLayout.h"

class SchematInstalacji: public ScreenLayout
{
protected:
    Callback<SchematInstalacji> clickCallback;
public:\

struct SSchematI
{
	uint8_t editType;
};
	SchematInstalacji();
	virtual void loop(uint32_t t);
	virtual void applyTheme(Theme* t);
	void initParams(void * paramPtr, int paramSize);
private:
//----------------------
///działa
	CTimer lockSwype;

	Container kontener;
	bool Down = false;
	uint16_t  posDown=0;
	void wyswanie();
	static int16_t value[5];
//----------------------
	uint8_t minuta;
    void Init();
	uint32_t trybypracy[6];
	TextField TrybPracy;
	TextField TP;
	char buforTryb[64];
	char buforPracy[64];
	//animacje
	Image pompaZawor[6];
	uint8_t zaworIndex[6];

	Image obiegZawor[6];
	uint8_t obiegIndex[6];

	Image pompaBoiler;

	CTimer timer, timer2;

	uint32_t pompaImage[5];
	uint8_t cwoIndeks;

	TextField wykrzyknik[6];
	char bufforWyk[32];
	//------
	Container pierwszyElement, ostatniElement, solarBuf;
	Container elementSchematu[6]; // element 0 jest pust

	int16_t screen = 480;
	int16_t ilosckolumn = 0;
	int16_t aktywneZawory = 0;
	int16_t aktywneZawory_prv=0;
//zbiornik
	Image zbiornik;
	TextField zbiornikTemp;
	char buforzbiornikTemp[32];
	TextField tempPowrotu;
	char buforPowrotu[32];

//	TouchField ButtonzbiornikTemp;

//zawory
	Box tlo[6];
	Image zawory[6];
	TextField zaworyTemp[6];
	char bufforTemp[6][32];

	TextField zaworyTempZadana[6];
	char bufforTempZadama[6][32];

	TextField zaworyOtwarciePompy[6];
	char bufforProcent[6][32];

	TouchField ButtonZadanaZawor[6];

// Kocioł CWo

	Image kociolCw;
	TextField kociolCwTemp;
	char buforKociolCWTemp[32];
	TextField kociolCwTempZadana;
	char buforKociolCWTempZadana[32];

	TouchField ButtonZadanaKociolCw;

//solar

	Image solar;
	TextField solartemp;
	TouchField ButtonSolarTemp;

//linie
	Box blue, red, podklad;
	ImageTextColorButton::AppearanceParams buttonThem;

	uint16_t text;
	void/*int16_t*/ getIloscZaworow();
	void setText(uint16_t id);
	void wyswietlanieTemperatur();
	void animacjaPracyPompy();
	void selekcjaElementow();
	void rozmieszczenie(int16_t iloscElementow);
	void buttonClickCallback(void* caller);
	bool handleDrag(DragEventColection* events);
};

#endif /* DIALOGS_SCHEMATINSTALACJI_H_ */
