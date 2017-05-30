/*
* spi.c
*
* Created: 30.05.2017 13:08:27
*  Author: Anton
*/

#include <inttypes.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>

#include "spi.h"
#include "can.h"
#include "mcp2515.h"

#include "scheduler.h"
#include "buskoppler.h"
#include "tab.h"
#include "protocol.h"

#define set_bit(sfr,bit)	(_SFR_BYTE(sfr) |= _BV(bit))
#define clear_bit(sfr,bit)	(_SFR_BYTE(sfr) &= ~_BV(bit))

void spi_master_init(void)
{
	// SPI DDR = PORTB
	// configure SCLK, MOSI and CSX as output
	spi_ddr |= _BV(spi_sclk_bit) | _BV(spi_mosi_bit) | _BV(spi_cs0_bit) | _BV(spi_cs1_bit) | _BV(spi_cs2_bit) | _BV(spi_cs3_bit) | _BV(spi_cs4_bit);

	// Konfiguriere MISO als Eingang
	spi_ddr &= (uint8_t) ~_BV(spi_miso_bit);

	// Alle CSX auf High setzen
	spi_port |= _BV(spi_cs0_bit) | _BV(spi_cs1_bit) | _BV(spi_cs2_bit) | _BV(spi_cs3_bit) | _BV(spi_cs4_bit);

	// Gira Tastsensor 2: CS wird nicht invertiert...
	//	spi_port &= ~_BV(spi_cs2_bit); // CS auf low
	//	spi_port &= ~_BV(spi_cs4_bit); // CS auf low

	// SCLK und MOSI auf Low setzen
	spi_port &= (uint8_t) ~(_BV(spi_sclk_bit)& _BV(spi_mosi_bit));

	SPCR = 0x50; // SPI enabled, Master mode
	SPSR = 0x01; //0x00;  //0x01; 0x01 = Double SPI Speed
}

void spi_relais_32(uint8_t r1, uint8_t r2, uint8_t r3, uint8_t r4)
{
	char cSREG = SREG; // store SREG value
	cli();
	// interrupts sperren damit diese Funktion nicht von anderen Interrupts unterbrochen werden kann

	spi_port &= ~_BV(spi_cs3_bit);
	SPDR = r1;
	while (!(SPSR& _BV(SPIF)));
	SPDR = r2;
	while(!(SPSR & _BV(SPIF)));
	SPDR = r3;
	while(!(SPSR & _BV(SPIF)));
	SPDR = r4;
	while(!(SPSR & _BV(SPIF)));
	// erzeugt steigende Flanke an /CS3 (RCK vom TPIC6B595) -> neue Daten zu den Ausgaengen durchschalten
	spi_port |= _BV(spi_cs3_bit);

	if ((cSREG & _BV(SREG_I)) != 0)
	{
		sei(); // enable interrupts if enabled before entering this function
	}
}

void spi_relais_8(uint8_t relaisStates)
{
	char cSREG = SREG; // store SREG value
	cli();
	// interrupts sperren damit diese Funktion nicht von anderen Interrupts unterbrochen werden kann

	spi_port &= ~_BV(spi_cs3_bit);
	SPDR = relaisStates;
	while (!(SPSR& _BV(SPIF)));

	// erzeugt steigende Flanke an /CS3 (RCK vom TPIC6B595) - neue Daten zu den Ausgaengen durchschalten
	spi_port |= _BV(spi_cs3_bit);

	if ((cSREG & _BV(SREG_I)) != 0)
	{
		sei(); // enable interrupts if enabled before entering this function
	}
}

// Funktaster (ALDI)  - hat 4 mal Ein-Schalter und 4 mal Aus-Schalter
void spi_relais_4(uint8_t relaisStates)
{
	char cSREG = SREG; // store SREG value
	cli();
	// interrupts sperren damit diese Funktion nicht von anderen Interrupts unterbrochen werden kann

	spi_port &= ~_BV(spi_cs4_bit);
	SPDR = relaisStates;
	while (!(SPSR& _BV(SPIF)));

	// erzeugt steigende Flanke an /CS4 (RCK vom TPIC6B595) -> neue Daten zu den Ausgaengen durchschalten
	spi_port |= _BV(spi_cs4_bit);

	if ((cSREG & _BV(SREG_I)) != 0)
	{
		sei(); // enable interrupts if enabled before entering this function
	}
}

void spi_relais_x(uint8_t r1, uint8_t r2, uint8_t r3, uint8_t r4,
uint8_t channels)
{
	// Unterscheidung 4-fach (Funk), 8-fach und 32-fach Relaismodul; ignoriere 2-fach Relais-Extension
	switch (channels)
	{
		case 4:
		{
			// nichts beim 4-Kanal Funksteckdosensender
			break;
		}
		case 8:
		{
			spi_relais_8(r1);
			break;
		}
		case 32:
		{
			spi_relais_32(r1, r2, r3, r4);
			break;
		}
	}
}

