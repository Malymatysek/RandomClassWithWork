/*
 * digEditMInMax.h
 *
 *  Created on: 11 sty 2022
 *      Author: Matys
 */

#ifndef SCREENS_DIGEDITMINMAX_H_
#define SCREENS_DIGEDITMINMAX_H_

#include "stdint.h"
#include "TScreen.h"

class TEditMinMax: public TScreen
{
public:
	TEditMinMax();
	bool run(bool typ);

};

#endif /* SCREENS_DIGEDITMINMAX_H_ */
