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

	printf("Application is running\n");

	uint8_t command_for_reading_len = 0x51;
	uint8_t command_for_reading_data = 0x52;
	uint8_t rx_buff[32];

	uint8_t len;


	GPIO_handle_t i2c_gpio_settings, button;
	I2C_Handle_t i2c1;


	button.pGPIOx = GPIOA;
	button.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_INPUT;
	button.GPIO_cnfg.GPIO_PinNumber = INTERNAL_BUTTON;
	button.GPIO_cnfg.GPIO_PinSpeed = GPIO_SPEED_VHIGH;
	button.GPIO_cnfg.GPIO_PinPuPd = GPIO_PUPD_NAN;

	GPIO_Init(&button);

	i2c_gpio_settings.pGPIOx = GPIOB;
	i2c_gpio_settings.GPIO_cnfg.GPIO_PinMode = GPIO_MODE_ALTFUN;
	i2c_gpio_settings.GPIO_cnfg.GPIO_PinALTFuncMode = 4;
	i2c_gpio_settings.GPIO_cnfg.GPIO_PinOPType = GPIO_TYPE_OD;
	i2c_gpio_settings.GPIO_cnfg.GPIO_PinPuPd = GPIO_PU;
	i2c_gpio_settings.GPIO_cnfg.GPIO_PinSpeed = GPIO_SPEED_VHIGH;

	i2c_gpio_settings.GPIO_cnfg.GPIO_PinNumber = I2C_SCL_LINE;
	GPIO_Init(&i2c_gpio_settings);

	i2c_gpio_settings.GPIO_cnfg.GPIO_PinNumber = I2C_SDA_LINE;
	GPIO_Init(&i2c_gpio_settings);


	i2c1.pI2Cx = I2C1;
	i2c1.config.I2C_ACKControl = I2C_ACK_EN;
	i2c1.config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

	I2C_Init(&i2c1);
	I2C_peripheral_control(I2C1, ENABLE);
	I2C_ACK_Config(I2C1, I2C_ACK_EN);

	while(1){
		while(!GPIO_ReadFromInputPin(GPIOA, INTERNAL_BUTTON));
		delay();

		I2C_MasterSendData(&i2c1, &command_for_reading_len, 1,SLAVE_ADDR,I2C_DI_SR);
		delay();

		I2C_MasterReceiveData(&i2c1, &len, 1, SLAVE_ADDR, I2C_DI_SR);

		I2C_MasterSendData(&i2c1, &command_for_reading_data, 1,SLAVE_ADDR, I2C_DI_SR);
		delay();

		I2C_MasterReceiveData(&i2c1, rx_buff, len, SLAVE_ADDR, I2C_DI_SR);

		rx_buff[len] = '\0';
		 printf("Received length: %d\n", len);
		 printf("rx mess: %s", (char*)rx_buff);
	}
	return 0;
}


