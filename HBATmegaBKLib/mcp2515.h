/*
* mcp2515.h
*
* Created: 30.05.2017 13:25:55
*  Author: Anton
*/


#ifndef MCP2515_H_
#define MCP2515_H_

/**
*
*	MCP2515 Register:
*
*/

#define MCP2515_RXF0SIDH	0x00
#define MCP2515_RXF0SIDL	0x01
#define MCP2515_RXF0EID8	0x02
#define MCP2515_RXF0EID0	0x03
#define MCP2515_RXF1SIDH	0x04
#define MCP2515_RXF1SIDL	0x05
#define MCP2515_RXF1EID8	0x06
#define MCP2515_RXF1EID0	0x07
#define MCP2515_RXF2SIDH	0x08
#define MCP2515_RXF2SIDL	0x09
#define MCP2515_RXF2EID8	0x0A
#define MCP2515_RXF2EID0	0x0B
#define MCP2515_BFPCTRL		0x0C
#define MCP2515_TXRTSCTRL   0x0D
#define MCP2515_CANSTAT		0x0E
#define MCP2515_CANCTRL		0x0F
#define MCP2515_RXF3SIDH	0x10
#define MCP2515_RXF3SIDL	0x11
#define MCP2515_RXF3EID8	0x12
#define MCP2515_RXF3EID0	0x13
#define MCP2515_RXF4SIDH	0x14
#define MCP2515_RXF4SIDL	0x15
#define MCP2515_RXF4EID8	0x16
#define MCP2515_RXF4EID0	0x17
#define MCP2515_RXF5SIDH	0x18
#define MCP2515_RXF5SIDL	0x19
#define MCP2515_RXF5EID8	0x1A
#define MCP2515_RXF5EID0	0x1B
#define MCP2515_TEC		    0x1C
#define MCP2515_REC		    0x1D
#define MCP2515_RXM0SIDH	0x20
#define MCP2515_RXM0SIDL	0x21
#define MCP2515_RXM0EID8	0x22
#define MCP2515_RXM0EID0	0x23
#define MCP2515_RXM1SIDH	0x24
#define MCP2515_RXM1SIDL	0x25
#define MCP2515_RXM1EID8	0x26
#define MCP2515_RXM1EID0	0x27
#define MCP2515_CNF3		0x28
#define MCP2515_CNF2		0x29
#define MCP2515_CNF1		0x2A

#define CANINTE	      0x2b
#  define CANINTE_MERRE 0x80
#  define CANINTE_WAKIE 0x40
#  define CANINTE_ERRIE 0x20
#  define CANINTE_TX2IE 0x10
#  define CANINTE_TX1IE 0x08
#  define CANINTE_TX0IE 0x04
#  define CANINTE_RX1IE 0x02
#  define CANINTE_RX0IE 0x01
#define CANINTF	      0x2c
#  define CANINTF_MERRF 0x80
#  define CANINTF_WAKIF 0x40
#  define CANINTF_ERRIF 0x20
#  define CANINTF_TX2IF 0x10
#  define CANINTF_TX1IF 0x08
#  define CANINTF_TX0IF 0x04
#  define CANINTF_RX1IF 0x02
#  define CANINTF_RX0IF 0x01
#  define CANINTF_RX (CANINTF_RX0IF | CANINTF_RX1IF)
#  define CANINTF_TX (CANINTF_TX2IF | CANINTF_TX1IF | CANINTF_TX0IF)
#  define CANINTF_ERR (CANINTF_ERRIF)
#define EFLG	      0x2d
#  define EFLG_EWARN	0x01
#  define EFLG_RXWAR	0x02
#  define EFLG_TXWAR	0x04
#  define EFLG_RXEP	0x08
#  define EFLG_TXEP	0x10
#  define EFLG_TXBO	0x20
#  define EFLG_RX0OVR	0x40
#  define EFLG_RX1OVR	0x80

#define MCP2515_CANINTE		0x2B
#define MCP2515_CANINTF		0x2C
#define MCP2515_EFLG		0x2D
#define MCP2515_TXB0CTRL	0x30
#define MCP2515_TXB1CTRL	0x40
#define MCP2515_TXB2CTRL	0x50
#  define TXBCTRL_ABTF	0x40
#  define TXBCTRL_MLOA	0x20
#  define TXBCTRL_TXERR 0x10
#  define TXBCTRL_TXREQ 0x08
#define MCP2515_RXB0CTRL	0x60
#define MCP2515_RXB0SIDH	0x61
#define MCP2515_RXB1CTRL	0x70
#define MCP2515_RXB1SIDH	0x71


