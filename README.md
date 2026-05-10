# STM32F401 Bare-Metal SPI Interrupt Driver

A register-level SPI driver implementation for the STM32F401 microcontroller using Embedded C without HAL libraries.

## Features

- Bare-metal SPI driver
- Interrupt-based SPI transmission/reception
- GPIO driver implementation
- NVIC interrupt configuration
- EXTI support
- Callback-based event handling
- Full duplex SPI communication
- 8-bit and 16-bit SPI support
- Master/Slave configuration
- Software Slave Management (SSM)
- Hardware Slave Output Enable (SSOE)

---

# Project Structure

```text
Drivers/
│
├── STM32F401XX.h
├── STM32F401_GPIO.h
├── STM32F401_GPIO.c
├── STM32F401_SPI.h
└── STM32F401_SPI.c

Application/
└── main.c
```

---

# Hardware Used

- STM32F401RE Nucleo Board
- Arduino UNO (SPI Slave)
- Push Button
- Logic Analyzer (optional)

---

# SPI Configuration

| Parameter | Value |
|---|---|
| SPI Instance | SPI2 |
| Mode | Master |
| Bus Config | Full Duplex |
| Clock Speed | DIV8 |
| Data Frame | 8-bit |
| CPOL | LOW |
| CPHA | LOW |
| SSM | Disabled |
| NSS | Hardware Output |

---

# Interrupt Workflow

```text
Application
   ↓
SPI_Send_data_IT()
   ↓
TXE Interrupt Enabled
   ↓
SPI IRQ Handler
   ↓
TXE ISR
   ↓
Data Written to DR
   ↓
Callback Event
```

---

# APIs Implemented

## GPIO APIs

```c
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
uint8_t GPIO_Read_Pin(GPIO_RegDef_t *pGPIOx,uint8_t pinnumber);
void GPIO_Write_Pin(GPIO_RegDef_t *pGPIOx,uint8_t pinnumber,uint8_t value);
```

## SPI APIs

```c
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_Send_data(SPI_RegDef_t *pSPIx,uint8_t *pTxBuffer,uint32_t len);
uint8_t SPI_Send_data_IT(SPI_Handle_t *pSPIHandle,uint8_t *pTxBuffer,uint32_t len);
void SPI_IRQHandle(SPI_Handle_t *pSPIHandle);
```

---

# Callback Mechanism

The driver uses weak callbacks for application event handling.

```c
void SPI_ApplicationEventCallBack(
        SPI_Handle_t *pSPIHandle,
        uint8_t AppEv);
```

Supported events:

- SPI_EVENT_TX_CMPLT
- SPI_EVENT_RX_CMPLT
- SPI_EVENT_OVR_ERR
- SPI_EVENT_CRC_ERR

---

# How to Run

1. Configure GPIO pins for SPI2
2. Initialize SPI peripheral
3. Enable SPI interrupt in NVIC
4. Enable SPI peripheral
5. Start interrupt transmission

---

# Example

```c
SPI_Send_data_IT(&SPI2Handle, txBuffer, 3);
```

---

# Future Improvements

- DMA support
- RTOS integration
- Ring buffers
- Timeout support
- CRC validation
- SPI slave implementation

---

# Author

Srinath Gatla

Embedded Systems | Firmware Development | STM32 | Bare-Metal Programming
