#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"

#define SPI2_MOSI_LINE 15
#define SPI2_MISO_LINE 14
#define SPI2_SCK_LINE  13

#define INTERNAL_BUTTON 0
char mess[] = "Hello World";


void delay(void){
	for(int i = 0; i < 500000 / 2; i++){

	}
}

int main(void){
	GPIO_handle_t gpio_for_spi;

	memset(&gpio_for_spi,0,sizeof(gpio_for_spi));

	gpio_for_spi.pGPIOx = GPIOA;
	gpio_for_spi.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_INPUT;
	gpio_for_spi.GPIO_cnfg.GPIO_PinNumber = INTERNAL_BUTTON;

	GPIO_Init(&gpio_for_spi);

	gpio_for_spi.pGPIOx = GPIOB;
	gpio_for_spi.GPIO_cnfg.GPIO_PinNumber = SPI2_MOSI_LINE;
	gpio_for_spi.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_ALTFUN;
	gpio_for_spi.GPIO_cnfg.GPIO_PinALTFuncMode = 5;

	GPIO_Init(&gpio_for_spi);

	gpio_for_spi.GPIO_cnfg.GPIO_PinNumber = SPI2_MISO_LINE;
	GPIO_Init(&gpio_for_spi);

	gpio_for_spi.GPIO_cnfg.GPIO_PinNumber = SPI2_SCK_LINE;
	GPIO_Init(&gpio_for_spi);

	SPI_Handle_t spi2;

	memset(&spi2,0,sizeof(spi2));
	spi2.pSPIx = SPI2;
	spi2.SPI_cnfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	spi2.SPI_cnfg.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	spi2.SPI_cnfg.SPI_SSM = SPI_SSM_EN;

	SPI_Init(&spi2);
	SPI_SSIConfig(SPI2, ENABLE);
	SPI_peripheral_control(SPI2, ENABLE);


	char echo[strlen(mess)+1];


	while(1){
//		char dummy[strlen(mess)];
//		memset(dummy,0xFF,sizeof(dummy));
//		uint8_t status = GPIO_ReadFromInputPin(GPIOA, INTERNAL_BUTTON);
//		delay();
//		if(status == SET){
			SPI_SendData(SPI2, (uint8_t*)mess, strlen(mess));
			while(1);
			//SPI_SendData(SPI2, (uint8_t*)dummy, sizeof(dummy));
//
//
//			SPI_ReceiveData(SPI2, (uint8_t*)echo, strlen(mess));
//			printf("Mess : %s \n", echo);
//		}


	}

}