#define MCP2515_TX_INT		0x1C		// Enable all transmit interrupts
#define MCP2515_TX01_INT	0x0C		// Enable TXB0 and TXB1 interrupts
#define MCP2515_RX_INT		0x03		// Enable receive interrupts
#define MCP2515_NO_INT		0x00		// Disable all interrupts

#define MCP2515_TX01_MASK	0x14
#define MCP2515_TX_MASK		0x54


/**
*
*	SPI Befehle:
*
*/

#define MCP2515_WRITE		0x02

#define MCP2515_READ		0x03

#define MCP2515_BITMOD		0x05

#define MCP2515_LOAD_TX0	0x40
#define MCP2515_LOAD_TX1	0x42
#define MCP2515_LOAD_TX2	0x44

#define MCP2515_RTS_TX0		0x81
#define MCP2515_RTS_TX1		0x82
#define MCP2515_RTS_TX2		0x84
#define MCP2515_RTS_ALL		0x87

#define MCP2515_READ_RX0	0x90
#define MCP2515_READ_RX1	0x94

#define MCP2515_READ_STATUS	0xA0

#define MCP2515_RX_STATUS	0xB0

#define MCP2515_RESET		0xC0


/**
*
*	Bits in CANCTRL:
*
*/

#define MODE_NORMAL     	0x00
#define MODE_SLEEP      	0x20
#define MODE_LOOPBACK   	0x40
#define MODE_LISTENONLY 	0x60
#define MODE_CONFIG    	 	0x80
#define MODE_POWERUP		0xE0
#define MODE_MASK		    0xE0
#define ABORT_TX        	0x10
#define MODE_ONESHOT		0x08
#define CLKOUT_ENABLE		0x04
#define CLKOUT_DISABLE		0x00
#define CLKOUT_PS1		    0x00
#define CLKOUT_PS2		    0x01
#define CLKOUT_PS4		    0x02
#define CLKOUT_PS8		    0x03


/**
*
*	CNF1 Register Values
*
*/
#define SJW1            	0x00
#define SJW2            	0x40
#define SJW3            	0x80
#define SJW4            	0xC0


/**
*
*	CNF2 Register Values
*
*/
#define BTLMODE			    0x80
#define SAMPLE_1X       	0x00
#define SAMPLE_3X       	0x40


/**
*
*	CNF3 Register Values
*
*/
#define SOF_ENABLE		    0x80
#define SOF_DISABLE		    0x00
#define WAKFIL_ENABLE		0x40
#define WAKFIL_DISABLE		0x00


/**
*
*	Bits in CANINTF:
*
*/
#define MCP2515_RX0IF		0x01
#define MCP2515_RX1IF		0x02
#define MCP2515_TX0IF		0x04
#define MCP2515_TX1IF		0x08
#define MCP2515_TX2IF		0x10
#define MCP2515_ERRIF		0x20
#define MCP2515_WAKIF		0x40
#define MCP2515_MERRF		0x80

/**
*Bits in CANINTE:Bits in CANINTF:
*
*/
#define MCP2515_RX0IE		0x01
#define MCP2515_RX1IE		0x02
#define MCP2515_TX0IE		0x04
#define MCP2515_TX1IE		0x08
#define MCP2515_TX2IE		0x10
#define MCP2515_ERRIE		0x20
#define MCP2515_WAKIE		0x40
#define MCP2515_MERRE		0x80


extern const uint8_t mcp2515_bef_conf_int[];
extern const uint8_t mcp2515_bef_conf_mask0[];
extern const uint8_t mcp2515_bef_conf_mask1[];
extern const uint8_t mcp2515_bef_conf_rbuf0[];
extern const uint8_t mcp2515_bef_conf_rbuf1[];
extern const uint8_t mcp2515_bef_conf_rpins[];
extern const uint8_t mcp2515_bef_conf_tpins[];
extern const uint8_t mcp2515_bef_configmode[];
extern const uint8_t mcp2515_bef_normalmode[];
extern const uint8_t mcp2515_bef_reset[];
extern const uint8_t mcp2515_bef_set_int[];
extern const uint8_t mcp2515_bef0_conf25k[];

extern uint8_t mcp_buf[];

extern void init_mcp2515(void);

#endif /* MCP2515_H_ */