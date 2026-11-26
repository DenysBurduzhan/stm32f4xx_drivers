#include "stm32f407xx_gpio_driver.h"

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t state){
	if(state == ENABLE){
		if(pGPIOx == GPIOA){
			GPIOA_PCLK_EN();
		}else if(pGPIOx == GPIOB){
			GPIOB_PCLK_EN();
		}else if(pGPIOx == GPIOC){
			GPIOC_PCLK_EN();
		}else if(pGPIOx == GPIOD){
			GPIOD_PCLK_EN();
		}else if(pGPIOx == GPIOE){
			GPIOE_PCLK_EN();
		}else if(pGPIOx == GPIOF){
			GPIOF_PCLK_EN();
		}else if(pGPIOx == GPIOG){
			GPIOG_PCLK_EN();
		}else if(pGPIOx == GPIOH){
			GPIOH_PCLK_EN();
		}else if(pGPIOx == GPIOI){
			GPIOI_PCLK_EN();
		}
	} else {
		if (pGPIOx == GPIOA) {
			GPIOA_PCLK_DI();
		} else if (pGPIOx == GPIOB) {
			GPIOB_PCLK_DI();
		} else if (pGPIOx == GPIOC) {
			GPIOC_PCLK_DI();
		} else if (pGPIOx == GPIOD) {
			GPIOD_PCLK_DI();
		} else if (pGPIOx == GPIOE) {
			GPIOE_PCLK_DI();
		} else if (pGPIOx == GPIOF) {
			GPIOF_PCLK_DI();
		} else if (pGPIOx == GPIOG) {
			GPIOG_PCLK_DI();
		} else if (pGPIOx == GPIOH) {
			GPIOH_PCLK_DI();
		} else if (pGPIOx == GPIOI) {
			GPIOI_PCLK_DI();
		}
	}
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - Pointer to handler structure with base gpio addres and gpio config structure with gpios settings
 * @param[1]  -
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - also sets interrupts for gpio
 */
void GPIO_Init(GPIO_handle_t *pGPIOHandle){
	uint32_t temp = 0;
	if(pGPIOHandle->GPIO_cnfg.GPIO_PinMode <= GPIO_MODE_ANALOG){
		temp = (pGPIOHandle->GPIO_cnfg.GPIO_PinMode << (2 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &=~ (0x3 << (2 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER |= temp;
	}else{
		if(pGPIOHandle->GPIO_cnfg.GPIO_PinMode == GPIO_MODE_IT_FT){
			EXTI->EXTI_FTSR |= (1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
			EXTI->EXTI_RTSR &=~ (1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
		}else if(pGPIOHandle->GPIO_cnfg.GPIO_PinMode == GPIO_MODE_IT_RT){
			EXTI->EXTI_RTSR |= (1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
			EXTI->EXTI_FTSR &=~ (1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
		}else if(pGPIOHandle->GPIO_cnfg.GPIO_PinMode <= GPIO_MODE_IT_RFT){
			EXTI->EXTI_RTSR |= (1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
			EXTI->EXTI_FTSR |= (1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
		}
		EXTI->EXTI_IMR |= (1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
		SYSCFG_PCLK_EN();
		uint8_t temp1 = pGPIOHandle->GPIO_cnfg.GPIO_PinNumber / 4;
		uint8_t temp2 = 4*(pGPIOHandle->GPIO_cnfg.GPIO_PinNumber % 4);
		uint8_t portcode = GPIO_BASE_ADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG->SYSCFG_EXTICR[temp1] &= ~(0xF << temp2);
		SYSCFG->SYSCFG_EXTICR[temp1] |= (portcode << temp2);
	}

	temp = 0;
	temp = (pGPIOHandle->GPIO_cnfg.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &=~ (0x3 << (2 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

	temp = 0;
	temp = (pGPIOHandle->GPIO_cnfg.GPIO_PinPuPd << (2 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &=~ (0x3 << (2 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR |= temp;

	temp = 0;
	temp = (pGPIOHandle->GPIO_cnfg.GPIO_PinOPType << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &=~ (0x1 << pGPIOHandle->GPIO_cnfg.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER |= temp;

	temp = 0;
	if(pGPIOHandle->GPIO_cnfg.GPIO_PinMode == GPIO_MODE_ALTFUN){
		if(pGPIOHandle->GPIO_cnfg.GPIO_PinNumber < 8){
			temp = (pGPIOHandle->GPIO_cnfg.GPIO_PinALTFuncMode << (4 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
			pGPIOHandle->pGPIOx->AFRL &=~ (0xF << (4 * pGPIOHandle->GPIO_cnfg.GPIO_PinNumber));
			pGPIOHandle->pGPIOx->AFRL |= temp;
		}else{
			temp = (pGPIOHandle->GPIO_cnfg.GPIO_PinALTFuncMode << (4 * (pGPIOHandle->GPIO_cnfg.GPIO_PinNumber-8)));
			pGPIOHandle->pGPIOx->AFRH &=~ (0xF << (4 * (pGPIOHandle->GPIO_cnfg.GPIO_PinNumber-8)));
			pGPIOHandle->pGPIOx->AFRH |= temp;
		}
	}
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){

	if(pGPIOx == GPIOA){
		GPIOA_RESET_PORT();
	}else if(pGPIOx == GPIOB){
		GPIOB_RESET_PORT();
	}else if(pGPIOx == GPIOC){
		GPIOC_RESET_PORT();
	}else if(pGPIOx == GPIOD){
		GPIOD_RESET_PORT();
	}else if(pGPIOx == GPIOE){
		GPIOE_RESET_PORT();
	}else if(pGPIOx == GPIOF){
		GPIOF_RESET_PORT();
	}else if(pGPIOx == GPIOG){
		GPIOG_RESET_PORT();
	}else if(pGPIOx == GPIOH){
		GPIOH_RESET_PORT();
	}else if(pGPIOx == GPIOI){
		GPIOI_RESET_PORT();
	}
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	uint8_t res = 0;
	res = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x1U);
	return res;
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx){
	uint16_t res = 0;
	res = (uint16_t)pGPIOx->IDR;
	return res;
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value){
	if(PinNumber > 15)
		return;
	if(value == SET){
		pGPIOx->ODR |= (1U << PinNumber);
	}else{
		pGPIOx->ODR &=~ (1U << PinNumber);
	}
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value){
	pGPIOx->ODR = value;
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_TogglePin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	pGPIOx->ODR ^= 1 << PinNumber;
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t state){
	if(state == ENABLE){
		if(IRQNumber < 32){
			*NVIC_ISER0 |= (1 << IRQNumber);
		}else if(IRQNumber >= 32 && IRQNumber < 64){
			*NVIC_ISER1 |= (1 << IRQNumber % 32);
		}else if(IRQNumber >= 64 && IRQNumber < 96){
			*NVIC_ISER2 |= (1 << IRQNumber % 32);
		}
	}else{
		if(IRQNumber < 32){
			*NVIC_ICER0 |= (1 << IRQNumber);
		}else if(IRQNumber >= 32 && IRQNumber < 64){
			*NVIC_ICER1 |= (1 << IRQNumber % 32);
		}else if(IRQNumber >= 64 && IRQNumber < 96){
			*NVIC_ICER2 |= (1 << IRQNumber % 32);
		}
	}
}
/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_IRQ_Priority_Cnfg(uint8_t IRQNumber, uint8_t IRQPriority){
	uint8_t iprx = IRQNumber / 4;
	uint8_t sector = IRQNumber % 4;
	uint8_t shift_to = (8 * sector) + (8 - NO_PRIOR_BITS_IMPL);
	*(NVIC_IPR_BASE_ADDR + iprx) &= ~(0xFU << shift_to);
	*(NVIC_IPR_BASE_ADDR + iprx) |= ((uint32_t)IRQPriority << shift_to);
}

/*
 * @fn        - GPIO_PeriClockControl
 *
 * @brief     - this function enables or disables peripheral clock for GPIO port
 *
 * @param[0]  - base address of the gpio peripheral
 * @param[1]  - ENABLE or DISEBLE value
 * @param[2]  -
 *
 * @return    - none
 *
 * @Note      - none
 */
void GPIO_IRQHandler(uint8_t PinNumber){
	if(EXTI->EXTI_PR & (1 << PinNumber)){
		// clear
		EXTI->EXTI_PR = (1 << PinNumber);
	}
}
