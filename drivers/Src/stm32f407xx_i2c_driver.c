#include "stm32f407xx_i2c_driver.h"

uint16_t AHB_Prescaler[] = {2,4,8,16,64,128,256,512};
uint16_t APB1_Prescaler[] = {2,4,8,16};

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhase(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr,uint8_t type_of_operation);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
void I2C_ACK_Config(I2C_RegDef_t *pI2Cx, uint8_t status);
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);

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
		pI2Cx->I2C_CR1 |= (1 << I2C_CR1_PE);
	}else{
		pI2Cx->I2C_CR1 &=~ (1 << I2C_CR1_PE);
	}
}

uint32_t RCC_GetPCLK1Value(void){
	uint32_t pclk1, SysSlk;
	uint8_t clksrc, temp;
	uint16_t ahbp,apb1p;
	clksrc = ((RCC->RCC_CFGR >> 2) & 0x3);

	if(clksrc == 0){
		SysSlk = 16U * 1000U * 1000U;
	}else if(clksrc == 1){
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
	uint32_t tempreg = 0;
	tempreg |= (pI2C_handle->config.I2C_ACKControl << I2C_CR1_ACK);
	pI2C_handle->pI2Cx->I2C_CR1 = tempreg;

	tempreg = 0;
	tempreg = RCC_GetPCLK1Value() / 1000000U;
	pI2C_handle->pI2Cx->I2C_CR2 = (tempreg & 0x3F);

	tempreg = 0;
	tempreg |= (pI2C_handle->config.I2C_DeviceAddress << 1);
	tempreg |= (1 << 14);
	pI2C_handle->pI2Cx->I2C_OAR1 = tempreg;

	tempreg = 0;
	if(pI2C_handle->config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM){
		tempreg &=~ (1U << I2C_CCR_FS);
	}else{
		tempreg |= (1U << I2C_CCR_FS);
		tempreg |= (pI2C_handle->config.I2C_FMDutyCycle << I2C_CCR_DUTY);
	}
	uint16_t ccr_value = CCRCounter(pI2C_handle);
	tempreg |= (ccr_value & 0xFFF);

	pI2C_handle->pI2Cx->I2C_CCR = tempreg;

	tempreg = 0;
	if(pI2C_handle->config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM){
		tempreg |= (RCC_GetPCLK1Value() / 1000000U) + 1;
	}else{
		tempreg |= ((RCC_GetPCLK1Value() * 300) / 1000000000U) + 1;
	}

	pI2C_handle->pI2Cx->I2C_TRISE = (tempreg & 0x3F);
}

uint16_t CCRCounter(I2C_Handle_t *pI2C_handle){
    uint32_t I2CXSpeed = pI2C_handle->config.I2C_SCLSpeed;
    if(I2CXSpeed == 0U){
        return 0;
    }
    if(I2CXSpeed <= I2C_SCL_SPEED_SM){
        return (RCC_GetPCLK1Value() / (2U * I2CXSpeed));
    }
    else if(I2CXSpeed <= I2C_SCL_SPEED_FM){
        if(pI2C_handle->config.I2C_FMDutyCycle == I2C_FM_DUTY_2){
            return (RCC_GetPCLK1Value( ) / (3U * I2CXSpeed));
        }
        else if(pI2C_handle->config.I2C_FMDutyCycle == I2C_FM_DUTY_16_9){
            return (RCC_GetPCLK1Value() / (25U * I2CXSpeed));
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
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx){
	return (uint8_t) pI2Cx->I2C_DR;
}
void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx, uint8_t data){
	pI2Cx->I2C_DR = data;
}

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t len, uint8_t SlaveAddr, uint8_t Sr){
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));
	I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, SlaveAddr,READ);
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));
	if(len == 1){
		I2C_ACK_Config(pI2CHandle->pI2Cx, I2C_ACK_DI);
		I2C_ClearADDRFlag(pI2CHandle);
		while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));
		if(Sr == I2C_DI_SR){
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}
		*pRxBuffer = pI2CHandle->pI2Cx->I2C_DR;
	}
	if(len > 1){
		I2C_ClearADDRFlag(pI2CHandle);
		for(uint32_t i = len; i > 0; i--){
			while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));
			if(i == 2){
				I2C_ACK_Config(pI2CHandle->pI2Cx, I2C_ACK_DI);
				if(Sr == I2C_DI_SR){
					I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
				}
			}
			*pRxBuffer = pI2CHandle->pI2Cx->I2C_DR;
			pRxBuffer++;
		}
	}
	if(pI2CHandle->config.I2C_ACKControl == I2C_ACK_EN){
		I2C_ACK_Config(pI2CHandle->pI2Cx, I2C_ACK_EN);
	}
}