/*
void spi_dimmer(uint8_t d)
{
char cSREG = SREG; // store SREG value
cli(); // interrupts sperren damit diese Funktion nicht von anderen Interrupts unterbrochen werden kann

spi_port &= ~_BV(spi_cs3_bit);

SPDR = d;
while(!(SPSR & _BV(SPIF)));
// erzeugt steigende Flanke an /CS3 -> neue Daten zu den Ausgaengen durchschalten
spi_port |= _BV(spi_cs3_bit);

if ((cSREG & _BV(SREG_I)) != 0) {
sei(); // enable interrupts if enabled before entering this function
}
}
*/

uint8_t spi_gira1(uint8_t leds_in)
{
	uint8_t leds_gira1 = 0;

	if ((leds_in & _BV(0)) != 0)
	{
		leds_gira1 |= _BV(3);
	}
	if ((leds_in & _BV(1)) != 0)
	{
		leds_gira1 |= _BV(1);
	}
	if ((leds_in & _BV(2)) != 0)
	{
		leds_gira1 |= _BV(4);
	}
	if ((leds_in & _BV(3)) != 0)
	{
		leds_gira1 |= _BV(2);
	}
	if ((leds_in & _BV(4)) != 0)
	{
		leds_gira1 |= _BV(5);
	}
	if ((leds_in & _BV(5)) != 0)
	{
		leds_gira1 |= _BV(6);
	}
	if ((leds_in & _BV(7)) != 0) // Hintergrundbeleuchtung
	{
		leds_gira1 |= _BV(7);
	}

	// HACK: normalerweise sollten die Tasterzust?nde nur bei CS auf Low gelesen werden.
	// Da die Schaltung des Buskopplers jedoch einen Fehler hat, funktioniert es zuf?lligerweise so,
	// dass bei CS=High die Tasterzust?nde gelesen werden k?nnen, da in diesem Moment kein anderer
	// Baustein sendet.
	// Die Schaltung sollte folgenderma?en korrigiert werden:
	// 1) Tristate Puffer f?r MISO an jedem Gira Port. Durchschalten mit CS = LOW -> 74HC125
	// 2) Pin 3 und 7 des Gira Steckers sollte an einen ATmega Port angeschlossen sein und die Richtung
	//    der Daten angeben: Low->High: Output durchschalten; High = Daten vom 74HC165 lesen; Low = Daten
	//    der Taster in Register von 74HC165 laden
	//
	// Pin 3,7 auf Low
	// CS auf Low -> Tasterzust?nde werden ins 74HC165 Register geladen
	// SPDR mit led Wert setzen
	// Pin 3,7 auf High -> steigende Flanke bringt led Werte zu Outputs des 74HC595
	// SPDR mit irgendeinem Wert setzen
	// SPDR lesen -> Tasterwerte
	// CS auf High

	cli();

	spi_port &= ~_BV(spi_cs2_bit); // CS auf low

	// LED Werte zum 74HC595 uebertragen
	SPDR = leds_gira1;
	while (!(SPSR& _BV(SPIF)));

	if (thisBuskopplerAddress == 22)
	{
		// erzeugt steigende Flanke an CS2 -> neue Daten zu den Ausgaengen durchschalten
		spi_port |= _BV(spi_cs2_bit); // CS auf high
	}
	else
	{
		// erzeugt steigende Flanke an gira1_io_bit (PORTD bit 0) -> 74HC595 schaltet Daten zu Ausgaengen durch
		gira1_io_port &= ~_BV(gira1_io_bit); // set io-pin auf Low - zur Sicherheit nochmals auf Low setzen
		gira1_io_port |= _BV(gira1_io_bit); // set io-pin auf High - bereit zum Lesen der Tasterwerte aus dem 74HC165
	}

	// Taster Zustaende lesen
	SPDR = leds_gira1;
	while(!(SPSR & _BV(SPIF)));
	uint8_t taster = SPDR; // gleichzeitig werden die Tasterzustaende gelesen

	if (thisBuskopplerAddress != 22)
	{
		// CS abschalten
		gira1_io_port &= ~_BV(gira1_io_bit); // set io-pin auf Low - Tasterwerte landen direkt und andauernd im 74HC165 Input Register
		spi_port |= _BV(spi_cs2_bit); // CS auf high
	}

	sei();

	uint8_t tasterBits = 0xFF;

	if ((taster & _BV(1)) == 0)
	{
		tasterBits &= ~_BV(0);
	}
	if ((taster & _BV(0)) == 0)
	{
		tasterBits &= ~_BV(1);
	}
	if ((taster & _BV(3)) == 0)
	{
		tasterBits &= ~_BV(2);
	}
	if ((taster & _BV(2)) == 0)
	{
		tasterBits &= ~_BV(3);
	}
	if ((taster & _BV(5)) == 0)
	{
		tasterBits &= ~_BV(4);
	}
	if ((taster & _BV(4)) == 0)
	{
		tasterBits &= ~_BV(5);
	}

	return tasterBits;
}

