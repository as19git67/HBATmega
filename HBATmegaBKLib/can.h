/*
 * can.h
 *
 * Created: 30.05.2017 13:19:48
 *  Author: Anton
 */ 


#ifndef CAN_H_
#define CAN_H_

extern volatile uint8_t can_txd0_cnt;
extern volatile uint8_t can_rxd0_cnt;
extern volatile uint8_t can_rxd1_cnt;
extern volatile uint8_t can_interrupt_enable_merker;

// Array index in can_msg_typ
#define can_rec_adresse 	0	// TXB0SIDH - Standard Identifier Bits <10:3>

/*
bit 7-5 SID<2:0>: Standard Identifier Bits <2:0>
bit 4 Unimplemented: Reads as '0'
bit 3 EXIDE: Extended Identifier Enable
 1 = Message will transmit extended identifier
 0 = Message will transmit standard identifier
bit 2 Unimplemented: Reads as '0'
bit 1-0 EID<17:16>: Extended Identifier Bits <17:16>
*/
#define can_TXBnSIDL		1	// TXBnSIDL: Modul-Number will be stored in SID<2:0> and EID<17:16>

#define can_message_type	2	// TXB0EID8 - Extended Identifier Bits <15:8>
#define can_sende_adresse	3	// TXB0EID0 - Extended Identifier Bits <7:0>
#define can_message_size    4	// TXB0DLC - bit 3-0 DLC<3:0>: Data Length Code
#define can_message_data    5

#define can_module_mask		0x1F
#define can_module_maski	0xE0

#define can_extended_id 	0x08

// The following macro moves the bits of a number (from 0 to 31) into
// the SID<2:0> and EID<17:16> of the TXBnSIDL Registers. EXIDE is always set true.
#define ModulNr2TXBnSIDL(X) ((0x03 & X) | ((0x1C & X) << 3) | can_extended_id)
#define TXBnSIDL2ModulNr(X) ((0x03 & X) | ((0xE0 & X) >> 3))

// Number of bytes, which can be used as payload data of a single CAN message
#define CAN_MSG_DATA_SIZE 8

//typedef uint8_t can_address_t[4];	// Die ersten 4 Bytes von can_msg_t
typedef uint8_t can_msg_t[4 + 1 + CAN_MSG_DATA_SIZE];	// address, data byte counter, data

#define can_rxd0_buf_size	16
#define can_txd0_buf_size	16

uint8_t can_get_status(void);
void can_init_msgs(void);
can_msg_t *can_assign_txd0_msg(void);
void can_put_txd0_msg(void);
can_msg_t *can_get_rxd0_msg(void);
void can_free_rxd0_msg(void);
uint8_t can_assign_rxd0_msg(can_msg_t **my_msg_ptr);
uint8_t hasFreeTxMsg(void);

uint8_t getCanMessageDataByte0(can_msg_t *can_message);
uint8_t getCanMessageDataByte1(can_msg_t *can_message);
uint8_t* getCanMessageDataByteArray(can_msg_t *can_message);
uint8_t getCanMessageDatasize(can_msg_t *can_message);
uint8_t getCanMessageModuleNumber(can_msg_t *can_message);
uint8_t getCanMessageType(can_msg_t *can_message);
uint8_t getCanMessageSender(can_msg_t *can_message);

#endif /* CAN_H_ */