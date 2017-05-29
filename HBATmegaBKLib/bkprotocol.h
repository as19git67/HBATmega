/*
 * bkprotocol.h
 *
 * Created: 29.05.2017 15:37:07
 *  Author: Anton
 */ 


#ifndef BKPROTOCOL_H_
#define BKPROTOCOL_H_

extern volatile uint8_t thisBuskopplerAddress;

// Maximale Anzahl Bytes in der CAN Nachricht
#define CAN_DATA_SIZE_MAX 8

// Struktur der Addresse, wie sie in tab.c verwendet wird
typedef struct canAddress {
	uint8_t targetBuskopplerNumber;	// Nummer des Buskopplers an den die Nachricht gerichtet ist
	uint8_t targetModuleNumber;		// Nummer des Moduls des gewaehlten Buskopplers an den die Nachricht gerichtet ist
	uint8_t senderBuskopplerNumber;	// Nummer des sendenden Buskopplers
} canAddressType;

typedef struct canMessageHeader {
	uint8_t targetBuskopplerNumber;	// Nummer des Buskopplers an den die Nachricht gerichtet ist
	uint8_t targetModuleNumber;		// Nummer des Moduls des gewaehlten Buskopplers an den die Nachricht gerichtet ist
	uint8_t messageType;			// Nachrichtentyp (manchmal keine weiteren Daten notwendig)
	uint8_t senderBuskopplerNumber;	// Nummer des sendenden Buskopplers
	uint8_t messageDataSize;		// Anzahl der Bytes, die zusaetzlich als Daten gesendet werden
} canMessageHeaderType;

typedef uint8_t canData[CAN_DATA_SIZE_MAX];

// von den maximal verfuegbaren Datenbytes 2 Bytes fuer Adresse, 1 Byte fuer Pruefsumme
// und 1 Byte fuer die Anzahl Bytes abziehen ( = 4 Bytes)
#define CAN_FIRMWARE_DATA_BLOCK_HEADER_SIZE 4
#define CAN_FIRMWARE_DATA_BLOCK_SIZE_MAX CAN_DATA_SIZE_MAX - CAN_FIRMWARE_DATA_BLOCK_HEADER_SIZE

typedef struct canMessageFirmwareDataBlock {
	uint16_t             address;
	uint8_t              checksum;
	uint8_t              byteCount;
	uint8_t              data[CAN_FIRMWARE_DATA_BLOCK_SIZE_MAX];
} canMessageFirmwareBlockDataType;

// bit 0 ist fuer Gueltigkeit Datum
#define DATE_VALID 0
// bit 1 ist fuer Gueltigkeit Zeit
#define TIME_VALID 1
// bit 2 ist fuer Gueltigkeit Wochentag
#define WEEKDAY_VALID 2

typedef struct canMessageDateTimeDataBlock {
	uint8_t					dateTimeIsValid;	// wenn jeweiliges Bit gesetzt, dann ist entspr. Wert gueltig
	uint8_t					yearHigh;
	uint8_t					yearLow;
	uint8_t					month;
	uint8_t					day;
	uint8_t					weekday;
	uint8_t					hour;
	uint8_t					minutes;
} canMessageDateTimeDataBlockType;

typedef struct canMessageKlimaRuleBlock1 {
	uint8_t					id;
	uint8_t					event;
	uint8_t					action;
	uint8_t					conditions[4];
} canMessageKlimaRuleBlock1Type;

typedef struct canMessageKlimaRuleBlock2 {
	uint8_t					conditions[8];
} canMessageKlimaRuleBlock2Type;

// Funktions Prototypen
uint8_t checkcrc(uint8_t byteCount, uint8_t bytes[]);
uint8_t sendCanMessage0(uint8_t targetBuskopplerNumber, uint8_t targetModuleNumber, uint8_t senderBuskopplerNumber, uint8_t messageType);
uint8_t sendCanMessage1(uint8_t targetBuskopplerNumber, uint8_t targetModuleNumber, uint8_t senderBuskopplerNumber, uint8_t messageType, uint8_t dataByte0);
uint8_t sendCanMessage1Word(uint8_t targetBuskopplerNumber, uint8_t targetModuleNumber, uint8_t senderBuskopplerNumber, uint8_t messageType, uint16_t dataWord0);
uint8_t sendCanMessage2(uint8_t targetBuskopplerNumber, uint8_t targetModuleNumber, uint8_t senderBuskopplerNumber, uint8_t messageType, uint8_t dataByte0, uint8_t dataByte1);
uint8_t sendCanMessageX(uint8_t targetBuskopplerNumber, uint8_t targetModuleNumber, uint8_t senderBuskopplerNumber, uint8_t messageType, uint8_t messageDataSize, uint8_t messageData[]);
uint8_t sendCanMessageFirmwareBlock(
uint8_t  targetBuskopplerNumber,
uint8_t  senderBuskopplerNumber,
uint16_t address,
uint8_t  byteCount,
uint8_t  dataBlock[]);

