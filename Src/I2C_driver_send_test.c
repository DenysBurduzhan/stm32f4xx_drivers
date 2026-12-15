#include <stdint.h>
#include <stdio.h>
#include "stm32f407xx_i2c_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>

#define I2C_SCL_LINE GPIO_PIN_6
#define I2C_SDA_LINE  GPIO_PIN_7
#define SLAVE_ADDR 0x69
#define INTERNAL_BUTTON 0

void delay(void){
	for(int i = 0; i < 500000 / 2; i++){

	}
}

int main(void){

	uint8_t mess[] = "Hello World\n";

	GPIO_handle_t gpio_settings;
	I2C_Handle_t i2c1;

	memset(&gpio_settings,0,sizeof(gpio_settings));

	gpio_settings.pGPIOx = GPIOA;
	gpio_settings.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_INPUT;
	gpio_settings.GPIO_cnfg.GPIO_PinNumber = INTERNAL_BUTTON;
	gpio_settings.GPIO_cnfg.GPIO_PinSpeed = GPIO_SPEED_VHIGH;
	gpio_settings.GPIO_cnfg.GPIO_PinPuPd = GPIO_PUPD_NAN;

	GPIO_Init(&gpio_settings);

	gpio_settings.pGPIOx = GPIOB;
	gpio_settings.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_ALTFUN;
	gpio_settings.GPIO_cnfg.GPIO_PinALTFuncMode = 4;
	gpio_settings.GPIO_cnfg.GPIO_PinOPType = GPIO_TYPE_OD;
	gpio_settings.GPIO_cnfg.GPIO_PinPuPd = GPIO_PU;
	gpio_settings.GPIO_cnfg.GPIO_PinSpeed = GPIO_SPEED_VHIGH;

	gpio_settings.GPIO_cnfg.GPIO_PinNumber = I2C_SCL_LINE;
	GPIO_Init(&gpio_settings);

	gpio_settings.GPIO_cnfg.GPIO_PinNumber = I2C_SDA_LINE;
	GPIO_Init(&gpio_settings);


	i2c1.pI2Cx = I2C1;
	i2c1.config.I2C_ACKControl = I2C_ACK_EN;
	i2c1.config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

	I2C_Init(&i2c1);
	I2C_peripheral_control(I2C1, ENABLE);
	while(1){
//		while(!GPIO_ReadFromInputPin(GPIOA, INTERNAL_BUTTON));
//		delay();


		I2C_MasterSendData(&i2c1, mess, strlen((char*)mess),SLAVE_ADDR);
		printf("%s", "Hi");
	}
	return 0;
}


