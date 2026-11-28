#include <stdint.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>

#define SPI2_MOSI_LINE 15
#define SPI2_SCK_LINE  13

char mess[] = "Hello World";

int main(void){
	GPIO_handle_t gpio_settings;
	SPI_Handle_t spi2;

	memset(&gpio_settings,0,sizeof(gpio_settings));
	memset(&spi2,0,sizeof(spi2));

	gpio_settings.pGPIOx = GPIOB;
	gpio_settings.GPIO_cnfg.GPIO_PinNumber = SPI2_MOSI_LINE;
	gpio_settings.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_ALTFUN;
	gpio_settings.GPIO_cnfg.GPIO_PinALTFuncMode = 5;
	GPIO_Init(&gpio_settings);

	gpio_settings.GPIO_cnfg.GPIO_PinNumber = SPI2_SCK_LINE;
	GPIO_Init(&gpio_settings);

	spi2.pSPIx = SPI2;
	spi2.SPI_cnfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	spi2.SPI_cnfg.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	spi2.SPI_cnfg.SPI_data_format = SPI_DFF_8BITS;
	spi2.SPI_cnfg.SPI_SSM = SPI_SSM_EN;

	GPIO_PeriClockControl(GPIOB, ENABLE);
	SPI_PeriClockControl(SPI2, ENABLE);

	SPI_Init(&spi2);

	SPI_peripheral_control(SPI2, ENABLE);

	while(1){
		SPI_SendData(SPI2,(uint8_t*) mess, strlen(mess));
	}
}

