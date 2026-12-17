// Basiscode voor het starten van eender welk project op een Nucleo-F091RC met Nucleo Extension Shield V2.
//
// OPM:
//	- via 'Project -> Manage -> Select software packs' kies je bij Keil::STM32F0xx_DFP voor versie 2.0.0.
//	- via 'Options for Target -> C/C++' zet je de compiler op C11, optimizations op O0 en warnings op AC5-like.
// 
// Versie: 20260129

// Includes.
#include "stm32f091xc.h"
#include "stdio.h"
#include "stdbool.h"
#include "leds.h"
#include "buttons.h"
#include "usart2.h"
#include "ad.h"
#include "main.h"

// Variabelen aanmaken. 
// OPM: het keyword 'static', zorgt ervoor dat de variabele enkel binnen dit bestand gebruikt kan worden.
static uint8_t count = 0;
static volatile uint32_t ticks = 0;

// Entry point.
int main(void)
{
	// Initialisaties.
	SystemClock_Config();
	InitButtons();
	InitLeds();
	InitUsart2(9600);
	InitAd();
	
	  bool sw1Vorige = true;
    bool sw2Vorige = true;
    bool sw3Vorige = true;
    bool sw4Vorige = true;
	
	// Laten weten dat we opgestart zijn, via de USART2 (USB).
	StringToUsart2("Reboot\r\n");
	
	// LED's testen.
	for(count = 0; count <= 8; count++)
	{
		SetLed(count);
		WaitForMs(100);
	}
	WaitForMs(250);
	ByteToLeds(0);

	// Oneindige lus starten.
	// Variabelen.
static uint8_t count = 0;
static volatile uint32_t ticks = 0;

// Entry point.
int main(void)
{
    // Vorige status van de knoppen.
    bool sw1Vorige = false;
    bool sw2Vorige = false;
    bool sw3Vorige = false;
    bool sw4Vorige = false;

    // Initialisaties.
    SystemClock_Config();
    InitButtons();
    InitLeds();
    InitUsart2(9600);
    InitAd();

    // Opstartbericht versturen.
    StringToUsart2("Reboot\r\n");

    // LED's testen.
    for(count = 0; count <= 8; count++)
    {
        SetLed(count);
        WaitForMs(100);
    }

    WaitForMs(250);
    ByteToLeds(0);

    // Oneindige lus.
    while (1)
    {
        // Knop 1.
        if (SW1Active() && !sw1Vorige)
        {
            StringToUsart2("BUTTON:1\r\n");
        }
        sw1Vorige = SW1Active();

        // Knop 2.
        if (SW2Active() && !sw2Vorige)
        {
            StringToUsart2("BUTTON:2\r\n");
        }
        sw2Vorige = SW2Active();

        // Knop 3.
        if (SW3Active() && !sw3Vorige)
        {
            StringToUsart2("BUTTON:3\r\n");
        }
        sw3Vorige = SW3Active();

        // Knop 4.
        if (SW4Active() && !sw4Vorige)
        {
            StringToUsart2("BUTTON:4\r\n");
        }
        sw4Vorige = SW4Active();

        // Kleine wachttijd.
        WaitForMs(10);
    }

    return 0;
}
}

// Handler die iedere 1ms afloopt. Ingesteld met SystemCoreClockUpdate() en SysTick_Config().
void SysTick_Handler(void)
{
	ticks++;
}

// Wachtfunctie via de SysTick.
void WaitForMs(uint32_t timespan)
{
	uint32_t startTime = ticks;
	
	while(ticks < startTime + timespan);
}

// Klokken instellen. Deze functie niet wijzigen, tenzij je goed weet wat je doet.
void SystemClock_Config(void)
{
	RCC->CR |= RCC_CR_HSITRIM_4;														// HSITRIM op 16 zetten, dit is standaard (ook na reset).
	RCC->CR  |= RCC_CR_HSION;																// Internal high speed oscillator enable (8MHz)
	while((RCC->CR & RCC_CR_HSIRDY) == 0);									// Wacht tot HSI zeker ingeschakeld is
	
	RCC->CFGR &= ~RCC_CFGR_SW;															// System clock op HSI zetten (SWS is status geupdatet door hardware)	
	while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI);	// Wachten to effectief HSI in actie is getreden
	
	RCC->CR &= ~RCC_CR_PLLON;																// Eerst PLL uitschakelen
	while((RCC->CR & RCC_CR_PLLRDY) != 0);									// Wacht tot PLL zeker uitgeschakeld is
	
	RCC->CFGR |= RCC_CFGR_PLLSRC_HSI_PREDIV;								// 01: HSI/PREDIV selected as PLL input clock
	RCC->CFGR2 |= RCC_CFGR2_PREDIV_DIV2;										// prediv = /2		=> 4MHz
	RCC->CFGR |= RCC_CFGR_PLLMUL12;													// PLL multiplied by 12 => 48MHz
	
	FLASH->ACR |= FLASH_ACR_LATENCY;												//  meer dan 24 MHz, dus latency op 1 (p 67)
	
	RCC->CR |= RCC_CR_PLLON;																// PLL inschakelen
	while((RCC->CR & RCC_CR_PLLRDY) == 0);									// Wacht tot PLL zeker ingeschakeld is

	RCC->CFGR |= RCC_CFGR_SW_PLL; 													// PLLCLK selecteren als SYSCLK (48MHz)
	while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);	// Wait until the PLL is switched on
		
	RCC->CFGR |= RCC_CFGR_HPRE_DIV1;												// SYSCLK niet meer delen, dus HCLK = 48MHz
	RCC->CFGR |= RCC_CFGR_PPRE_DIV1;												// HCLK niet meer delen, dus PCLK = 48MHz	
	
	SystemCoreClockUpdate();																// Nieuwe waarde van de core frequentie opslaan in SystemCoreClock variabele
	SysTick_Config(48000);																	// Interrupt genereren. Zie core_cm0.h, om na ieder 1ms een interrupt 
																													// te hebben op SysTick_Handler()
}
