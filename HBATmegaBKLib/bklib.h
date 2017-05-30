/*
 * bklib.h
 *
 * Created: 29.05.2017 15:06:19
 *  Author: Anton
 */ 


#ifndef BKLIB_H_
#define BKLIB_H_

#include <avr/eeprom.h>
#inlcude "bkmem.h"
#include "bkid.h"
#include "bkprotocol.h"
#include "bkhardware.h"

#define FIRMWARE_VERSION				178
#define MAX_COMMANDS					2
#define CAN_ADDRESS_ARRAY_SIZE_SMALL	25
#define CAN_ADDRESS_ARRAY_SIZE_LARGE	45
#define CAN_ADDRESS_ARRAY_SIZE CAN_ADDRESS_ARRAY_SIZE_SMALL


// 50 ticks mean one second
#define TIMER_VALUE_FOR_1_SECOND		50
#define TIMER_VALUE_FOR_100_MS			5


// function prototypes
int bk_init(void *bootloaderAddress);

void taster_init(void);
uint8_t get_taster(void);

#define ERROR_NO						0x00
#define ERROR_DIMMER					0x01
#define ERROR_DIMMER_TIMER_OVERRUN		0x02
#define ERROR_DIMMER_CHANNEL_WRONG		0x04

// Macros
#define _BV(bit) \
	(1 << (bit))

// STRUCTURES
typedef struct module_var_typ
{
	uint8_t commands[MAX_COMMANDS];
	uint16_t durations[MAX_COMMANDS];	// time in 0,1 seconds
	uint8_t ticksPerDurationLeft; // number of timer-ticks for one "duration"-unit
	uint8_t state;
	uint8_t last_state;
	uint32_t state32;
} module_var_typ;


typedef struct module_parm_typ {
	uint8_t  typ;
	uint8_t  hw_nr;
	uint16_t parm1;
	uint16_t parm2;
	uint16_t parm3;
	uint16_t parm4;
	uint8_t  parm5;
	canAddressType addr[CAN_ADDRESS_ARRAY_SIZE];
	module_var_typ *var;
} module_parm_typ;


#endif /* BKLIB_H_ */