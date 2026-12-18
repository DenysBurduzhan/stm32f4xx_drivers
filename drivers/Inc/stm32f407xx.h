

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#include <stdint.h>
#include <stddef.h>

#define __vol volatile
#define __weak __attribute__((weak))

//ARM Cortex Mx Processor NVIC ISERx register Addresses
#define NVIC_ISER0 (__vol uint32_t*)0xE000E100
#define NVIC_ISER1 (__vol uint32_t*)0xE000E104
#define NVIC_ISER2 (__vol uint32_t*)0xE000E108
#define NVIC_ISER3 (__vol uint32_t*)0xE000E10C
#define NVIC_ISER4 (__vol uint32_t*)0xE000E110
#define NVIC_ISER5 (__vol uint32_t*)0xE000E114
#define NVIC_ISER6 (__vol uint32_t*)0xE000E118
#define NVIC_ISER7 (__vol uint32_t*)0xE000E11C

//ARM Cortex Mx Processor NVIC ICERx register Addresses
#define NVIC_ICER0 (__vol uint32_t*)0XE000E180
#define NVIC_ICER1 (__vol uint32_t*)0XE000E184
#define NVIC_ICER2 (__vol uint32_t*)0XE000E188
#define NVIC_ICER3 (__vol uint32_t*)0XE000E18C
#define NVIC_ICER4 (__vol uint32_t*)0XE000E190
#define NVIC_ICER5 (__vol uint32_t*)0XE000E194
#define NVIC_ICER6 (__vol uint32_t*)0XE000E198
#define NVIC_ICER7 (__vol uint32_t*)0XE000E19C

//ARM Cortex Mx Processor NVIC Priority (IPR) register Addresses
#define NVIC_IPR_BASE_ADDR (__vol uint32_t*)0xE000E400

//ARM Cortex Mx Processor amount bits of priority implemented
#define NO_PRIOR_BITS_IMPL 4

//Base memory addr
#define FLASH_BASE_ADDR 0x08000000U
#define SRAM1_BASE_ADDR 0x20000000U
#define SRAM SRAM1_BASE_ADDR
#define SRAM2_BASE_ADDR 0x2001C000U
#define ROM  0x1FFF0000U


#define PERIPHERAL_BASE_ADDR 0x40000000U
#define APB1_BUS_ADDR PERIPHERAL_BASE_ADDR
#define APB2_BUS_ADDR 0x40010000U
#define AHB1_BUS_ADDR 0x40020000U
#define AHB2_BUS_ADDR 0x50000000U


//AHB1
#define GPIOA_ADDR AHB1_BUS_ADDR
#define GPIOB_ADDR 0x40020400U
#define GPIOC_ADDR 0x40020800U
#define GPIOD_ADDR 0x40020C00U
#define GPIOE_ADDR 0x40021000U
#define GPIOF_ADDR 0x40021400U
#define GPIOG_ADDR 0x40021800U
#define GPIOH_ADDR 0x40021C00U
#define GPIOI_ADDR 0x40022000U
#define GPIOJ_ADDR 0x40022400U
#define GPIOK_ADDR 0x40022800U

#define RCC_BASEADDR 0x40023800U

//APB1

#define I2C1_ADDR 0x40005400U
#define I2C2_ADDR 0x40005800U
#define I2C3_ADDR 0x40005C00U
#define SPI2_ADDR 0x40003800U
#define SPI3_ADDR 0x40003C00U
#define USART2_ADDR 0x40004400U
#define USART3_ADDR 0x40004800U
#define UART4_ADDR 0x40004C00U
#define UART5_ADDR 0x40005000U

//APB2
#define USART1_ADDR 0x40011000U
#define USART6_ADDR 0x40011400U
#define SPI1_ADDR 0x40013000U
#define SPI4_ADDR 0x40013400U
#define SPI5_ADDR 0x40015000U
#define SPI6_ADDR 0x40015400U
#define SYSCFG_ADDR 0x40013800U
#define EXTI_BASEADDR 0x40013C00U


