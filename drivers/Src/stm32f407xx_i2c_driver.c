#include "stm32f407xx_i2c_driver.h"

uint16_t AHB_Prescaler[] = {2,4,8,16,64,128,256,512};
uint16_t APB1_Prescaler[] = {2,4,8,16};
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

uint32_t RCC_GetPCLK1Value(void){
	uint32_t pclk1, SysSlk;
	uint8_t clksrc, temp;
	uint16_t ahbp,apb1p;
	clksrc = ((RCC->RCC_CFGR >> 2) & 0x3);

	if(clksrc == 0){
		SysSlk = 16U * 1000U * 1000U;
	}else if(clksrc == 0){
		SysSlk = 8U * 1000U * 1000U;
	}

	temp = ((RCC->RCC_CFGR >> 4) & 0xF);
	if(temp < 8){
		ahbp = 1;
	}else{
		ahbp = AHB_Prescaler[temp - 8];
	}

	temp = ((RCC->RCC_CFGR >> 10) & 0x7);
	if(temp < 4){
		apb1p = 1;
	}else{
		apb1p = APB1_Prescaler[temp - 4];
	}
	pclk1 = (SysSlk / ahbp) / apb1p;
	return pclk1;
}

//Init and De-Init
void I2C_Init(I2C_Handle_t *pI2C_handle){
	I2C_PeriClockControl(pI2C_handle->pI2Cx, ENABLE);
	if(pI2C_handle->config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM){
		pI2C_handle->pI2Cx->I2C_CCR &=~ (1 << I2C_CCR_FS);
		pI2C_handle->pI2Cx->I2C_CR2 |= (0b010000 << I2C_CR2_FREQ);
		pI2C_handle->pI2Cx->I2C_CCR |= (CCRCounter(pI2C_handle) << I2C_CCR_CRR);
	}else if(pI2C_handle->config.I2C_SCLSpeed <= I2C_SCL_SPEED_FM && pI2C_handle->config.I2C_SCLSpeed > I2C_SCL_SPEED_SM){
		pI2C_handle->pI2Cx->I2C_CCR = (1 << I2C_CCR_FS);
		if(pI2C_handle->config.I2C_FMDutyCycle == I2C_FM_DUTY_2){
			pI2C_handle->pI2Cx->I2C_CCR &=~ (1 << I2C_CCR_DUTY);
		}else if(pI2C_handle->config.I2C_FMDutyCycle == I2C_FM_DUTY_16_9){
			pI2C_handle->pI2Cx->I2C_CCR |= (1 << I2C_CCR_DUTY);
		}
		pI2C_handle->pI2Cx->I2C_CR2 |= (0b010000 << I2C_CR2_FREQ);
		pI2C_handle->pI2Cx->I2C_CCR |= (CCRCounter(pI2C_handle) << I2C_CCR_CRR);
	}
//addr
	pI2C_handle->pI2Cx->I2C_CR1 |= (pI2C_handle->config.I2C_ACKControl << 10);
}

uint16_t CCRCounter(I2C_Handle_t *pI2C_handle){
    uint32_t I2CXSpeed = pI2C_handle->config.I2C_SCLSpeed;
    if(I2CXSpeed == 0U){
        return 0;
    }
    if(I2CXSpeed <= I2C_SCL_SPEED_SM){
        return (RCC_GetPCLK1Value() + (2U * I2CXSpeed) - 1U) / (2U * I2CXSpeed);
    }
    else if(I2CXSpeed <= I2C_SCL_SPEED_FM){
        if(pI2C_handle->config.I2C_FMDutyCycle == I2C_FM_DUTY_2){
            return (RCC_GetPCLK1Value() + (3U * I2CXSpeed) - 1U) / (3U * I2CXSpeed);
        }
        else if(pI2C_handle->config.I2C_FMDutyCycle == I2C_FM_DUTY_16_9){
            return (RCC_GetPCLK1Value() + (25U * I2CXSpeed) - 1U) / (25U * I2CXSpeed);
        }
    }
    return 0;
}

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
uint8_t I2C_getFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t flag){

}

//ISR cnfg and handling
void I2C_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI){
	uint8_t iprx = IRQNumber / 32;
	uint8_t sector = IRQNumber % 32;
	if(ENorDI == ENABLE){
		*(NVIC_ISER0 + iprx) = (1 << sector);
	}else{
		*(NVIC_ICER0 + iprx) = (1 << sector);
	}
}
void I2C_IRQ_Priority_Cnfg(uint8_t IRQNumber, uint8_t IRQPriority){
	uint8_t iprx = IRQNumber / 4;
	uint8_t sector = IRQNumber % 4;
	uint8_t shift_to = (8 * sector) + (8 - NO_PRIOR_BITS_IMPL);
	*(NVIC_IPR_BASE_ADDR + iprx) &= ~(0xFU << shift_to);
	*(NVIC_IPR_BASE_ADDR + iprx) |= ((uint32_t)IRQPriority << shift_to);
}

//Application callback
void I2C_ApplicationEvent_CallBack(I2C_Handle_t *pI2C_handle, uint8_t event){

}



