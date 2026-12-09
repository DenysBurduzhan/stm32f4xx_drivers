#include <stdint.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>

#define SPI2_MOSI_LINE 15
#define SPI2_SCK_LINE  13
#define SPI2_MISO_LINE  14
#define SPI2_NSS_LINE  12

int main(void){

	char mess[] = "Hello World";

	GPIO_handle_t gpio_settings;
	SPI_Handle_t spi2;


	gpio_settings.pGPIOx = GPIOB;
	gpio_settings.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_ALTFUN;
	gpio_settings.GPIO_cnfg.GPIO_PinALTFuncMode = 5;
	gpio_settings.GPIO_cnfg.GPIO_PinOPType = GPIO_TYPE_PP;
	gpio_settings.GPIO_cnfg.GPIO_PinPuPd = GPIO_PUPD_NAN;
	gpio_settings.GPIO_cnfg.GPIO_PinSpeed = GPIO_SPEED_HIGH;

	gpio_settings.GPIO_cnfg.GPIO_PinNumber = SPI2_SCK_LINE;
	GPIO_Init(&gpio_settings);

	gpio_settings.GPIO_cnfg.GPIO_PinNumber = SPI2_MOSI_LINE;
	GPIO_Init(&gpio_settings);

//	gpio_settings.GPIO_cnfg.GPIO_PinNumber = SPI2_MISO_LINE;
//	GPIO_Init(&gpio_settings);
//
//	gpio_settings.GPIO_cnfg.GPIO_PinNumber = SPI2_NSS_LINE;
//	GPIO_Init(&gpio_settings);

	spi2.pSPIx = SPI2;
	spi2.SPI_cnfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	spi2.SPI_cnfg.SPI_SclkSpeed = SPI_PCLK_DIV2;
	spi2.SPI_cnfg.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	spi2.SPI_cnfg.SPI_data_format = SPI_DFF_8BITS;
	spi2.SPI_cnfg.SPI_CPOL = SPI_CPOL_LOW;
	spi2.SPI_cnfg.SPI_CPHA = SPI_CPHA_LOW;
	spi2.SPI_cnfg.SPI_SSM = SPI_SSM_EN;

	SPI_Init(&spi2);
	SPI_SSIConfig(SPI2, ENABLE);
	SPI_peripheral_control(SPI2, ENABLE);

	SPI_SendData(SPI2,(uint8_t*) mess, strlen(mess));
	SPI_PeriClockControl(SPI2, DISABLE);
	while(1);

	return 0;
}

