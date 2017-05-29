/*
 * bklib.h
 *
 * Created: 29.05.2017 15:06:19
 *  Author: Anton
 */ 


#ifndef BKLIB_H_
#define BKLIB_H_

#include <avr/eeprom.h>
#include "bkid.h"
#include "bkprotocol.h"
#include "bkhardware.h"

#define FIRMWARE_VERSION			178
#define MAX_COMMANDS				2


// 50 ticks mean one second
#define TIMER_VALUE_FOR_1_SECOND	50
#define TIMER_VALUE_FOR_100_MS		5

#if defined (__AVR_ATmega32A__)
#define EEProcessorType	2
#elif defined (__AVR_ATmega16A__)
#define EEProcessorType	1
#endif


void taster_init(void);
uint8_t get_taster(void);

#define ERROR_NO                    0x00
#define ERROR_DIMMER                0x01
#define ERROR_DIMMER_TIMER_OVERRUN  0x02
#define ERROR_DIMMER_CHANNEL_WRONG  0x04

#define CAN_ADDRESS_ARRAY_SIZE_SMALL	25
#define CAN_ADDRESS_ARRAY_SIZE_LARGE	45

#define DEVICE_MODULE_ARRAY_SIZE_SMALL	8
#define DEVICE_MODULE_ARRAY_SIZE_LARGE	32


// STRUCTURES
typedef struct module_var_typ
{
	uint8_t commands[MAX_COMMANDS];
	uint16_t durations[MAX_COMMANDS];	// time in 0,1 seconds
	uint8_t ticksPerDurationLeft; // Anzahl Timer-Ticks für eine "duration"-Einheit
	uint8_t state;
	uint8_t last_state;
	uint32_t state32;
} module_var_typ;


typedef struct module_parm_typ_small {
	uint8_t  typ;
	uint8_t  hw_nr;
	uint16_t parm1;
	uint16_t parm2;
	uint16_t parm3;
	uint16_t parm4;
	uint8_t  parm5;
	canAddressType addr[DEVICE_MODULE_ARRAY_SIZE_SMALL];
	module_var_typ *var;
} module_parm_typ_small;

typedef struct module_parm_typ_large {
	uint8_t  typ;
	uint8_t  hw_nr;
	uint16_t parm1;
	uint16_t parm2;
	uint16_t parm3;
	uint16_t parm4;
	uint8_t  parm5;
	canAddressType addr[DEVICE_MODULE_ARRAY_SIZE_LARGE];
	module_var_typ *var;
} module_parm_typ_large;



extern volatile uint8_t error_flags;

extern module_var_typ module_var[DEVICE_MODULE_ARRAY_SIZE];

extern PROGMEM const module_parm_typ module_parm[DEVICE_MODULE_ARRAY_SIZE];
//extern const module_parm_typ module_parm[module_anz] __attribute__ ((section (".ftext")));

extern EEMEM uint16_t eeBuskopplerVersion;
extern EEMEM uint8_t eeBuskopplerNr;
extern EEMEM uint8_t eeFirmwareOK;
extern EEMEM uint8_t eeShouldEnterBootloader;



#endif /* BKLIB_H_ */