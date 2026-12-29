#include <stdint.h>
#include <stdio.h>
#include "stm32f407xx_i2c_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include <string.h>

#define I2C_SCL_LINE GPIO_PIN_6
#define I2C_SDA_LINE  GPIO_PIN_7
#define SLAVE_ADDR 0x69
#define INTERNAL_BUTTON 0

volatile uint8_t rx_cmplt = RESET;
void delay(void){
	for(int i = 0; i < 500000 / 2; i++){

	}
}
I2C_Handle_t i2c1;

int main(void){

	printf("Application is running\n");

	uint8_t command_for_reading_len = 0x51;
	uint8_t command_for_reading_data = 0x52;
	uint8_t rx_buff[32];

	uint8_t len;


	GPIO_handle_t i2c_gpio_settings, button;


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

	I2C_IRQConfig(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQConfig(IRQ_NO_I2C1_ER, ENABLE);


	I2C_peripheral_control(I2C1, ENABLE);
	I2C_ACK_Config(I2C1, I2C_ACK_EN);

	while(1){
		while(!GPIO_ReadFromInputPin(GPIOA, INTERNAL_BUTTON));
		delay();

		while(I2C_MasterSendDataIT(&i2c1, &command_for_reading_len, 1,SLAVE_ADDR,I2C_DI_SR) != I2C_READY);

		while(I2C_MasterReceiveDataIT(&i2c1, &len, 1, SLAVE_ADDR, I2C_DI_SR) != I2C_READY);

		while(I2C_MasterSendDataIT(&i2c1, &command_for_reading_data, 1,SLAVE_ADDR, I2C_DI_SR) != I2C_READY);

		rx_cmplt = RESET;
		while(I2C_MasterReceiveDataIT(&i2c1, rx_buff, len, SLAVE_ADDR, I2C_DI_SR) != I2C_READY);

		while(rx_cmplt != SET);

		rx_buff[len] = '\0';
		 printf("Received length: %d\n", len);
		 printf("rx mess: %s", (char*)rx_buff);

		 rx_cmplt = RESET;
	}
	return 0;
}

void I2C1_EV_IRQHandler(void){
	I2C_EV_IRQHandling(&i2c1);
}

void I2C1_ER_IRQHandler(void){
	I2C_ER_IRQHandling(&i2c1);
}

void I2C_ApplicationEvent_Callback(I2C_Handle_t *pSPI_handle, uint8_t event){
	if(event == I2C_EV_TX_CMPLT){
		printf("TX is completed\n");
	}else if(event == I2C_EV_RX_CMPLT){
		printf("RX is completed\n");
		rx_cmplt = SET;
	}else if(event == I2C_ERROR_AF){
		printf("ERROR: ACK failure\n");
		I2C_CloseSendData(pSPI_handle);
		I2C_GenerateStopCondition(I2C1);
		while(1);
	}
}