//Peripheral structures
typedef struct{
	__vol uint32_t I2C_CR1;
	__vol uint32_t I2C_CR2;
	__vol uint32_t I2C_OAR1;
	__vol uint32_t I2C_OAR2;
	__vol uint32_t I2C_DR;
	__vol uint32_t I2C_SR1;
	__vol uint32_t I2C_SR2;
	__vol uint32_t I2C_CCR;
	__vol uint32_t I2C_TRISE;
	__vol uint32_t I2C_FLTR;
}I2C_RegDef_t;

typedef struct{
	__vol uint32_t SPI_CR1;
	__vol uint32_t SPI_CR2;
	__vol uint32_t SPI_SR;
	__vol uint32_t SPI_DR;
	__vol uint32_t SPI_CRCPR;
	__vol uint32_t SPI_RXCRCR;
	__vol uint32_t SPI_TXCRCR;
	__vol uint32_t SPI_I2SCFGR;
	__vol uint32_t SPI_I2SPR;
}SPI_RegDef_t;


typedef struct{
	__vol uint32_t MODER;
	__vol uint32_t OTYPER;
	__vol uint32_t OSPEEDR;
	__vol uint32_t PUPDR;
	__vol uint32_t IDR;
	__vol uint32_t ODR;
	__vol uint32_t BSRR;
	__vol uint32_t LCKR;
	__vol uint32_t AFRL;
	__vol uint32_t AFRH;
}GPIO_RegDef_t;

typedef struct{
	__vol uint32_t RCC_CR;
	__vol uint32_t RCC_PLLCFGR;
	__vol uint32_t RCC_CFGR;
	__vol uint32_t RCC_CIR;
	__vol uint32_t RCC_AHB1RSTR;
	__vol uint32_t RCC_AHB2RSTR;
	__vol uint32_t RCC_AHB3RSTR;
	__vol uint32_t RESERVED0;
	__vol uint32_t RCC_APB1RSTR;
	__vol uint32_t RCC_APB2RSTR;
	__vol uint32_t RESERVED1;
	__vol uint32_t RESERVED2;
	__vol uint32_t RCC_AHB1ENR;
	__vol uint32_t RCC_AHB2ENR;
	__vol uint32_t RCC_AHB3ENR;
	__vol uint32_t RESERVED3;
	__vol uint32_t RCC_APB1ENR;
	__vol uint32_t RCC_APB2ENR;
	__vol uint32_t RESERVED4;
	__vol uint32_t RESERVED5;
	__vol uint32_t RCC_AHB1LPENR;
	__vol uint32_t RCC_AHB2LPENR;
	__vol uint32_t RCC_AHB3LPENR;
	__vol uint32_t RESERVED6;
	__vol uint32_t RCC_APB1LPENR;
	__vol uint32_t RCC_APB2LPENR;
	__vol uint32_t RESERVED7;
	__vol uint32_t RESERVED8;
	__vol uint32_t RCC_BDCR;
	__vol uint32_t RCC_CSR;
	__vol uint32_t RESERVED9;
	__vol uint32_t RESERVED10;
	__vol uint32_t RCC_SSCGR;
	__vol uint32_t RCC_PLLI2SCFGR;
}RCC_RegDef_t;

typedef struct{
	__vol uint32_t EXTI_IMR;
	__vol uint32_t EXTI_EMR;
	__vol uint32_t EXTI_RTSR;
	__vol uint32_t EXTI_FTSR;
	__vol uint32_t EXTI_SWIER;
	__vol uint32_t EXTI_PR;
}EXTI_RegDef_t;

