/*
* mcp2515.c
*
* Created: 30.05.2017 13:25:41
*  Author: Anton
*/

#include <avr/pgmspace.h>

#include "spi.h"
#include "mcp2515.h"

/**
* Set Reset:
* Software-Reset des MCP2515
*/
const uint8_t mcp2515_bef_reset[]    PROGMEM = {1, MCP2515_RESET};

/**
* Set CAN-Ctrl:
* 0x44 Loopback-Mode, Clockout-Pin enabled, Fclkout = System-Clk / 1
* 0x04 Normal-Mode,   Clockout-Pin enabled, Fclkout = System-Clk / 1
*
*/
const uint8_t mcp2515_bef_configmode[] PROGMEM = {3, MCP2515_WRITE, MCP2515_CANCTRL, 0x84}; // combined config mode and clockout
//const uint8_t mcp2515_bef_readclk[]    PROGMEM = {3, MCP2515_READ,  MCP2515_CANCTRL, 0x00};

/**
* Set Config-Register CNF3, CNF2, CNF1
* Starte mit CNF3, da Adressen von CNF2 und CNF1 unmittelbar darauf folgen
*/

// beim 1. MCP2515 ist SOF low: (Clock-Output eingeschaltet)
// const uint8_t mcp2515_bef0_conf666k[]  PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x01, 0x80, 0x00};
//////const uint8_t mcp2515_bef0_conf500k[]  PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x01, 0x92, 0x00};
// const uint8_t mcp2515_bef0_conf400k[]  PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x02, 0x92, 0x40};
// const uint8_t mcp2515_bef0_conf333k[]  PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x03, 0x92, 0x80};
//////const uint8_t mcp2515_bef0_conf250k[]  PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x04, 0x9B, 0xC0};
// const uint8_t mcp2515_bef0_conf125k[]  PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x04, 0x9B, 0xC1};
// const uint8_t mcp2515_bef0_conf100k[]  PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x04, 0xA4, 0xC1};
// const uint8_t mcp2515_bef0_conf50k[]   PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x04, 0xA4, 0xC3};
const uint8_t mcp2515_bef0_conf25k[]   PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x04, 0xA4, 0xC7};
// const uint8_t mcp2515_bef0_conf10k[]   PROGMEM = {5, MCP2515_WRITE, MCP2515_CNF3, 0x04, 0xA4, 0xD3};

// TXRTSCTRL set to 0x07: pin TX0RTS, TX1RTS and TX2RTS are used to request message transmission of TXB0, TXB1
// and TXB2 buffer (on falling edge)
// BUT: these pins are not used
const uint8_t mcp2515_bef_conf_tpins[] PROGMEM = {3, MCP2515_WRITE, MCP2515_TXRTSCTRL, 0x07};
// RXB0CTRL - RECEIVE BUFFER 0 CONTROL (bit 6-5)
// RXM<1:0>: Receive Buffer Operating Mode
// bit 6-5 RXM<1:0>: Receive Buffer Operating Mode
//                   11 = Turn mask/filters off; receive any message
// bit 2 BUKT: Rollover Enable
//             1 = RXB0 message will rollover and be written to RXB1 if RXB0 is full
const uint8_t mcp2515_bef_conf_rbuf0[] PROGMEM = {3, MCP2515_WRITE, MCP2515_RXB0CTRL,  0x64};
// Auch beimm Receive Buffer 1 mask/filter ausschalten - alle Nachrichten empfangen
const uint8_t mcp2515_bef_conf_rbuf1[] PROGMEM = {3, MCP2515_WRITE, MCP2515_RXB1CTRL,  0x60};
// RXBnSIDH - RECEIVE BUFFER n STANDARD IDENTIFIER HIGH, Low, Extended Identifier High, Extended Identifier Low
const uint8_t mcp2515_bef_conf_mask0[] PROGMEM = {6, MCP2515_WRITE, MCP2515_RXM0SIDH, 0,0,0,0};
const uint8_t mcp2515_bef_conf_mask1[] PROGMEM = {6, MCP2515_WRITE, MCP2515_RXM1SIDH, 0,0,0,0};