void I2C_ACK_Config(I2C_RegDef_t *pI2Cx, uint8_t status){
	if(status == I2C_ACK_DI){
		pI2Cx->I2C_CR1 &=~ (1 << I2C_CR1_ACK);
	}else{
		pI2Cx->I2C_CR1 |= (1 << I2C_CR1_ACK);
	}
}

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t len, uint8_t SlaveAddr, uint8_t Sr){
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));
	I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, SlaveAddr,WRITE);
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));
	I2C_ClearADDRFlag(pI2CHandle);
	while(len > 0){
		while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));
		pI2CHandle->pI2Cx->I2C_DR = *pTxBuffer;
		len--;
		pTxBuffer++;
	}
	while(!I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE) && !I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));

	if(Sr == I2C_DI_SR){
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
	}
}

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx){
	pI2Cx->I2C_CR1 |= (1 << I2C_CR1_START);
}

void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx){
	pI2Cx->I2C_CR1 |= (1 << I2C_CR1_STOP);
}


static void I2C_ExecuteAddressPhase(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr, uint8_t type_of_operation){
	if(type_of_operation == WRITE){
		pI2Cx->I2C_DR = (SlaveAddr << 1);
	}else{
		SlaveAddr = SlaveAddr << 1;
		SlaveAddr |= 1;
		pI2Cx->I2C_DR = SlaveAddr;
	}

}

static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle){
	uint32_t dummy_read;
	if(pI2CHandle->pI2Cx->I2C_SR2 & (1 << I2C_SR2_MSL)){
		if(pI2CHandle->stateTXRX == I2C_BUSY_IN_RX){
			if(pI2CHandle->RxSize == 1){
				I2C_ACK_Config(pI2CHandle->pI2Cx, DISABLE);

				dummy_read = pI2CHandle->pI2Cx->I2C_SR1;
				dummy_read = pI2CHandle->pI2Cx->I2C_SR2;
				(void)dummy_read;
			}
		}else{
			dummy_read = pI2CHandle->pI2Cx->I2C_SR1;
			dummy_read = pI2CHandle->pI2Cx->I2C_SR2;
			(void)dummy_read;
		}
	}else{
		dummy_read = pI2CHandle->pI2Cx->I2C_SR1;
		dummy_read = pI2CHandle->pI2Cx->I2C_SR2;
		(void)dummy_read;
	}
}

//get flag status
uint8_t I2C_getFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t flag){
	if(pI2Cx->I2C_SR1 & flag){
		return FLAG_SET;
	}
	return FLAG_RESET;
}

uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t len, uint8_t SlaveAddr, uint8_t Sr){
	uint8_t busystate = pI2CHandle->stateTXRX;

	if((busystate != I2C_BUSY_IN_RX) && (busystate != I2C_BUSY_IN_TX)){
		pI2CHandle->pRxBuffer = pRxBuffer;
		pI2CHandle->lenRX = len;
		pI2CHandle->stateTXRX = I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = len;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
		pI2CHandle->pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITBUFEN);
		pI2CHandle->pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITEVTEN);
		pI2CHandle->pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITERREN);

	}

	return busystate;

}
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t len, uint8_t SlaveAddr, uint8_t Sr){
	uint8_t busystate = pI2CHandle->stateTXRX;

		if((busystate != I2C_BUSY_IN_RX) && (busystate != I2C_BUSY_IN_TX)){
			pI2CHandle->pTxBuffer = pTxBuffer;
			pI2CHandle->lenTX = len;
			pI2CHandle->stateTXRX = I2C_BUSY_IN_TX;
			pI2CHandle->DevAddr = SlaveAddr;
			pI2CHandle->Sr = Sr;
			I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
			pI2CHandle->pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITBUFEN);
			pI2CHandle->pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITEVTEN);
			pI2CHandle->pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITERREN);

		}

		return busystate;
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

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle){
	uint32_t temp1, temp2, temp3;

	temp1 = pI2CHandle->pI2Cx->I2C_CR2 & (1 << I2C_CR2_ITEVTEN);
	temp2 = pI2CHandle->pI2Cx->I2C_CR2 & (1 << I2C_CR2_ITBUFEN);

	temp3 = I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB);
	if(temp1 && temp3){
		if(pI2CHandle->stateTXRX == I2C_BUSY_IN_TX){
			I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, pI2CHandle->DevAddr, WRITE);
		}else if(pI2CHandle->stateTXRX == I2C_BUSY_IN_RX){
			I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, pI2CHandle->DevAddr, READ);
		}
	}

	temp3 = I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR);
	if(temp1 && temp3){
		I2C_ClearADDRFlag(pI2CHandle);
	}

	temp3 = I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF);
	if(temp1 && temp3){
		if(pI2CHandle->stateTXRX == I2C_BUSY_IN_TX){
			if(pI2CHandle->pI2Cx->I2C_SR1 & (1 << I2C_SR1_TXE)){
				if(pI2CHandle->lenTX == 0){
					if(pI2CHandle->Sr == I2C_DI_SR)
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

					I2C_CloseSendData(pI2CHandle);
					I2C_ApplicationEvent_Callback(pI2CHandle, I2C_EV_TX_CMPLT);
				}
			}
		}else if(pI2CHandle->stateTXRX == I2C_BUSY_IN_RX){
			;
		}
	}

	temp3 = I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_STOPF);
	if(temp1 && temp3){
		pI2CHandle->pI2Cx->I2C_CR1 |= 0x0000;
		I2C_ApplicationEvent_Callback(pI2CHandle, I2C_EV_STOP);
	}

	temp3 = I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE);
	if(temp1 && temp2 && temp3){
		if(pI2CHandle->pI2Cx->I2C_SR2 & (1 << I2C_SR2_MSL)){
			if(pI2CHandle->stateTXRX == I2C_BUSY_IN_TX){
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
		}else{
			if(pI2CHandle->pI2Cx->I2C_SR2 & (1 << I2C_SR2_TRA)){
				I2C_ApplicationEvent_Callback(pI2CHandle, I2C_EV_DATA_REQ);
			}
		}
	}

	temp3 = I2C_getFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE);
	if(temp1 && temp2 && temp3){
		if(pI2CHandle->pI2Cx->I2C_SR2 & (1 << I2C_SR2_MSL)){
			if(pI2CHandle->stateTXRX == I2C_BUSY_IN_RX){
				I2C_MasterHandleRXNEInterrupt(pI2CHandle);
			}
		}else{
			if(!(pI2CHandle->pI2Cx->I2C_SR2 & (1 << I2C_SR2_TRA))){
				I2C_ApplicationEvent_Callback(pI2CHandle, I2C_EV_DATA_REC);
			}
		}
	}
}
void I2C_SlaveEnableDisableCallbackEv(I2C_RegDef_t *pI2Cx, uint8_t states)
{
	if(states == ENABLE){
		pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITEVTEN);
		pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITBUFEN);
		pI2Cx->I2C_CR2 |= (1 << I2C_CR2_ITERREN);
	}else{
		pI2Cx->I2C_CR2 &=~ (1 << I2C_CR2_ITEVTEN);
		pI2Cx->I2C_CR2 &=~ (1 << I2C_CR2_ITBUFEN);
		pI2Cx->I2C_CR2 &=~ (1 << I2C_CR2_ITERREN);
	}
}