typedef struct{
	__vol uint32_t SYSCFG_MEMRMP;
	__vol uint32_t SYSCFG_PMC;
	__vol uint32_t SYSCFG_EXTICR[4];
	__vol uint32_t RESERVED[2];
	__vol uint32_t SYSCFG_CMPCR;
}SYSCFG_RegDef_t;
//defines peripheral regs for structures
#define GPIOA ((GPIO_RegDef_t*)GPIOA_ADDR)
#define GPIOB ((GPIO_RegDef_t*)GPIOB_ADDR)
#define GPIOC ((GPIO_RegDef_t*)GPIOC_ADDR)
#define GPIOD ((GPIO_RegDef_t*)GPIOD_ADDR)
#define GPIOE ((GPIO_RegDef_t*)GPIOE_ADDR)
#define GPIOF ((GPIO_RegDef_t*)GPIOF_ADDR)
#define GPIOG ((GPIO_RegDef_t*)GPIOG_ADDR)
#define GPIOH ((GPIO_RegDef_t*)GPIOH_ADDR)
#define GPIOI ((GPIO_RegDef_t*)GPIOI_ADDR)
#define GPIOJ ((GPIO_RegDef_t*)GPIOJ_ADDR)
#define GPIOK ((GPIO_RegDef_t*)GPIOK_ADDR)

#define SPI1 ((SPI_RegDef_t*)SPI1_ADDR)
#define SPI2 ((SPI_RegDef_t*)SPI2_ADDR)
#define SPI3 ((SPI_RegDef_t*)SPI3_ADDR)
#define SPI4 ((SPI_RegDef_t*)SPI4_ADDR)
#define SPI5 ((SPI_RegDef_t*)SPI5_ADDR)
#define SPI6 ((SPI_RegDef_t*)SPI6_ADDR)

#define I2C1 ((I2C_RegDef_t*)I2C1_ADDR)
#define I2C2 ((I2C_RegDef_t*)I2C2_ADDR)
#define I2C3 ((I2C_RegDef_t*)I2C3_ADDR)

#define RCC ((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI ((EXTI_RegDef_t*)EXTI_BASEADDR)
#define SYSCFG ((SYSCFG_RegDef_t*)SYSCFG_ADDR)
//GPIO_RegDef_t *gpio_a_cnfg = GPIOA;//example
//RCC_RegDef_t *rcc_cnfg = RCC;//example

//Clock enable macros for GPIOx
#define GPIOA_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 4))
#define GPIOF_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 5))
#define GPIOG_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 6))
#define GPIOH_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 7))
#define GPIOI_PCLK_EN() (RCC->RCC_AHB1ENR |= (1 << 8))

//Clock enable macros for I2C
#define I2C1_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 23))

//Clock enable macros for SPI
#define SPI1_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 15))
#define SPI4_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 13))
#define SPI5_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 20))
#define SPI6_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 21))

//Clock enable macros for USART
#define USART1_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 4))
#define USART2_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 17))
#define USART3_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 18))
#define USART6_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 5))

//Clock enable macros for UART
#define UART4_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 19))
#define UART5_PCLK_EN() (RCC->RCC_APB1ENR |= (1 << 20))

//Clock enable macros for SYSCFG
#define SYSCFG_PCLK_EN() (RCC->RCC_APB2ENR |= (1 << 14))

//Clock disable macros for GPIOx
#define GPIOA_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 0))
#define GPIOB_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 1))
#define GPIOC_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 2))
#define GPIOD_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 3))
#define GPIOE_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 4))
#define GPIOF_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 5))
#define GPIOG_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 6))
#define GPIOH_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 7))
#define GPIOI_PCLK_DI() (RCC->RCC_AHB1ENR &=~ (1 << 8))

//Clock disable macros for I2C
#define I2C1_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 21))
#define I2C2_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 22))
#define I2C3_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 23))

//Clock disable macros for SPI
#define SPI1_PCLK_DI() (RCC->RCC_APB2ENR &=~ (1 << 12))
#define SPI2_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 14))
#define SPI3_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 15))
#define SPI4_PCLK_DI() (RCC->RCC_APB2ENR &=~ (1 << 13))
#define SPI5_PCLK_DI() (RCC->RCC_APB2ENR &=~ (1 << 20))
#define SPI6_PCLK_DI() (RCC->RCC_APB2ENR &=~ (1 << 21))