// CANINTE - INTERRUPT ENABLE (ADDRESS: 2Bh)
//  bit 7 MERRE: Message Error Interrupt Enable
//  1 = Interrupt on error during message reception or transmission
//  0 = Disabled
//  bit 6 WAKIE: Wakeup Interrupt Enable
//  1 = Interrupt on CAN bus activity
//  0 = Disabled
//  bit 5 ERRIE: Error Interrupt Enable (multiple sources in EFLG register)
//  1 = Interrupt on EFLG error condition change
//  0 = Disabled
//  bit 4 TX2IE: Transmit Buffer 2 Empty Interrupt Enable
//  1 = Interrupt on TXB2 becoming empty
//  0 = Disabled
//  bit 3 TX1IE: Transmit Buffer 1 Empty Interrupt Enable
//  1 = Interrupt on TXB1 becoming empty
//  0 = Disabled
//  bit 2 TX0IE: Transmit Buffer 0 Empty Interrupt Enable
//  1 = Interrupt on TXB0 becoming empty
//  0 = Disabled
//  bit 1 RX1IE: Receive Buffer 1 Full Interrupt Enable
//  1 = Interrupt when message received in RXB1
//  0 = Disabled
//  bit 0 RX0IE: Receive Buffer 0 Full Interrupt Enable
// CANINTF - INTERRUPT FLAG (ADDRESS: 2Ch) (This byte follows CANINTE)
//  bit 7 MERRF: Message Error Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 6 WAKIF: Wakeup Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 5 ERRIF: Error Interrupt Flag (multiple sources in EFLG register)
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 4 TX2IF: Transmit Buffer 2 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 3 TX1IF: Transmit Buffer 1 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 2 TX0IF: Transmit Buffer 0 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 1 RX1IF: Receive Buffer 1 Full Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 0 RX0IF: Receive Buffer 0 Full Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
const uint8_t mcp2515_bef_conf_int[]   PROGMEM = {4, MCP2515_WRITE, MCP2515_CANINTE,
CANINTE_ERRIE | CANINTE_TX0IE | CANINTE_RX1IE | CANINTE_RX0IE, 0};

// BFPCTRL - RXnBF PIN CONTROL AND STATUS
//  bit 3 B1BFE: RX1BF Pin Function Enable
//  1 = Pin function enabled, operation mode determined by B1BFM bit
//  0 = Pin function disabled, pin goes to high-impedance state
//  bit 2 B0BFE: RX0BF Pin Function Enable
//  1 = Pin function enabled, operation mode determined by B0BFM bit
//  0 = Pin Function disabled, pin goes to high-impedance state
//  bit 1 B1BFM: RX1BF Pin Operation Mode
//  1 = Pin is used as interrupt when valid message loaded into RXB1
//  0 = Digital output mode
//  bit 0 B0BFM: RX0BF Pin Operation Mode
//  1 = Pin is used as interrupt when valid message loaded into RXB0
//  0 = Digital output mode
// RX0BF Pin Function Enable; RX1BF Pin Function Enable
const uint8_t mcp2515_bef_conf_rpins[] PROGMEM = {3, MCP2515_WRITE, MCP2515_BFPCTRL, 0x0C};

// CANCTRL - CAN CONTROL REGISTER
//  bit 7-5 REQOP<2:0>: Request Operation Mode
//  000 = Set Normal Operation Mode
//  001 = Set Sleep Mode
//  010 = Set Loopback Mode
//  011 = Set Listen Only Mode
//  100 = Set Configuration Mode
//  All other values for REQOP bits are invalid and should not be used
//  Note: On power-up, REQOP = b?111?
//  bit 4 ABAT: Abort All Pending Transmissions
//  1 = Request abort of all pending transmit buffers
//  0 = Terminate request to abort all transmissions
//  bit 3 OSM: One Shot Mode
//  1 = Enabled. Message will only attempt to transmit one time
//  0 = Disabled. Messages will re-attempt transmission, if required
//  bit 2 CLKEN: CLKOUT Pin Enable
//  1 = CLKOUT pin enabled
//  0 = CLKOUT pin disabled (Pin is in high-impedance state)
//  bit 1-0 CLKPRE <1:0>: CLKOUT Pin Prescaler
//  00 = FCLKOUT = System Clock/1
//  01 = FCLKOUT = System Clock/2
//  10 = FCLKOUT = System Clock/4
//  11 = FCLKOUT = System Clock/8
// CLKOUT Pin Enable; System Clock/1
const uint8_t mcp2515_bef_normalmode[] PROGMEM = {3, MCP2515_WRITE, MCP2515_CANCTRL, 0x04};