static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle){
	if(pI2CHandle->lenTX > 0){
		pI2CHandle->pI2Cx->I2C_DR = *(pI2CHandle->pTxBuffer);
		pI2CHandle->lenTX--;
		pI2CHandle->pTxBuffer++;
	}
}

static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle){
	if(pI2CHandle->RxSize == 1){
		if(pI2CHandle->Sr == I2C_DI_SR)
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		*pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->I2C_DR;
		pI2CHandle->lenRX--;
	}

	else {
		if(pI2CHandle->lenRX == 2){
			I2C_ACK_Config(pI2CHandle->pI2Cx, DISABLE);
		}

		if(pI2CHandle->lenRX == 1){
			if(pI2CHandle->Sr == I2C_DI_SR)
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}

		*pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->I2C_DR;
		pI2CHandle->pRxBuffer++;
		pI2CHandle->lenRX--;
	}

	if(pI2CHandle->lenRX == 0){
		I2C_CloseReceiveData(pI2CHandle);
		I2C_ApplicationEvent_Callback(pI2CHandle, I2C_EV_RX_CMPLT);
	}
}

void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle){
	pI2CHandle->pI2Cx->I2C_CR2 &=~ (1 << I2C_CR2_ITEVTEN);
	pI2CHandle->pI2Cx->I2C_CR2 &=~ (1 << I2C_CR2_ITBUFEN);

	pI2CHandle->pRxBuffer = NULL;
	pI2CHandle->lenRX = 0;
	pI2CHandle->stateTXRX = I2C_READY;
	pI2CHandle->RxSize = 0;

	if(pI2CHandle->config.I2C_ACKControl == I2C_ACK_EN){
		I2C_ACK_Config(pI2CHandle->pI2Cx, ENABLE);
	}
}

void I2C_CloseSendData(I2C_Handle_t *pI2CHandle){
	pI2CHandle->pI2Cx->I2C_CR2 &=~ (1 << I2C_CR2_ITEVTEN);
	pI2CHandle->pI2Cx->I2C_CR2 &=~ (1 << I2C_CR2_ITBUFEN);

	pI2CHandle->lenTX = 0;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->stateTXRX = I2C_READY;

}

void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle){
	uint32_t temp1,temp2;
	temp1 = pI2CHandle->pI2Cx->I2C_CR2 & (1 << I2C_CR2_ITERREN);
	temp2 = pI2CHandle->pI2Cx->I2C_SR1 & ( 1<< I2C_SR1_BERR);
	if(temp1  && temp2){
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_BERR);
		I2C_ApplicationEvent_Callback(pI2CHandle,I2C_ERROR_BERR);
	}

	temp2 = pI2CHandle->pI2Cx->I2C_SR1 & ( 1 << I2C_SR1_ARLO );
	if(temp1  && temp2){
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_ARLO);
		I2C_ApplicationEvent_Callback(pI2CHandle,I2C_ERROR_ARLO);
	}


	temp2 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1 << I2C_SR1_AF);
	if(temp1  && temp2){
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_AF);
		I2C_ApplicationEvent_Callback(pI2CHandle,I2C_ERROR_AF);
	}


	temp2 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1 << I2C_SR1_OVR);
	if(temp1  && temp2){
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_OVR);
		I2C_ApplicationEvent_Callback(pI2CHandle,I2C_ERROR_OVR);
	}

	temp2 = (pI2CHandle->pI2Cx->I2C_SR1) & ( 1 << I2C_SR1_TIMEOUT);
	if(temp1  && temp2){
		pI2CHandle->pI2Cx->I2C_SR1 &= ~( 1 << I2C_SR1_TIMEOUT);
		I2C_ApplicationEvent_Callback(pI2CHandle,I2C_ERROR_TIMEOUT);
	}

}

//Application callback
__weak void I2C_ApplicationEvent_Callback(I2C_Handle_t *pI2C_handle, uint8_t event){

}



