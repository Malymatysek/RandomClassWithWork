/*
 * ST_1004_2_B.cpp
 *
 *  Created on: 18 lip 2019
 *      Author: Matys
 */

#include "ST-1003_2_1_H.h"

#include "app/controllers/PowerManager.h"
#include "lib/CContext/CContext.h"
#include "lib/wtp3driver/platform/tf/Wtp3PlatformInterface.h"
#include "app/misc/conf.h"
ST_1004_2_B                   ST_1004_2_B::instance;
constexpr TouchButton::Config ST_1004_2_B::lpButtonConfig;
//constexpr TouchButton::Config ST_1004_2_B::buttonConfigDefault;

TF::PCB* TF::PCB::getInstance()
{
    return &ST_1004_2_B::instance;
}
static void lowPowerButtonCB()
{
    CContext::powerController.overrideMode(IPowerManager::MODE::MEDIUM_POWER, true, 1500);

}

void ST_1004_2_B::pinOff()
{
	//wylaczenie nieuzywanych pinow
	GPIO_InitTypeDef g;
	g.Mode = GPIO_MODE_ANALOG;
	g.Pull = GPIO_NOPULL;

	g.Pin = GPIO_PIN_0 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_12 ;
	HAL_GPIO_Init(GPIOA, &g);

	g.Pin = GPIO_PIN_2;
	HAL_GPIO_Init(GPIOB, &g);

	g.Pin = GPIO_PIN_4 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_13;
	HAL_GPIO_Init(GPIOC, &g);

	g.Pin = GPIO_PIN_4 |  GPIO_PIN_7 |  GPIO_PIN_11 |  GPIO_PIN_12 |  GPIO_PIN_13 |  GPIO_PIN_14 |  GPIO_PIN_15;
	HAL_GPIO_Init(GPIOD, &g);

	g.Pin = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 ;
	HAL_GPIO_Init(GPIOE, &g);
}
void ST_1004_2_B::init()
{
    system.init();


    HAL_NVIC_EnableIRQ((IRQn_Type)I2C1_IRQn);
    HAL_NVIC_SetPriority((IRQn_Type)I2C1_IRQn, 1, 0);

    HAL_NVIC_EnableIRQ((IRQn_Type)DMA1_Channel2_3_IRQn);
    HAL_NVIC_SetPriority((IRQn_Type)DMA1_Channel2_3_IRQn, 2, 0);

    HAL_NVIC_EnableIRQ((IRQn_Type)EXTI4_15_IRQn);
    HAL_NVIC_SetPriority((IRQn_Type)EXTI4_15_IRQn, 0, 0);

    HAL_NVIC_EnableIRQ((IRQn_Type)DMA1_Channel1_IRQn);
    HAL_NVIC_SetPriority((IRQn_Type)DMA1_Channel1_IRQn, 2, 0);

    HAL_NVIC_EnableIRQ((IRQn_Type)ADC1_COMP_IRQn);
    HAL_NVIC_SetPriority((IRQn_Type)ADC1_COMP_IRQn, 2, 0);

    HAL_NVIC_EnableIRQ((IRQn_Type)TSC_IRQn);
    HAL_NVIC_SetPriority((IRQn_Type)TSC_IRQn, 1, 0);

    PowerManager::inst.init(&tsc, &powerChangeDelegate,true);


    SysTickInterrupter::getInstance()->addDelegate(&tick);
    spiSck.init();
    spiMosi.init();
    spiMiso.init();

    i2cSda.init();
    i2cScl.init();
    i2c.init();
    I2CInterrupter::getInstance()->setDelegate(&i2c);

    rfmCs.init();
    rfmSdn.init();
    rfmIrq.init();

    spi.init();

    rtc.init();

    backSwitch.init();

    //LCD
    GPIO_InitTypeDef g;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    g.Alternate = GPIO_AF1_LCD;

	g.Pin = GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_15;
	HAL_GPIO_Init(GPIOA, &g);

	g.Pin = GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_8 | GPIO_PIN_9;
	HAL_GPIO_Init(GPIOB, &g);

	g.Pin = GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12;
	HAL_GPIO_Init(GPIOC, &g);

	g.Pin = GPIO_PIN_2 | GPIO_PIN_3;
	HAL_GPIO_Init(GPIOD, &g);

	g.Pin =  GPIO_PIN_0| GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9
			| GPIO_PIN_10 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
	HAL_GPIO_Init(GPIOE, &g);

	g.Pin = GPIO_PIN_11 | GPIO_PIN_12;
    g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOE, &g);

    lcd.init();

    __HAL_SYSCFG_VLCD_CAPA_CONFIG(SYSCFG_VLCD_PE11_EXT_CAPA_ON|SYSCFG_VLCD_PE12_EXT_CAPA_ON);
