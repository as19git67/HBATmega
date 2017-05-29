/**
* \file
*
* \brief Empty user application template
*
*/

/**
* \mainpage User Application template doxygen documentation
*
* \par Empty user application template
*
* Bare minimum empty user application template
*
* \par Content
*
* -# Include the ASF header files (through asf.h)
* -# "Insert system clock initialization code here" comment
* -# Minimal main function that starts with a call to board_init()
* -# "Insert application code here" comment
*
*/

/*
* Include header files for all drivers that have been imported from
* Atmel Software Framework (ASF).
*/
/*
* Support and FAQ: visit <a href="http://www.atmel.com/design-support/">Atmel Support</a>
*/
#include <asf.h>
#include "bklib.h"

int s = 10;
module_var_typ module_var[s];

EEMEM uint16_t eeBuskopplerVersion = FIRMWARE_VERSION;
EEMEM uint8_t eeBuskopplerNr = BUSKOPPLER_NR;
EEMEM uint8_t eeFirmwareOK = 1;
EEMEM uint8_t eeProcessorType = EEProcessorType;
EEMEM uint8_t eeShouldEnterBootloader = 0;

// KG: Lager - Lichtschalter für Licht im Lager und Temperatursensor
PROGMEM const module_parm_typ module_parm[DEVICE_MODULE_ARRAY_SIZE] =
{
	// 0 KG - Lager: Lichtschalter für Licht im Lager (L07)

	{
		taster_switch_typ, 0, 40, 0, 0, 0, 0,
		{	L07_KG_LAGER}, &module_var[0]
	},

	// Buskoppler 29 empfaengt Nachrichten fuer Temperatursensor: Modul 2 ist Temperatur
	// parm1 = Intervall in Sekunden, in dem der Messwert gesendet wird
	// Intervall: 20 Minuten = 1200 Sekunden

	{
		klima_temp_typ, 0, 1200, 0, 0, 0, 0,
		{	KLIMA_LOGIK_TEMP}, &module_var[1]
	},
};

int main (void)
{
	/* Insert system clock initialization code here (sysclk_init()). */

	board_init();
	bk_init(MT_BOOTLOADER_ADDRESS);

	/* Insert application code here, after the board has been initialized. */
}
