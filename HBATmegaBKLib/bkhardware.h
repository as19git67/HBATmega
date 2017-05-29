/*
 * bkhardware.h
 *
 * Created: 29.05.2017 15:39:41
 *  Author: Anton
 */ 


#ifndef BKHARDWARE_H_
#define BKHARDWARE_H_

#define spi_sclk_bit	7
#define spi_miso_bit	6
#define spi_mosi_bit	5
#define spi_cs4_bit     4
#define spi_cs3_bit     3
#define spi_cs2_bit     2
#define spi_cs1_bit     1
#define spi_cs0_bit     0

#define spi_pin		PINB
#define spi_port	PORTB
#define spi_ddr		DDRB

/************************************************************************/

#define	ext_relais_1_bit	0
#define ext_relais_1_port	PORTC
#define ext_relais_1_ddr 	DDRC

#define	ext_relais_2_bit	1
#define ext_relais_2_port	PORTC
#define ext_relais_2_ddr 	DDRC

#define	ext_led_bit	3
#define ext_led_port		PORTB
#define ext_led_ddr 		DDRB

#define tast_a_port	PORTA
#define tast_a_pin	PINA
#define tast_a_ddr	DDRA
#define tast_a_mask	0xFC

#define pwm_bit		3
#define pwm_port	PORTB
#define pwm_ddr 	DDRB

#define tast_c_port	PORTC
#define tast_c_pin	PINC
#define tast_c_ddr	DDRC
#define tast_c_mask	0xC0

#define drv_pwdn1_bit	4
#define drv_pwdn1_port	PORTD
#define drv_pwdn1_pin	PIND
#define drv_pwdn1_ddr	DDRD

#define	led2_bit	6
#define led2_port	PORTD
#define led2_ddr 	DDRD

#define	led1_bit	7
#define led1_port	PORTD
#define led1_ddr 	DDRD

#define	gira2_io_bit	1
#define gira2_io_port	PORTD
#define gira2_io_ddr 	DDRD

#define	gira1_io_bit	0
#define gira1_io_port	PORTD
#define gira1_io_ddr 	DDRD

#define	gira2_dev_bit	1
#define gira2_dev_port	PORTA
#define gira2_dev_ddr 	DDRA

#define	gira1_dev_bit	0
#define gira1_dev_port	PORTA
#define gira1_dev_ddr 	DDRA

#define	bewegungssensor_io_bit	1
#define bewegungssensor_io_port	PORTD
#define bewegungssensor_io_pin	PIND
#define bewegungssensor_io_ddr 	DDRD

#define	resetx_pd3_bit  3
#define resetx_pd3_port	PORTD
#define resetx_pd3_ddr 	DDRD

#define	pd3_bit         3
#define resetx_pd3_port	PORTD
#define resetx_pd3_ddr 	DDRD

#define	taster5_bit		6
#define taster5_port	PORTA
#define taster5_ddr 	DDRA
#define	taster6_bit		7
#define taster6_port	PORTA
#define taster6_ddr 	DDRA
#define	taster7_bit		6
#define taster7_port	PORTC
#define taster7_ddr 	DDRC
#define	taster8_bit		7
#define taster8_port	PORTC
#define taster8_ddr 	DDRC

// Modul Types
#define typ_not_assigned       0
#define nothing_typ            1
#define taster_up_typ          2
#define taster_down_typ        3
#define taster_switch_typ      4
#define taster_gira_up_typ     5
#define taster_gira_down_typ   6
#define taster_gira_switch_typ 7
#define bewegungssensor_typ    8
#define relais_typ             9
#define jalousie_typ          10
#define lueftung_typ          11
#define klima_wind_typ        12
#define klima_sonne_typ				13
#define klima_temp_typ				14
#define klima_wind_logik_typ		15
#define klima_sonne_logik_typ		16
#define klima_temp_logik_typ		17
#define klima_timer_logik_typ		18
#define klima_sperrzeit_logik_typ	19
#define klima_uhrzeit_logik_typ		20
#define taster_gira_led_typ			21
// Modultyp für 2-fach Relais-Treiber auf Buskoppler Extension Platine
#define relais_2_typ				22
#define relais_8_typ				23
#define jalousie_8_typ				24
#define ext_led_typ					25
// Modultyp für 4-fach Funksteckdosen Sender
#define relais_4_typ				26
#define taster_gira_ftk_typ			27


#endif /* BKHARDWARE_H_ */