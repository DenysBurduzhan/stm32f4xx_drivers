

#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include "stm32f407xx.h"

typedef struct{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_data_format;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_SSM;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
}SPI_Config_t;

typedef struct{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPI_cnfg;
	uint8_t *pTxBuffer;
	uint8_t *pRxBuffer;
	uint32_t lenTX;
	uint32_t lenRX;
	uint8_t stateTX;
	uint8_t stateRX;
}SPI_Handle_t;

//Definitions
//SPI_DeviceMode
#define SPI_DEVICE_MODE_MASTER 1
#define SPI_DEVICE_MODE_SLAVE 0

//SPI_BusConfig
#define SPI_BUS_CONFIG_FD 1
#define SPI_BUS_CONFIG_HD 2
//#define SPI_BUS_CONFIG_TXONLY 3
#define SPI_BUS_CONFIG_RXONLY 3

//SPI_SclkSpeed
#define SPI_PCLK_DIV2 0
#define SPI_PCLK_DIV4 1
#define SPI_PCLK_DIV8 2
#define SPI_PCLK_DIV16 3
#define SPI_PCLK_DIV32 4
#define SPI_PCLK_DIV64 5
#define SPI_PCLK_DIV128 6
#define SPI_PCLK_DIV256 7

//SPI_data_format
#define SPI_DFF_8BITS 0
#define SPI_DFF_16BITS 1

//SPI_CPOL
#define SPI_CPOL_HIGH 1
#define SPI_CPOL_LOW 0

//SPI_CPHA
#define SPI_CPHA_HIGH 1
#define SPI_CPHA_LOW 0

//SPI_SSM
#define SPI_SSM_EN 1
#define SPI_SSM_DI 0

// SPI related status flag definitions
#define SPI_TXE_FLAG (1 << SPI_SR_TXE)
#define SPI_RXE_FLAG (1 << SPI_SR_RXNE)
#define SPI_BSY_FLAG (1 << SPI_SR_BSY)

//Possible SPI application states
#define SPI_READY 0
#define SPI_BUSY_TX 1
#define SPI_BUSY_RX 2

//Possible SPI application events
#define SPI_TX_EVENT_CMPLT 1
#define SPI_RX_EVENT_CMPLT 2
#define SPI_OVR_EVENT_ERR 3
#define SPI_SRC_EVENT_ERR 4


//peripheral functions

//Clock setup
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t ENorDI);

//SPI peripheral control
void SPI_peripheral_control(SPI_RegDef_t *pSPIx, uint8_t ENorDI);
void SPI_Clear_OVRFlag(SPI_RegDef_t *pSPIx);
void SPI_Close_Transmission(SPI_Handle_t *pSPI_handle);
void SPI_Close_Reception(SPI_Handle_t *pSPI_handle);

//Init and De-Init
void SPI_Init(SPI_Handle_t *pSPI_handle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

//SSM level selector
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI);
//Data send and receive
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer, uint32_t len);

//Data send and receive with Interrupt
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPI_handle, uint8_t *pTxBuffer, uint32_t len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPI_handle, uint8_t *pRxBuffer, uint32_t len);

//get flag status
uint8_t SPI_getFlagStatus(SPI_RegDef_t *pSPIx, uint32_t flag);

//Slave select output enable config
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t ENorDI);

//ISR cnfg and handling
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI);
void SPI_IRQ_Priority_Cnfg(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandler(SPI_Handle_t *pSPI_handle);

//Application callback
void SPI_ApplicationEvent_CallBack(SPI_Handle_t *pSPI_handle, uint8_t event);
#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
