#include "stm32f407xx_spi_driver.h"
#include <stdint.h>


static void spi_txe_interrupt_handle(SPI_Handle_t *pSPI_handle);
static void spi_rxe_interrupt_handle(SPI_Handle_t *pSPI_handle);
static void spi_ovr_interrupt_handle(SPI_Handle_t *pSPI_handle);


/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		if(pSPIx == SPI1){
			SPI1_PCLK_EN();
		}else if(pSPIx == SPI2){
			SPI2_PCLK_EN();
		}else if(pSPIx == SPI3){
			SPI3_PCLK_EN();
		}else if(pSPIx == SPI4){
			SPI4_PCLK_EN();
		}else if(pSPIx == SPI5){
			SPI5_PCLK_EN();
		}else if(pSPIx == SPI6){
			SPI6_PCLK_EN();
		}
	}else{
		if(pSPIx == SPI1){
			SPI1_PCLK_DI();
		}else if(pSPIx == SPI2){
			SPI2_PCLK_DI();
		}else if(pSPIx == SPI3){
			SPI3_PCLK_DI();
		}else if(pSPIx == SPI4){
			SPI4_PCLK_DI();
		}else if(pSPIx == SPI5){
			SPI5_PCLK_DI();
		}else if(pSPIx == SPI6){
			SPI6_PCLK_DI();
		}
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_peripheral_control(SPI_RegDef_t *pSPIx, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		pSPIx->SPI_CR1  |= (1 << SPI_CR1_SPE);
	}else{
		pSPIx->SPI_CR1  &=~ (1 << SPI_CR1_SPE);
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_Init(SPI_Handle_t *pSPI_handle){
	SPI_PeriClockControl(SPI2, ENABLE);
	uint32_t temp = 0;
	temp |= (pSPI_handle->SPI_cnfg.SPI_DeviceMode << SPI_CR1_MSTR);
	if(pSPI_handle->SPI_cnfg.SPI_BusConfig == SPI_BUS_CONFIG_FD){
		temp &=~ (1 << SPI_CR1_BIDIMODE);
	}else if(pSPI_handle->SPI_cnfg.SPI_BusConfig == SPI_BUS_CONFIG_HD){
		temp |= (1 << SPI_CR1_BIDIMODE);
	}else if(pSPI_handle->SPI_cnfg.SPI_BusConfig == SPI_BUS_CONFIG_RXONLY){
		temp &=~ (1 << SPI_CR1_BIDIMODE);
		temp |= (1 << SPI_CR1_RXONLY);
	}

	temp |= pSPI_handle->SPI_cnfg.SPI_data_format << SPI_CR1_DFF;

	temp |= pSPI_handle->SPI_cnfg.SPI_SclkSpeed << SPI_CR1_BR;

	temp |= pSPI_handle->SPI_cnfg.SPI_SSM << SPI_CR1_SSM;

	temp |= pSPI_handle->SPI_cnfg.SPI_CPOL << SPI_CR1_CPOL;

	temp |= pSPI_handle->SPI_cnfg.SPI_CPHA << SPI_CR1_CPHA;

	pSPI_handle->pSPIx->SPI_CR1 = temp;
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		pSPIx->SPI_CR1 |= (1U << SPI_CR1_SSI);
	}else{
		pSPIx->SPI_CR1 &=~ (1U << SPI_CR1_SSI);
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		pSPIx->SPI_CR2 |= (1U << SPI_CR2_SSOE);
	}else{
		pSPIx->SPI_CR2 &=~ (1U << SPI_CR2_SSOE);
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_DeInit(SPI_RegDef_t *pSPIx){
	if(pSPIx == SPI1){
		SPI1_RESET();
	}else if(pSPIx == SPI2){
		SPI2_RESET();
	}else if(pSPIx == SPI3){
		SPI3_RESET();
	}else if(pSPIx == SPI4){
		SPI4_RESET();
	}else if(pSPIx == SPI5){
		SPI5_RESET();
	}else if(pSPIx == SPI6){
		SPI6_RESET();
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t len){
    while(len > 0){
        while(SPI_getFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);
        if(pSPIx->SPI_CR1 & (1 << SPI_CR1_DFF)){
            pSPIx->SPI_DR = *((uint16_t*)pTxBuffer);
            while(SPI_getFlagStatus(pSPIx, SPI_RXE_FLAG) == FLAG_RESET);
            (void)*((volatile uint16_t*)&pSPIx->SPI_DR);
            len--;
            len--;
            pTxBuffer+=2;
        } else {
            pSPIx->SPI_DR = *pTxBuffer;
            while(SPI_getFlagStatus(pSPIx, SPI_RXE_FLAG) == FLAG_RESET);
            (void)*((volatile uint8_t*)&pSPIx->SPI_DR);
            len--;
            pTxBuffer++;
        }
    }
    while(SPI_getFlagStatus(pSPIx, SPI_BSY_FLAG) == FLAG_SET);
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
uint8_t SPI_getFlagStatus(SPI_RegDef_t *pSPIx, uint32_t flag){
	if(pSPIx->SPI_SR & flag){
		return FLAG_SET;
	}
	return FLAG_RESET;
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer, uint32_t len){
	while(len > 0){
		while(SPI_getFlagStatus(pSPIx, SPI_RXE_FLAG) == FLAG_RESET);
		if(pSPIx->SPI_CR1 & (1 << SPI_CR1_DFF)){
			*((uint16_t*)pRxBuffer) = pSPIx->SPI_DR;
			len--;
			len--;
			pRxBuffer+=2;
		}else{
			*pRxBuffer = pSPIx->SPI_DR;
			len--;
			pRxBuffer++;
		}

	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPI_handle, uint8_t *pTxBuffer, uint32_t len){
	uint8_t state = pSPI_handle->stateTX;
	if(state != SPI_BUSY_TX){
		pSPI_handle->pTxBuffer = pTxBuffer;
		pSPI_handle->lenTX = len;
		pSPI_handle->stateTX = SPI_BUSY_TX;
		pSPI_handle->pSPIx->SPI_CR2 |= (1U << SPI_CR2_TXEIE);
	}
	return state;
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPI_handle, uint8_t *pRxBuffer, uint32_t len){
	uint8_t state = pSPI_handle->stateRX;
		if(state != SPI_BUSY_RX){
			pSPI_handle->pRxBuffer = pRxBuffer;
			pSPI_handle->lenRX = len;
			pSPI_handle->stateRX = SPI_BUSY_RX;
			pSPI_handle->pSPIx->SPI_CR2 |= (1U << SPI_CR2_RXNEIE);
		}
		return state;
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI){
	uint8_t remain = IRQNumber % 32;
	if(ENorDI == ENABLE){
		*NVIC_ISER1 |= (1 << remain);
	}else{
		*NVIC_ICER1 &=~ (1 << remain);
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_IRQ_Priority_Cnfg(uint8_t IRQNumber, uint8_t IRQPriority){
	uint8_t iprx = IRQNumber / 4;//8
	uint8_t sector = IRQNumber % 4;//3
	uint8_t shift_to = (8 * sector) + (8 - NO_PRIOR_BITS_IMPL);
	*(NVIC_IPR_BASE_ADDR + iprx) &= ~(0xFU << shift_to);
    *(NVIC_IPR_BASE_ADDR + iprx) |= ((uint32_t)IRQPriority << shift_to);
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_IRQHandler(SPI_Handle_t *pSPI_handle){
	uint8_t temp1, temp2;
	temp1 = pSPI_handle->pSPIx->SPI_CR2 & (1 << SPI_CR2_TXEIE);
	temp2 = pSPI_handle->pSPIx->SPI_SR & (1 << SPI_SR_TXE);

	if(temp1 && temp2){
		spi_txe_interrupt_handle(pSPI_handle);
	}

	temp1 = pSPI_handle->pSPIx->SPI_CR2 & (1 << SPI_CR2_RXNEIE);
	temp2 = pSPI_handle->pSPIx->SPI_SR & (1 << SPI_SR_RXNE);

	if(temp1 && temp2){
		spi_rxe_interrupt_handle(pSPI_handle);
	}

	temp1 = pSPI_handle->pSPIx->SPI_CR2 & (1 << SPI_CR2_ERRIE);
	temp2 = pSPI_handle->pSPIx->SPI_SR & (1 << SPI_SR_OVR);

	if(temp1 && temp2){
		spi_ovr_interrupt_handle(pSPI_handle);
	}
}

// helper methods impl
/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPI_handle){
	if(pSPI_handle->pSPIx->SPI_CR1 & (1 << SPI_CR1_DFF)){
		pSPI_handle->pSPIx->SPI_DR |= *((uint16_t*)pSPI_handle->pTxBuffer);
		pSPI_handle->lenTX--;
		pSPI_handle->lenTX--;
		(uint16_t*)pSPI_handle->pTxBuffer++;
	}else{
		pSPI_handle->pSPIx->SPI_DR |= *pSPI_handle->pTxBuffer;
		pSPI_handle->lenTX--;
		pSPI_handle->pTxBuffer++;
	}

	if(!pSPI_handle->lenTX){
		SPI_Close_Transmission(pSPI_handle);
		SPI_ApplicationEvent_CallBack(pSPI_handle, SPI_TX_EVENT_CMPLT);
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
static void spi_rxe_interrupt_handle(SPI_Handle_t *pSPI_handle){
	if(pSPI_handle->pSPIx->SPI_CR1 & (1 << SPI_CR1_DFF)){
		*((uint16_t*)pSPI_handle->pRxBuffer) = (uint16_t)pSPI_handle->pSPIx->SPI_DR;
		pSPI_handle->lenRX-=2;
		pSPI_handle->pRxBuffer+=2;
	}else{
		*(pSPI_handle->pRxBuffer) = (uint8_t) pSPI_handle->pSPIx->SPI_DR;
		pSPI_handle->lenRX--;
		pSPI_handle->pRxBuffer++;
	}

	if(!pSPI_handle->lenRX){
		SPI_Close_Reception(pSPI_handle);
		SPI_ApplicationEvent_CallBack(pSPI_handle, SPI_RX_EVENT_CMPLT);
	}
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
static void spi_ovr_interrupt_handle(SPI_Handle_t *pSPI_handle){

	if(pSPI_handle->stateTX != SPI_BUSY_TX){
		SPI_Clear_OVRFlag(pSPI_handle->pSPIx);
	}
	SPI_ApplicationEvent_CallBack(pSPI_handle, SPI_OVR_EVENT_ERR);
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_Clear_OVRFlag(SPI_RegDef_t *pSPIx){
	uint8_t temp;
	temp = pSPIx->SPI_DR;
	temp = pSPIx->SPI_SR;
	(void)temp;
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_Close_Transmission(SPI_Handle_t *pSPI_handle){
	pSPI_handle->pSPIx->SPI_CR2 &=~ (1 << SPI_CR2_TXEIE);
	pSPI_handle->pTxBuffer = NULL;
	pSPI_handle->lenTX = 0;
	pSPI_handle->stateTX = SPI_READY;
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void SPI_Close_Reception(SPI_Handle_t *pSPI_handle){
	pSPI_handle->pSPIx->SPI_CR2 &=~ (1 << SPI_CR2_RXNEIE);
	pSPI_handle->pRxBuffer = NULL;
	pSPI_handle->lenRX = 0;
	pSPI_handle->stateRX = SPI_READY;
}

/*
 * @fn        -
 *
 * @brief     -
 *
 * @param[0]  -
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
__weak void SPI_ApplicationEvent_CallBack(SPI_Handle_t *pSPI_handle, uint8_t event){
	//weak impl. Can be override.
}