uint8_t sendMsgAck0(uint8_t targetBuskopplerNumber, uint8_t messageType);
uint8_t sendMsgAck(uint8_t targetBuskopplerNumber, uint8_t messageType, uint8_t returnValue);
uint8_t sendMsgAckW(uint8_t targetBuskopplerNumber, uint8_t messageType, uint16_t returnValue);
uint8_t sendMsgAckArray(uint8_t targetBuskopplerNumber, uint8_t messageType, uint8_t dataSize, uint8_t returnDataArray[]);

// Nachrichtentypen
#define message_undefined   0
#define key_pressed			1
#define key_long_pressed	2
#define key_released		3
#define key_long_released	4

#define key_up_diff			0
#define	key_down_diff		4
#define	key_switch_diff		8
#define key_on_diff			12
#define key_off_diff		16

#define key_up_pressed			key_pressed	//1
#define key_up_long_pressed 	key_long_pressed	//2
#define key_up_released			key_released	//3
#define key_up_long_released	key_long_released	//4

#define key_down_pressed		key_pressed+key_down_diff		//5
#define key_down_long_pressed	key_long_pressed+key_down_diff		//6
#define key_down_released		key_released+key_down_diff		//7
#define key_down_long_released	key_long_released+key_down_diff		//8

#define key_switch_pressed		key_pressed+key_switch_diff		//9
#define key_switch_long_pressed	key_long_pressed+key_switch_diff   	//10
#define key_switch_released		key_released+key_switch_diff		//11
#define key_switch_long_released key_long_released+key_switch_diff	//12

#define key_on_pressed	 		key_pressed+key_on_diff	// 13
#define key_off_pressed	 		key_pressed+key_off_diff	// 17

#define st_jalousie_unten				22
#define st_jalousie_mitte				23
#define st_jalousie_oben				24
#define do_bg_light_switch_on			25
#define do_bg_light_switch_off			26
#define st_klima_helligkeit				27
#define st_klima_windgeschwindigkeit	28
#define st_klima_temperatur				29
#define do_led_switch_on				30
#define do_led_switch_off				31
#define do_jalousie_watchdog_reset		32
#define do_jalousie_kippen				33
#define do_jalousie_runter_kippen		34
#define do_rollo_runter_ritze			35
// Rolladen Stellung 1 anfahren
#define do_rollo_stellung_1				36
#define st_relais_on					37
#define st_relais_off					38
#define do_all_relais_off				39
#define do_on_auto_off					40
#define st_ftk_closed					41
#define st_ftk_open						42
#define do_rollo_move_up				43
#define do_rollo_move_up_and_lock		44
#define do_rollo_unlock					45
#define st_praesenz_detected			46
// can_message_type fuer Firmwareupdate benoetigt
//#define CanMsgResultByte					254
//#define CanMsgResultWord					253
//#define CanMsgResultString				252
#define CanMsgAck							251

#define CanMsgGetFirmwareVersion			249
#define CanMsgGetBootloaderVersion			248
#define CanMsgGetProcessorType				247
#define CanMsgGetBuskopplerAddress			246
#define CanMsgWriteFirmwareBlock			245
#define CanMsgCancelFirmwareUpdate			244
#define CanMsgReset							243
#define CanMsgEnterBootloader				242
#define CanMsgPing							241
#define CanMsgEcho							240
#define CanMsgGetRelaisState				239
#define CanMsgCommitFirmwareUpdate			238
#define CanMsgWatchdogReset					237
#define CanMsgGetKlimaState					236
#define CanMsgKlimaRuleTrue					235
#define CanMsgSetDateTime					234
#define CanMsgGetDateTime					233
#define CanMsgKlimaUpdateRule1				232
#define CanMsgKlimaUpdateRule2				231
#define CanMsgGetKlimaTemps					230
#define CanMsgDebugInfo						229




#endif /* BKPROTOCOL_H_ */