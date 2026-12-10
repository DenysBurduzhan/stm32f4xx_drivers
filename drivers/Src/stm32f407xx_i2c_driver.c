#include "stm32f407xx_i2c_driver.h"

//Clock setup
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		if(pI2Cx == I2C1){
			I2C1_PCLK_EN();
		}else if(pI2Cx == I2C2){
			I2C2_PCLK_EN();
		}else if(pI2Cx == I2C3){
			I2C3_PCLK_EN();
		}
	}else{
		if(pI2Cx == I2C1){
			I2C1_PCLK_DI();
		}else if(pI2Cx == I2C2){
			I2C2_PCLK_DI();
		}else if(pI2Cx == I2C3){
			I2C3_PCLK_DI();
		}
	}
}

//I2C peripheral control
void I2C_peripheral_control(I2C_RegDef_t *pI2Cx, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		pI2Cx->I2C_CR1 |= 1 << I2C_CR1_PE;
	}else{
		pI2Cx->I2C_CR1 &=~ 1 << I2C_CR1_PE;
	}
}

//Init and De-Init
void I2C_Init(I2C_Handle_t *pI2C_handle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx){
	if(pI2Cx == I2C1){
		I2C1_RESET();
	}else if(pI2Cx == I2C2){
		I2C2_RESET();
	}else if(pI2Cx == I2C3){
		I2C3_RESET();
	}
}

//Data send and receive


//get flag status
uint8_t I2C_getFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t flag);


//ISR cnfg and handling
void I2C_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI);
void I2C_IRQ_Priority_Cnfg(uint8_t IRQNumber, uint8_t IRQPriority);

//Application callback
void I2C_ApplicationEvent_CallBack(I2C_Handle_t *pI2C_handle, uint8_t event){

}