//Clock disable macros for USART
#define USART1_PCLK_DI() (RCC->RCC_APB2ENR &=~ (1 << 4))
#define USART2_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 17))
#define USART3_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 18))
#define USART6_PCLK_DI() (RCC->RCC_APB2ENR &=~ (1 << 5))

//Clock disable macros for UART
#define UART4_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 19))
#define UART5_PCLK_DI() (RCC->RCC_APB1ENR &=~ (1 << 20))

//Clock disable macros for SYSCFG
#define SYSCFG_PCLK_DI() (RCC->RCC_APB2ENR &=~ (1 << 14))

//DI or EN pin's states
#define SET 1
#define RESET 0
#define ENABLE SET
#define DISABLE RESET
#define FLAG_RESET RESET
#define FLAG_SET SET

//reset GPIO macros
#define GPIOA_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 0)); (RCC->RCC_AHB1RSTR &=~ (1 << 0));} while(0)
#define GPIOB_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 1)); (RCC->RCC_AHB1RSTR &=~ (1 << 1));} while(0)
#define GPIOC_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 2)); (RCC->RCC_AHB1RSTR &=~ (1 << 2));} while(0)
#define GPIOD_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 3)); (RCC->RCC_AHB1RSTR &=~ (1 << 3));} while(0)
#define GPIOE_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 4)); (RCC->RCC_AHB1RSTR &=~ (1 << 4));} while(0)
#define GPIOF_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 5)); (RCC->RCC_AHB1RSTR &=~ (1 << 5));} while(0)
#define GPIOG_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 6)); (RCC->RCC_AHB1RSTR &=~ (1 << 6));} while(0)
#define GPIOH_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 7)); (RCC->RCC_AHB1RSTR &=~ (1 << 7));} while(0)
#define GPIOI_RESET_PORT() do{(RCC->RCC_AHB1RSTR |= (1 << 8)); (RCC->RCC_AHB1RSTR &=~ (1 << 8));} while(0)

//reset SPI macros
#define SPI1_RESET() do{(RCC->RCC_APB2RSTR |= (1 << 12)); (RCC->RCC_APB2RSTR &=~ (1 << 12));} while(0)
#define SPI2_RESET() do{(RCC->RCC_APB1RSTR |= (1 << 14)); (RCC->RCC_APB1RSTR &=~ (1 << 14));} while(0)
#define SPI3_RESET() do{(RCC->RCC_APB1RSTR |= (1 << 15)); (RCC->RCC_APB1RSTR &=~ (1 << 15));} while(0)
#define SPI4_RESET() do{(RCC->RCC_APB2RSTR |= (1 << 13)); (RCC->RCC_APB2RSTR &=~ (1 << 13));} while(0)
#define SPI5_RESET() do{(RCC->RCC_APB2RSTR |= (1 << 20)); (RCC->RCC_APB2RSTR &=~ (1 << 20));} while(0)
#define SPI6_RESET() do{(RCC->RCC_APB2RSTR |= (1 << 21)); (RCC->RCC_APB2RSTR &=~ (1 << 21));} while(0)

//reset I2C macros
#define I2C1_RESET() do{(RCC->RCC_APB1RSTR |= (1 << 21)); (RCC->RCC_APB1RSTR &=~ (1 << 21));} while(0)
#define I2C2_RESET() do{(RCC->RCC_APB1RSTR |= (1 << 22)); (RCC->RCC_APB1RSTR &=~ (1 << 22));} while(0)
#define I2C3_RESET() do{(RCC->RCC_APB1RSTR |= (1 << 23)); (RCC->RCC_APB1RSTR &=~ (1 << 23));} while(0)


//I2C bit position definitions

//I2C_CR1
#define I2C_CR1_PE 0
#define I2C_CR1_NOSTRETCH 7
#define I2C_CR1_START 8
#define I2C_CR1_STOP 9
#define I2C_CR1_ACK 10
#define I2C_CR1_SWRST 15

