/*
 * HBATmegaBKLib.c
 *
 * Created: 29.05.2017 14:05:26
 * Author : Anton
 */ 

#include <avr/io.h>
#include <avr/eeprom.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>
#include <avr/power.h>
#include <avr/wdt.h>
#include <util/delay.h>

#include "bklib.h"
#include "spi.h"
#include "can.h"
#include "mcp2515.h"

uint8_t error_flags;
module_var_typ module_var[DEVICE_MODULE_ARRAY_SIZE];

int bk_init(void *bootloaderAddress)
{
	uint8_t shouldEnterBootloader = eeprom_read_byte(&eeShouldEnterBootloader);
	if (shouldEnterBootloader == 1) {
		cli();	// stop interrupts
		eeprom_write_byte(&eeShouldEnterBootloader, 0); // Should NOT enter boot loader on next reboot
		eeprom_busy_wait();
		GICR = _BV(IVCE);
		GICR = _BV(IVSEL); // move interrupt vectors to boot sector
		void *bl = bootloaderAddress;
		goto *bl;
	}
	
	// switch on watchdog and set timeout to 2 seconds
	//WDTCR = _BV(WDE)| _BV(WDP1) | _BV(WDP1) | _BV(WDP0);
	wdt_enable(WDTO_2S);

	// Buskoppler Nummer vom EEPROM lesen
	thisBuskopplerAddress = eeprom_read_byte(&eeBuskopplerNr);
	
	error_flags = ERROR_NO;
	uint8_t mcp_buf[14];

	/**
 	 * RESETX_PD3 (PORT-D bit3) als Output-Port konfigurieren und auf Low setzen.
	 * Bei der 32-fach Relais Platine bedeutet das, dass bei den TPIC6B595 der /G
	 * Pin auf High gesetzt wird (Inverter dazwischen). Dies wiederum bedeutet, dass
	 * keine Daten auf die Ausgaenge geschaltet werden (s.u.).
	 *
	 * When output enable (G) is held high, all data in the output buffers is held
	 * low and all drain outputs are off.
	 * When G is held low, data from the storage register is transparent to the output buffers.
	 * When data in the output buffers is low, the DMOS-transistor outputs are off. When data
	 * is high, the DMOStransistor outputs have sink-current capability.
	 */
	resetx_pd3_ddr   |=  _BV(resetx_pd3_bit);
	resetx_pd3_port  &=  ~_BV(resetx_pd3_bit);	// externen Reset (Port D Bit 3) beginnen

	// set led_bit (bit6) of DDRD to high -> PORTD bit 6 as OUTPUT port
	// nicht auf jeder Buskoppler Platine belegt
	led1_ddr        |=  _BV(led1_bit);				// DDRD - led1_bit = 6
	led1_port       |=  _BV(led1_bit);				// PORTD led1_bit auf high -> LED an
	// set led_bit (bit7) of DDRD to high -> PORTD bit 7 as OUTPUT port
	led2_ddr        |=  _BV(led2_bit);				// DDRD - led2_bit = 7
	led2_port       |=  _BV(led2_bit);				// PORTD led2_bit auf high -> LED an

	// An PD1 kann der Bewegungssensor angeschlossen werden: als input Port konfigurieren
	bewegungssensor_io_ddr &= (uint8_t) ~_BV(bewegungssensor_io_bit);	// set as input port
	bewegungssensor_io_port |= _BV(bewegungssensor_io_bit);	// Pullup einschalten
	
	PORTA          |= 0xFC;		// Pullups an PORTA einschalten
	PORTC          |= 0xC0;		// Pullups an PORTC einschalten

	//  TCCR0         =   (_BV(WGM00) | _BV(WGM01) | _BV(COM01) | _BV(COM00) | _BV(CS01));
	//  OCR0	        =   0xC0;
	//  pwm_ddr       |=  _BV(pwm_bit);  			// PWM-Pin als Ausgang

	// RS von CAN Controller auf low
	drv_pwdn1_ddr  |=  _BV(drv_pwdn1_bit);	// drv_pwdn1_bit = 4 = high = OUTPUT
	drv_pwdn1_port &= ~_BV(drv_pwdn1_bit);	// bit 4 PORTD to low

	spi_master_init();


	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_reset);		// Software-Reset an MCP2515
	_delay_us(15000);										// wait, until MCP2515 has processed the reset

	resetx_pd3_port |= _BV(resetx_pd3_bit);					// RESETX_PD3 auf 1; externen Reset (Port D Bit 3) beenden

	//init_mcp2515();

	GICR |= 0x40; // Enable INT0

	//can_init_msgs(); // Initialisiere CAN buffer
	//
	//scheduler();

	return 0;
}