//------------------------------------

    roomSensorInput.init();
    roomSensorSupply.init();
    floorSensorInput.init();
    floorSensorSupply.init();

    adc.init();
    adc.add(&batterySensorChannel);
    adc.add(&roomSensorChannel);
    adc.add(&floorSensorChannel);
    ADCInterrupter::getInstance()->setDelegate(&adc);

    g = {};  // clear
//-------Podswietlenie----------------------------
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    g.Pin  = GPIO_PIN_11;
    HAL_GPIO_Init(GPIOA,  &g);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);
//------------------------------------

    g = {};  // clear

    //dotyki
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_NOPULL;
    g.Speed     = GPIO_SPEED_FREQ_LOW;
    g.Alternate = GPIO_AF3_TSC;

    // IO1 C0
//	auto port = GPIOC;
	g.Pin = GPIO_PIN_0;
	HAL_GPIO_Init(GPIOC, &g);
	// IO2 C1
	g.Pin = GPIO_PIN_1;
	HAL_GPIO_Init(GPIOC, &g);
	// IO3 C2
	g.Pin = GPIO_PIN_2;
	HAL_GPIO_Init(GPIOC, &g);
	// capacitor C3
	g.Mode = GPIO_MODE_AF_OD;
	g.Pin = GPIO_PIN_3;
	HAL_GPIO_Init(GPIOC, &g);

	// capacitor A7
	g.Mode = GPIO_MODE_AF_OD;
	g.Pin = GPIO_PIN_7;
	HAL_GPIO_Init(GPIOA, &g);
	// IO4  A6
	g.Mode = GPIO_MODE_AF_PP;
	g.Pin = GPIO_PIN_6;
	HAL_GPIO_Init(GPIOA, &g);

	// shield A2
	g.Pin = GPIO_PIN_2;
	HAL_GPIO_Init(GPIOA, &g);
	// shield cap A1
	g.Mode = GPIO_MODE_AF_OD;
	g.Pin = GPIO_PIN_1;
	HAL_GPIO_Init(GPIOA, &g);

    auto shieldCapacitor = TSC_GROUP1_IO2;
    auto shield          = TSC_GROUP1_IO3;

    touchPads[0].addIOElement({ TSC_GROUP7_IO1 }, tbm.getButton(3));
    touchPads[0].addIOElement({ TSC_GROUP7_IO2 }, tbm.getButton(2));
    touchPads[0].addIOElement({ TSC_GROUP7_IO3 }, tbm.getButton(1));
    touchPads[0].init(TSC_GROUP7_IO4, TSC_GROUP7_IDX, shield, shieldCapacitor);


    touchPads[1].addIOElement({ TSC_GROUP2_IO3 }, tbm.getButton(0));
    touchPads[1].addDummyTouches(2);
    touchPads[1].init(TSC_GROUP2_IO4, TSC_GROUP2_IDX, shield, shieldCapacitor);

    tsc.add(&touchPads[0], &touchLowPower[0]);
    tsc.add(&touchPads[1], &touchLowPower[1]);

    touchLowPower[0].init(&lpButtonConfig, &filter[0]);
    touchLowPower[1].init(&lpButtonConfig, &filter[1]);

    class BackSwitchInterruptRoutine : public IInterruptable
    {
        void interruptOccurred(unsigned int irqChannel) override { lowPowerButtonCB(); }
    };
    static BackSwitchInterruptRoutine routine{};
    backSwitch.setRoutine(&routine);

    touchLowPower[0].addTouchDetectedCallback(&lowPowerButtonCB);
    touchLowPower[1].addTouchDetectedCallback(&lowPowerButtonCB);

    tsc.init(TSC_PG_PRESC_DIV4, TSC_CTPH_1CYCLE, TSC_CTPL_1CYCLE);
    watchdog.init(Watchdog::W3_542MS);
    crc.init();

    Wtp3PlatformInterface::spi      = &spi;
    Wtp3PlatformInterface::csPin    = &rfmCs;
    Wtp3PlatformInterface::irqSrc   = &rfmIrq;
    Wtp3PlatformInterface::delays   = &delays;
    Wtp3PlatformInterface::deviceID = &deviceID;
    Wtp3PlatformInterface::sdnPin   = &rfmSdn;

    pinOff(); //wylaczenie nieuzywanych pinow
}
ASystem* ST_1004_2_B::getSystem()
{
    return &system;
}