//I2C_CR2
#define I2C_CR2_FREQ 5
#define I2C_CR2_ITERREN 8
#define I2C_CR2_ITEVTEN 9
#define I2C_CR2_ITBUFEN 10

//I2C_SR1
#define I2C_SR1_SB 0
#define I2C_SR1_ADDR 1
#define I2C_SR1_BTF 2
#define I2C_SR1_ADD10 3
#define I2C_SR1_STOPF 4
#define I2C_SR1_RXNE 6
#define I2C_SR1_TXE 7
#define I2C_SR1_BERR 8
#define I2C_SR1_ARLO 9
#define I2C_SR1_AF 10
#define I2C_SR1_OVR 11
#define I2C_SR1_TIMEOUT 14

//I2C_SR2
#define I2C_SR2_MSL 0
#define I2C_SR2_BUSY 1
#define I2C_SR2_TRA 2
#define I2C_SR2_GENCALL 4
#define I2C_SR2_DUALF 7

//I2C_CCR
#define I2C_CCR_CRR 11
#define I2C_CCR_DUTY 14
#define I2C_CCR_FS 15

//SPI bit position definitions
//SPI_CR1
#define SPI_CR1_CPHA 0
#define SPI_CR1_CPOL 1
#define SPI_CR1_MSTR 2
#define SPI_CR1_BR   3
#define SPI_CR1_SPE  6
#define SPI_CR1_LSBFIRST 7
#define SPI_CR1_SSI  8
#define SPI_CR1_SSM  9
#define SPI_CR1_RXONLY 10
#define SPI_CR1_DFF  11
#define SPI_CR1_CRCNEXT 12
#define SPI_CR1_CRCEN 13
#define SPI_CR1_BIDIOE 14
#define SPI_CR1_BIDIMODE 15

//SPI_CR2
#define SPI_CR2_RXDMAEN 0
#define SPI_CR2_TXDMAEN 1
#define SPI_CR2_SSOE 2
#define SPI_CR2_FRF  4
#define SPI_CR2_ERRIE 5
#define SPI_CR2_RXNEIE 6
#define SPI_CR2_TXEIE  7

//SPI_SR
#define SPI_SR_RXNE 0
#define SPI_SR_TXE 1
#define SPI_SR_CHSIDE 2
#define SPI_SR_UDR 3
#define SPI_SR_CRCERR 4
#define SPI_SR_MODF 5
#define SPI_SR_OVR 6
#define SPI_SR_BSY 7
#define SPI_SR_FRE 8

// return code of given GPIO addr
#define GPIO_BASE_ADDR_TO_CODE(x) (x == GPIOA)? 0 : \
		                          (x == GPIOB)? 1 : \
				                  (x == GPIOC)? 2 : \
						          (x == GPIOD)? 3 : \
								  (x == GPIOE)? 4 : \
								  (x == GPIOF)? 5 : \
								  (x == GPIOG)? 6 : \
								  (x == GPIOH)? 7 : \
								  (x == GPIOI)? 8 : 0

// Interrupt request numbers for GPIO
#define IRQ_NO_EXTI0 6
#define IRQ_NO_EXTI1 7
#define IRQ_NO_EXTI2 8
#define IRQ_NO_EXTI3 9
#define IRQ_NO_EXTI4 10
#define IRQ_NO_EXTI9_5 23
#define IRQ_NO_EXTI015_10 40

// Interrupt request numbers for SPI
#define IRQ_NO_SPI1 35
#define IRQ_NO_SPI2 36
#define IRQ_NO_SPI3 51

// Interrupt request numbers for I2C
#define IRQ_NO_I2C1_EV 31
#define IRQ_NO_I2C1_ER 32
#define IRQ_NO_I2C2_EV 33
#define IRQ_NO_I2C2_ER 34
#define IRQ_NO_I2C3_EV 72
#define IRQ_NO_I2C3_ER 73


#include "stm32f407xx_gpio_driver.h"
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_i2c_driver.h"

#endif /* INC_STM32F407XX_H_ */
