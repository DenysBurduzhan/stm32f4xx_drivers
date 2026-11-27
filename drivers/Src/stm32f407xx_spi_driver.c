#include "stm32f407xx_spi_driver.h"
#include <stdint.h>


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
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t ENorDI);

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
void SPI_Init(SPI_Handle_t *pSPI_handle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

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
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx,uint8_t *pRxBuffer, uint32_t len);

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
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t ENorDI);
void SPI_IRQ_Priority_Cnfg(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandler(SPI_Handle_t *pSPI_handle);



