

#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "stm32f407xx.h"

typedef struct{
	uint32_t I2C_SCLSpeed;
	uint8_t I2C_DeviceAddress;
	uint8_t I2C_ACKControl;
	uint16_t I2C_FMDutyCycle;
}I2C_Config_t;

typedef struct{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t config;
}I2C_Handle_t;

//I2C SCLSpeed
#define I2C_SCL_SPEED_SM 100000
#define I2C_SCL_SPEED_FM 100000

//I2C ACKControl
#define I2C_ACK_EN 1
#define I2C_ACK_DI 0

//I2C FMDutyCycle
#define I2C_FM_DUTY_2 0
#define I2C_FM_DUTY_16_9 1


#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