// Listen Only Mode; System Clock/8; CLKOUT Pin Enable;
//////const uint8_t mcp2515_bef_pwdnmode[]   PROGMEM = {3, MCP2515_WRITE, MCP2515_CANCTRL, 0x67};

// CANINTF - INTERRUPT FLAG (ADDRESS: 2Ch)
//  bit 7 MERRF: Message Error Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 6 WAKIF: Wakeup Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 5 ERRIF: Error Interrupt Flag (multiple sources in EFLG register)
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 4 TX2IF: Transmit Buffer 2 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 3 TX1IF: Transmit Buffer 1 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 2 TX0IF: Transmit Buffer 0 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 1 RX1IF: Receive Buffer 1 Full Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 0 RX0IF: Receive Buffer 0 Full Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
// EFLG - ERROR FLAG (ADDRESS: 2Dh)
//  bit 7 RX1OVR: Receive Buffer 1 Overflow Flag
//  - Set when a valid message is received for RXB1 and CANINTF.RX1IF = 1
//  - Must be reset by MCU
//  bit 6 RX0OVR: Receive Buffer 0 Overflow Flag
//  - Set when a valid message is received for RXB0 and CANINTF.RX0IF = 1
//  - Must be reset by MCU
//  bit 5 TXBO: Bus-Off Error Flag
//  - Bit set when TEC reaches 255
//  - Reset after a successful bus recovery sequence
//  bit 4 TXEP: Transmit Error-Passive Flag
//  - Set when TEC is equal to or greater than 128
//  - Reset when TEC is less than 128
//  bit 3 RXEP: Receive Error-Passive Flag
//  - Set when REC is equal to or greater than 128
//  - Reset when REC is less than 128
//  bit 2 TXWAR: Transmit Error Warning Flag
//  - Set when TEC is equal to or greater than 96
//  - Reset when TEC is less than 96
//  bit 1 RXWAR: Receive Error Warning Flag
//  - Set when REC is equal to or greater than 96
//  - Reset when REC is less than 96
//  bit 0 EWARN: Error Warning Flag
//  - Set when TEC or REC is equal to or greater than 96 (TXWAR or RXWAR = 1)
//  - Reset when both REC and TEC are less than 96
// TX0IF: Transmit Buffer 0 Empty Interrupt Flag
//////const uint8_t mcp2515_bef_clr_TX0IF[]  PROGMEM = {4, MCP2515_BITMOD,MCP2515_CANINTF, 0x04, 0};

// RXFnSIDH - FILTER n STANDARD IDENTIFIER HIGH
// bit 7-0 SID<10:3>: Standard Identifier Filter Bits <10:3>
// These bits hold the filter bits to be applied to bits <10:3> of the Standard Identifier portion of a
// received message
// RXFnSIDL - FILTER n STANDARD IDENTIFIER LOW
// bit 7-5 SID<2:0>: Standard Identifier Filter Bits <2:0>
// These bits hold the filter bits to be applied to bits <2:0> of the Standard Identifier portion of a
// received message
// bit 4 Unimplemented: Reads as '0'
// bit 3 EXIDE: Extended Identifier Enable
// 1 = Filter is applied only to Extended Frames
// 0 = Filter is applied only to Standard Frames
// bit 2 Unimplemented: Reads as '0
// bit 1-0 EID<17:16>: Exended Identifier Filter Bits <17:16>
// These bits hold the filter bits to be applied to bits <17:16> of the Extended Identifier portion of
// a received message
// RXFnEID8 - FILTER n EXTENDED IDENTIFIER HIGH
// bit 7-0 EID<15:8>: Extended Identifier Bits <15:8>
// These bits hold the filter bits to be applied to bits <15:8> of the Extended Identifier portion of a
// received message
// RXFnEID0 - FILTER n EXTENDED IDENTIFIER LOW
// bit 7-0 EID<7:0>: Extended Identifier Bits <7:0>
// These bits hold the filter bits to be applied to the bits <7:0> of the Extended Identifier portion of
// a received message
//////const uint8_t mcp2515_bef_wfilter0[]   PROGMEM = {6, MCP2515_WRITE, MCP2515_RXF0SIDH, 8, 9, 10, 11};

