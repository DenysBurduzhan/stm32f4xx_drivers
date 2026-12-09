#include <stdint.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>

#define SPI2_MOSI_LINE 15
#define SPI2_SCK_LINE  13
#define SPI2_MISO_LINE  14
#define SPI2_NSS_LINE  12

#define INTERNAL_BUTTON 0

void delay(void){
	for(int i = 0; i < 500000 / 2; i++){

	}
}

int main(void){

	char mess[] = "Hello World";

	GPIO_handle_t gpio_settings, gpio_for_spi;
	SPI_Handle_t spi2;

	memset(&gpio_for_spi,0,sizeof(gpio_for_spi));

	gpio_for_spi.pGPIOx = GPIOA;
	gpio_for_spi.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_INPUT;
	gpio_for_spi.GPIO_cnfg.GPIO_PinNumber = INTERNAL_BUTTON;
	gpio_for_spi.GPIO_cnfg.GPIO_PinSpeed = GPIO_SPEED_HIGH;
	gpio_for_spi.GPIO_cnfg.GPIO_PinPuPd = GPIO_PUPD_NAN;

	GPIO_Init(&gpio_for_spi);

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

//	gpio_settings.GPIO_cnfg.GPIO_PinNumber = SPI2_NSS_LINE;
//	GPIO_Init(&gpio_settings);

	spi2.pSPIx = SPI2;
	spi2.SPI_cnfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	spi2.SPI_cnfg.SPI_SclkSpeed = SPI_PCLK_DIV8;
	spi2.SPI_cnfg.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	spi2.SPI_cnfg.SPI_data_format = SPI_DFF_8BITS;
	spi2.SPI_cnfg.SPI_CPOL = SPI_CPOL_LOW;
	spi2.SPI_cnfg.SPI_CPHA = SPI_CPHA_LOW;
	spi2.SPI_cnfg.SPI_SSM = SPI_SSM_EN;
	//spi2.SPI_cnfg.SPI_SSM = SPI_SSM_DI;

	SPI_Init(&spi2);
	SPI_SSIConfig(SPI2, ENABLE);
	//SPI_SSOEConfig(SPI2, ENABLE);
	while(1){
		uint8_t status = 1;//GPIO_ReadFromInputPin(GPIOA, INTERNAL_BUTTON);
		while(!status);
		SPI_peripheral_control(SPI2, ENABLE);

		//uint8_t dataLen = strlen(mess);
		//SPI_SendData(SPI2, &dataLen, 1);

		SPI_SendData(SPI2, (uint8_t*)mess, strlen(mess));

		while(SPI_getFlagStatus(SPI2, SPI_BSY_FLAG));
		delay();
		//status = 0;
	}
	return 0;
}

