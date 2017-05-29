/**
 * \file
 *
 * \brief User board configuration template
 *
 */
/*
 * Support and FAQ: visit <a href="http://www.atmel.com/design-support/">Atmel Support</a>
 */

#ifndef CONF_BOARD_H
#define CONF_BOARD_H

#define BUSKOPPLER_NR				1

// External oscillator settings.
// Uncomment and set correct values if external oscillator is used.

// External oscillator frequency
#define BOARD_XOSC_HZ          4000000

#define BOOTSIZE				1024
#define MT_BOOTLOADER_ADDRESS	0x7800

// small size
#define module_parm_typ			module_parm_typ_small
#define DEVICE_MODULES_SIZE		DEVICE_MODULES_SIZE_SMALL
#define CAN_ADDRESS_ARRAY_SIZE		25

// External oscillator type.
//!< External clock signal
//#define BOARD_XOSC_TYPE        XOSC_TYPE_EXTERNAL
//!< 32.768 kHz resonator on TOSC
//#define BOARD_XOSC_TYPE        XOSC_TYPE_32KHZ
//!< 0.4 to 16 MHz resonator on XTALS
//#define BOARD_XOSC_TYPE        XOSC_TYPE_XTAL

// External oscillator startup time
//#define BOARD_XOSC_STARTUP_US  500000

#endif // CONF_BOARD_H
