/*
 * spi.h
 *
 * Created: 30.05.2017 13:08:40
 *  Author: Anton
 */ 


#ifndef SPI_H_
#define SPI_H_

void spi_master_init(void);
void spi_relais_4(uint8_t relaisStates);
void spi_relais_x(uint8_t r1, uint8_t r2, uint8_t r3, uint8_t r4, uint8_t channels);
void spi_dimmer(uint8_t d);
uint8_t spi_gira1(uint8_t leds);
uint8_t spi_gira2(uint8_t leds);
void spi_mcp2515_0(uint8_t *spi_ptr, uint8_t anz);
void spi_const_mcp2515_0(uint8_t *buf, const uint8_t *constant_ptr);

#endif /* SPI_H_ */