Tick* ST_1004_2_B::getTick()
{
    return &tick;
}

ISPI* ST_1004_2_B::getSPI(const char* id)
{
    return &spi;
}

II2C* ST_1004_2_B::getI2C(const char* id)
{
    return &i2c;
}

IBoolValue* ST_1004_2_B::getPin(const char* id)
{
    if (strcmp(id, "BACK_SWITCH") == 0)
    {
        return &backSwitch;
    }
    else if (strcmp(id, "RADIO_IRQ") == 0)
    {
        return &rfmIrq;
    }
    else if (strcmp(id, "RADIO_CS") == 0)
    {
        return &rfmCs;
    }
    else if (strcmp(id, "SPI_SCK") == 0)
    {
        return &spiSck;
    }
    else if (strcmp(id, "SPI_MOSI") == 0)
    {
        return &spiMosi;
    }
    else if (strcmp(id, "SPI_MISO") == 0)
    {
        return &spiMiso;
    }
    else if (strcmp(id, "RADIO_SDN") == 0)
    {
        return &rfmSdn;
    }
    else if (strcmp(id, "ROOM_SENSOR_INPUT") == 0)
    {
        return &roomSensorInput;
    }
    else if (strcmp(id, "ROOM_SENSOR_SUPPLY") == 0)
    {
        return &roomSensorSupply;
    }
    else if (strcmp(id, "FLOOR_SENSOR_INPUT") == 0)
    {
        return &floorSensorInput;
    }
    else if (strcmp(id, "FLOOR_SENSOR_SUPPLY") == 0)
    {
      return &floorSensorSupply;
    }
    else if (strcmp(id, "TOUCH_CHANNEL_1") == 0)
    {
        return tbm.getButton(3);
    }
    else if (strcmp(id, "TOUCH_CHANNEL_2") == 0)
    {
        return tbm.getButton(2);
    }
    else if (strcmp(id, "TOUCH_CHANNEL_3") == 0)
    {
        return tbm.getButton(1);
    }
    else if (strcmp(id, "TOUCH_CHANNEL_4") == 0)
    {
         return tbm.getButton(0);
    }
    else if (strcmp(id, "TOUCH_CHANNEL_LP_GRUP_7") == 0)
    {
        return &touchLowPower[0];
    }
    else if (strcmp(id, "TOUCH_CHANNEL_LP_GRUP_2") == 0)
       {
           return &touchLowPower[1];
       }
    return nullptr;
}

AExternalMemory* ST_1004_2_B::getEEPROM(const char* id)
{
    TF::ignore(id);
    return &eeprom;
}

IADCChannel* ST_1004_2_B::getADC(const char* id)
{
    if (strcmp(id, "BATTERY_ADC_CHANNEL") == 0)
    {
        return &batterySensorChannel;
    }
    else if (strcmp(id, "ROOM_SENSOR_ADC_CHANNEL") == 0)
    {
        return &roomSensorChannel;
    }
    else if (strcmp(id, "FLOOR_SENSOR_ADC_CHANNEL") == 0)
    {
        return &floorSensorChannel;
    }
    return nullptr;
}

AExternalMemory* ST_1004_2_B::getExternalMemory(const char* id)
{
    TF::ignore(id);
    return nullptr;
}

IRTC* ST_1004_2_B::getRTC(const char* id)
{
    return &rtc;
}

