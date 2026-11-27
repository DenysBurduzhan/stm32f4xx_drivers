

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
}SPI_Handle_t;

//not completed definitions
#define TWO_LINES_MODE_SELECT 0
#define ONE_LINE_MODE_SELECT 1

#define TWO_LINES_FULL_DUPLEX 0
#define TWO_LINES_RX_ONLY 1

#define ONE_LINE_TX_EN 1
#define ONE_LINE_RX_EN 0

#define BITS_FORMAT_16 1
#define BITS_FORMAT_8 0

#define SOFTWARE_SLAVE_MANAGMENT_EN ENABLE
#define SOFTWARE_SLAVE_MANAGMENT_DI DISABLE

#define MSB_FIRST 0
#define LSB_FIRST 1

#define SPI_PCLK_2 0
#define SPI_PCLK_4 1
#define SPI_PCLK_8 2
#define SPI_PCLK_16 3
#define SPI_PCLK_32 4
#define SPI_PCLK_64 5
#define SPI_PCLK_128 6
#define SPI_PCLK_256 7

#define MASTER_CNFG 1
#define SLAVE_CNFG 0

#define CLCK_POL_HIGH SET
#define CLCK_POL_LOW RESET

#define CLCK_PH_FIRST_EDGE 0
#define CLCK_PH_SECOND_EDGE 1

//peripheral functions

//Clock setup
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t ENorDI);

//Init and De-Init
void SPI_Init(SPI_Handle_t *pSPI_handle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

//Data send and receive
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer, uint32_t len);

//ISR cnfg and handling
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI);
void SPI_IRQ_Priority_Cnfg(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandler(SPI_Handle_t *pSPI_handle);
#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