uint8_t spi_gira2(uint8_t leds_in)
{
	// Buskoppler 21 kann nur einen Port bedienen
	if (thisBuskopplerAddress == 22)
	{
		return 0xFF;
	}

	// hack - nur ein modul
	//return 0xff;

	uint8_t leds_gira2 = 0;
	if ((leds_in & _BV(0)) != 0)
	{
		leds_gira2 |= _BV(3);
	}
	if ((leds_in & _BV(1)) != 0)
	{
		leds_gira2 |= _BV(1);
	}
	if ((leds_in & _BV(2)) != 0)
	{
		leds_gira2 |= _BV(4);
	}
	if ((leds_in & _BV(3)) != 0)
	{
		leds_gira2 |= _BV(2);
	}
	if ((leds_in & _BV(4)) != 0)
	{
		leds_gira2 |= _BV(5);
	}
	if ((leds_in & _BV(5)) != 0)
	{
		leds_gira2 |= _BV(6);
	}
	if ((leds_in & _BV(7)) != 0) // Hintergrundbeleuchtung
	{
		leds_gira2 |= _BV(7);
	}

	cli();
	spi_port &= ~_BV(spi_cs4_bit); // CS auf low

	// LED Werte zum 74HC595 übertragen
	SPDR = leds_gira2;
	while (!(SPSR& _BV(SPIF)));

	// erzeugt steigende Flanke an gira2_io_bit (PORTD bit 1) -> 74HC595 schaltet Daten zu Ausgaengen durch
	gira2_io_port &= ~_BV(gira2_io_bit); // set io-pin auf Low - zur Sicherheit nochmals auf Low setzen
	gira2_io_port |= _BV(gira2_io_bit); // set io-pin auf High - bereit zum Lesen der Tasterwerte aus dem 74HC165

	// Taster Zustaende lesen
	SPDR = leds_gira2;
	while(!(SPSR & _BV(SPIF)));
	uint8_t taster = SPDR; // gleichzeitig werden die Tasterzustaende gelesen

	// CS abschalten
	gira2_io_port &= ~_BV(gira2_io_bit); // set io-pin auf Low - Tasterwerte landen direkt und andauernd im 74HC165 Input Register
	spi_port |= _BV(spi_cs4_bit); // CS auf high

	sei();

	uint8_t tasterBits = 0xFF;

	if ((taster & _BV(1)) == 0)
	{
		tasterBits &= ~_BV(0);
	}
	if ((taster & _BV(0)) == 0)
	{
		tasterBits &= ~_BV(1);
	}
	if ((taster & _BV(3)) == 0)
	{
		tasterBits &= ~_BV(2);
	}
	if ((taster & _BV(2)) == 0)
	{
		tasterBits &= ~_BV(3);
	}
	if ((taster & _BV(5)) == 0)
	{
		tasterBits &= ~_BV(4);
	}
	if ((taster & _BV(4)) == 0)
	{
		tasterBits &= ~_BV(5);
	}

	return tasterBits;
}

/**
*
* spi_mcp2515_0
*
* Datenübertragung an den MCP2515
* anz Bytes werden von Adresse spi_ptr an den MCP2515 übertragen.
* Gleichzeitig werden vom MCP2515 empfangene Daten nach Adresse spi_ptr gespeichert.
*
*/

void spi_mcp2515_0(uint8_t *spi_ptr, uint8_t anz)
{
	spi_port &= ~_BV(spi_cs0_bit);
	while (anz--)
	{
		SPDR = *spi_ptr;
		while (!(SPSR& _BV(SPIF)));
		*spi_ptr++ = SPDR;
	}
	spi_port |= _BV(spi_cs0_bit);
}

/**
*
* spi_const_mcp2515_0
*
* send constant data to MCP2515 CAN controller
* The first byte, that points to constant_ptr, is the number of bytes to send.
* The data from the MCP2515 will be returned in buf.
*/

void spi_const_mcp2515_0(uint8_t *buf, const uint8_t *constant_ptr)
{
	uint8_t anz = pgm_read_byte(constant_ptr);
	memcpy_P(buf, constant_ptr + 1, anz);
	spi_mcp2515_0(buf, anz);
}