ICRC* ST_1004_2_B::getCRC(const char* id)
{
    return &crc;
}

IDelay* ST_1004_2_B::getDelay(const char* id)
{
    return &delays;
}

void ST_1004_2_B::update()
{
    adc.update();
    rtc.getTotalTime();
}

bool ST_1004_2_B::addSystickDelegate(ISysTickInterrupter* del)
{
    return SysTickInterrupter::getInstance()->addDelegate(del);
}

Object* ST_1004_2_B::getObject(const char* id)
{
    if (strcmp(id, "TBM") == 0)
    {
        return &tbm;
    }
    else if (strcmp(id, "TSC") == 0)
    {
        return &tsc;
    }
    else if (strcmp(id, "ADC") == 0)
    {
        return &adc;
    }
    else if (strcmp(id, "LCD") == 0)
    {
        return &lcd;
    }
    else if (strcmp(id, "DEVICE_ID") == 0)
    {
        return &deviceID;
    }
    else if (strcmp(id, "WATCHDOG") == 0)
    {
        return &watchdog;
    }
    return nullptr;
}

void ST_1004_2_B::irq(IRQn_Type type)
{
    switch (type)
    {
        case EXTI0_1_IRQn:
        {
        }
        break;

        case EXTI2_3_IRQn:
        {
        }
        break;

        case EXTI4_15_IRQn:
        {
            rfmIrq.handle();
            backSwitch.handle();
        }
        break;

        case TSC_IRQn:
        {
            tsc.interruptOccurred(TSC_IRQn);
        }
        break;

        default:
            break;
    }
}

void ST_1004_2_B::powerChangeDelegate(IPowerManager::MODE enterMode, bool firstTime)
{
    // auto& pcb = ST_1004_2_B::instance;
    switch (enterMode)
    {
        case IPowerManager::MODE::LOW_POWER:
            //            pcb.touchLowPower.resetDetectionTimeout();
            break;
        case IPowerManager::MODE::MEDIUM_POWER:
            // pcb.tbm.setFilter(1, firstTime);
            break;
        case IPowerManager::MODE::NORMAL_POWER:
            // pcb.tbm.setFilter(0);
            break;
        default:
            break;
    }
}

void PowerManager::enablePeriphClocks()
{
    __LCD_CLK_ENABLE();
    __HAL_RCC_SPI2_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();
    __HAL_RCC_I2C1_CLK_ENABLE();
    __HAL_RCC_TSC_CLK_ENABLE();
    __HAL_RCC_CRC_CLK_ENABLE();
    __HAL_RCC_ADC1_CLK_ENABLE();
}

void PowerManager::disablePeriphClocks()
{
    __HAL_RCC_SPI2_CLK_DISABLE();
    __HAL_RCC_I2C1_CLK_DISABLE();
    __HAL_RCC_DMA1_CLK_DISABLE();
    __HAL_RCC_ADC1_CLK_DISABLE();
    __HAL_RCC_CRC_CLK_DISABLE();
}


