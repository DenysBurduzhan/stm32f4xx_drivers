#include <stdint.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>

#define SPI2_MOSI_LINE 15
#define SPI2_SCK_LINE  13

uint8_t mess[] = "Hello World";
uint8_t buffer[sizeof(mess)];

int main(void){
	GPIO_handle_t spi2_mosi, spi2_sck;
	SPI_Handle_t spi2;

	memset(&spi2_mosi,0,sizeof(spi2_mosi));
	memset(&spi2_sck,0,sizeof(spi2_sck));
	memset(&spi2,0,sizeof(spi2));

	spi2_mosi.pGPIOx = GPIOB;
	spi2_mosi.GPIO_cnfg.GPIO_PinNumber = SPI2_MOSI_LINE;
	spi2_mosi.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_ALTFUN;
	spi2_mosi.GPIO_cnfg.GPIO_PinALTFuncMode = 5;

	spi2_sck.pGPIOx = GPIOB;
	spi2_sck.GPIO_cnfg.GPIO_PinNumber = SPI2_SCK_LINE;
	spi2_sck.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_ALTFUN;
	spi2_sck.GPIO_cnfg.GPIO_PinALTFuncMode = 5;

	spi2.pSPIx = SPI2;
	spi2.SPI_cnfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	spi2.SPI_cnfg.SPI_BusConfig = SPI_BUS_CONFIG_HD;
	spi2.SPI_cnfg.SPI_data_format = SPI_DFF_8BITS;

	GPIO_PeriClockControl(GPIOB, ENABLE);
	SPI_PeriClockControl(SPI2, ENABLE);

	GPIO_Init(&spi2_sck);
	GPIO_Init(&spi2_mosi);
	SPI_Init(&spi2);

	while(1){
		SPI_SendData(SPI2, buffer, sizeof(mess));
	}
}