// 8 Byte ist wohl falsch ... const uint8_t mcp2515_bef_wfilter0[]   PROGMEM = {8, MCP2515_WRITE, MCP2515_RXF0SIDH, 8, 9, 10, 11};
//////const uint8_t mcp2515_bef_rfilter0[]   PROGMEM = {6, MCP2515_READ,  MCP2515_RXF0SIDH, 255, 255, 255, 255};

// CANINTE - INTERRUPT ENABLE (ADDRESS: 2Bh)
//  bit 7 MERRE: Message Error Interrupt Enable
//  1 = Interrupt on error during message reception or transmission
//  0 = Disabled
//  bit 6 WAKIE: Wakeup Interrupt Enable
//  1 = Interrupt on CAN bus activity
//  0 = Disabled
//  bit 5 ERRIE: Error Interrupt Enable (multiple sources in EFLG register)
//  1 = Interrupt on EFLG error condition change
//  0 = Disabled
//  bit 4 TX2IE: Transmit Buffer 2 Empty Interrupt Enable
//  1 = Interrupt on TXB2 becoming empty
//  0 = Disabled
//  bit 3 TX1IE: Transmit Buffer 1 Empty Interrupt Enable
//  1 = Interrupt on TXB1 becoming empty
//  0 = Disabled
//  bit 2 TX0IE: Transmit Buffer 0 Empty Interrupt Enable
//  1 = Interrupt on TXB0 becoming empty
//  0 = Disabled
//  bit 1 RX1IE: Receive Buffer 1 Full Interrupt Enable
//  1 = Interrupt when message received in RXB1
//  0 = Disabled
//  bit 0 RX0IE: Receive Buffer 0 Full Interrupt Enable
// CANINTF - INTERRUPT FLAG (ADDRESS: 2Ch) (This byte follows CANINTE)
//  bit 7 MERRF: Message Error Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 6 WAKIF: Wakeup Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 5 ERRIF: Error Interrupt Flag (multiple sources in EFLG register)
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 4 TX2IF: Transmit Buffer 2 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 3 TX1IF: Transmit Buffer 1 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 2 TX0IF: Transmit Buffer 0 Empty Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 1 RX1IF: Receive Buffer 1 Full Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
//  bit 0 RX0IF: Receive Buffer 0 Full Interrupt Flag
//  1 = Interrupt pending (must be cleared by MCU to reset interrupt condition)
//  0 = No interrupt pending
// Receive Buffer 1 Full Interrupt Enable;
const uint8_t mcp2515_bef_set_int[]    PROGMEM = {4, MCP2515_WRITE, MCP2515_CANINTE, 0x01, 0x04};

uint8_t mcp_buf[14];

void init_mcp2515(void)
{
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_configmode);	// Clockausgang 8Mhz f?r AVR setzen und Config Mode eingeschaltet
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef0_conf25k);		// Bitrate am CAN Bus einstellen
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_conf_tpins);	// TXxRTS-Pins als Input (interner Pullup 100k)
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_conf_rbuf0);	// switch Mask 0 off !!!
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_conf_rbuf1);	// switch Mask 1 off !!!
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_conf_mask0);	// Mask 0 dont care
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_conf_mask1);	// Mask 1 dont care
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_conf_int);		// Interrupt-Mask off
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_conf_rpins);	// RXxBF-Pins als Output
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_normalmode);	// Konfiguration beenden (WRITE to CANCTRL, 0x04 = normal mode)
	spi_const_mcp2515_0(mcp_buf, mcp2515_bef_set_int); 		// Receive Buffer 1 Full Interrupt Enable
}