ST_1004_2_B::ST_1004_2_B():

		lcd(LCD_PRESCALER_4, LCD_DIVIDER_22, LCD_DUTY_1_4, LCD_BIAS_1_3, LCD_CONTRASTLEVEL_3, WERSJA == WERSJA_230V, LCD_DEFS::PULSEONDURATION_7),
		backSwitch(GPIOD, GPIO_PIN_10, (IRQn_Type)EXTI4_15_IRQn, TF::IrqPin::TF_FALLING_EDGE, TF::Pin::TF_PIN_PULL_UP),
      spi(SPI2, SPI_BAUDRATEPRESCALER_2),
	  spiSck(GPIOB, GPIO_PIN_13, TF::Pin::TF_PIN_AF_PP, TF::Pin::TF_PIN_PULL_NONE, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF0_SPI2),
      spiMosi(GPIOB, GPIO_PIN_15, TF::Pin::TF_PIN_AF_PP, TF::Pin::TF_PIN_PULL_NONE, GPIO_SPEED_FREQ_VERY_HIGH,  GPIO_AF0_SPI2),
      spiMiso(GPIOB, GPIO_PIN_14, TF::Pin::TF_PIN_AF_PP, TF::Pin::TF_PIN_PULL_NONE, GPIO_SPEED_FREQ_VERY_HIGH,   GPIO_AF0_SPI2),
      i2c(&i2cSda, &i2cScl, I2C1, 0x00303D5B, I2C_ADDRESSINGMODE_7BIT, DMA1_Channel2, DMA1_Channel3, DMA_REQUEST_6, DMA_REQUEST_6),
      i2cSda(GPIOB, GPIO_PIN_7, TF::Pin::TF_PIN_AF_OD, TF::Pin::TF_PIN_PULL_UP, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF1_I2C1),
      i2cScl(GPIOB, GPIO_PIN_6, TF::Pin::TF_PIN_AF_OD, TF::Pin::TF_PIN_PULL_UP, GPIO_SPEED_FREQ_VERY_HIGH, GPIO_AF1_I2C1),
      rfmCs(GPIOB, GPIO_PIN_12, TF::Pin::TF_PIN_OUT_PP, TF::Pin::TF_PIN_PULL_NONE, GPIO_SPEED_FREQ_VERY_HIGH, 0),
      rfmSdn(GPIOD, GPIO_PIN_8, TF::Pin::TF_PIN_OUT_PP, TF::Pin::TF_PIN_PULL_NONE, GPIO_SPEED_FREQ_VERY_HIGH, 0),
      rfmIrq(GPIOD, GPIO_PIN_9, (IRQn_Type)EXTI4_15_IRQn, TF::IrqPin::TF_FALLING_EDGE, TF::Pin::TF_PIN_PULL_NONE),
      roomSensorInput(GPIOB, GPIO_PIN_1, TF::Pin::TF_PIN_ANALOG, TF::Pin::TF_PIN_PULL_NONE, GPIO_SPEED_FREQ_VERY_HIGH, 0),
      roomSensorSupply(GPIOB, GPIO_PIN_0, TF::Pin::TF_PIN_OUT_PP, TF::Pin::TF_PIN_PULL_DOWN, GPIO_SPEED_FREQ_VERY_HIGH,  0),
      roomSensorChannel(&roomSensorInput, nullptr, ADC_CHANNEL_9, ADC_SAMPLETIME_160CYCLES_5),
      floorSensorInput(GPIOC, GPIO_PIN_5, TF::Pin::TF_PIN_ANALOG, TF::Pin::TF_PIN_PULL_NONE, GPIO_SPEED_FREQ_VERY_HIGH,0),
	  floorSensorSupply(GPIOB, GPIO_PIN_0, TF::Pin::TF_PIN_OUT_PP, TF::Pin::TF_PIN_PULL_DOWN, GPIO_SPEED_FREQ_VERY_HIGH,  0),
      floorSensorChannel(&floorSensorInput, nullptr, ADC_CHANNEL_15, ADC_SAMPLETIME_160CYCLES_5),
      batterySensorChannel(nullptr, nullptr, ADC_CHANNEL_VREFINT, ADC_SAMPLETIME_160CYCLES_5),
      adc(ADC_SAMPLETIME_160CYCLES_5, 3, DMA1_Channel1, DMA_REQUEST_0),
	  touchPads{3,3},
	  tsc(2,2),
	  tbm(lpButtonConfig),
	  lpTbm(&lpButtonConfig),
      filter{ {samplesArr1, 4},
		  	  {samplesArr2, 4}}

{
    Timer::classInit(&tick);
}

extern "C" void EXTI0_1_IRQHandler(void)
{
    /* forward to upper layer */
    ST_1004_2_B::instance.irq((IRQn_Type)EXTI0_1_IRQn);
}

extern "C" void EXTI2_3_IRQHandler(void)
{
    /* forward to upper layer */
    ST_1004_2_B::instance.irq((IRQn_Type)EXTI2_3_IRQn);
}

extern "C" void EXTI4_15_IRQHandler(void)
{
    /* forward to upper layer */
    ST_1004_2_B::instance.irq((IRQn_Type)EXTI4_15_IRQn);
}

extern "C" void TSC_IRQHandler(void)
{
    /* forward to upper layer */
    ST_1004_2_B::instance.irq((IRQn_Type)TSC_IRQn);
}
