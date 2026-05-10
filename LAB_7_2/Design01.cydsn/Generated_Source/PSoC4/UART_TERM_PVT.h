/***************************************************************************//**
* \file .h
* \version 4.0
*
* \brief
*  This private file provides constants and parameter values for the
*  SCB Component.
*  Please do not use this file or its content in your project.
*
* Note:
*
********************************************************************************
* \copyright
* Copyright 2013-2017, Cypress Semiconductor Corporation. All rights reserved.
* You may use this file only in accordance with the license, terms, conditions,
* disclaimers, and limitations in the end user license agreement accompanying
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_SCB_PVT_UART_TERM_H)
#define CY_SCB_PVT_UART_TERM_H

#include "UART_TERM.h"


/***************************************
*     Private Function Prototypes
***************************************/

/* APIs to service INTR_I2C_EC register */
#define UART_TERM_SetI2CExtClkInterruptMode(interruptMask) UART_TERM_WRITE_INTR_I2C_EC_MASK(interruptMask)
#define UART_TERM_ClearI2CExtClkInterruptSource(interruptMask) UART_TERM_CLEAR_INTR_I2C_EC(interruptMask)
#define UART_TERM_GetI2CExtClkInterruptSource()                (UART_TERM_INTR_I2C_EC_REG)
#define UART_TERM_GetI2CExtClkInterruptMode()                  (UART_TERM_INTR_I2C_EC_MASK_REG)
#define UART_TERM_GetI2CExtClkInterruptSourceMasked()          (UART_TERM_INTR_I2C_EC_MASKED_REG)

#if (!UART_TERM_CY_SCBIP_V1)
    /* APIs to service INTR_SPI_EC register */
    #define UART_TERM_SetSpiExtClkInterruptMode(interruptMask) \
                                                                UART_TERM_WRITE_INTR_SPI_EC_MASK(interruptMask)
    #define UART_TERM_ClearSpiExtClkInterruptSource(interruptMask) \
                                                                UART_TERM_CLEAR_INTR_SPI_EC(interruptMask)
    #define UART_TERM_GetExtSpiClkInterruptSource()                 (UART_TERM_INTR_SPI_EC_REG)
    #define UART_TERM_GetExtSpiClkInterruptMode()                   (UART_TERM_INTR_SPI_EC_MASK_REG)
    #define UART_TERM_GetExtSpiClkInterruptSourceMasked()           (UART_TERM_INTR_SPI_EC_MASKED_REG)
#endif /* (!UART_TERM_CY_SCBIP_V1) */

#if(UART_TERM_SCB_MODE_UNCONFIG_CONST_CFG)
    extern void UART_TERM_SetPins(uint32 mode, uint32 subMode, uint32 uartEnableMask);
#endif /* (UART_TERM_SCB_MODE_UNCONFIG_CONST_CFG) */


/***************************************
*     Vars with External Linkage
***************************************/

#if (UART_TERM_SCB_IRQ_INTERNAL)
#if !defined (CY_REMOVE_UART_TERM_CUSTOM_INTR_HANDLER)
    extern cyisraddress UART_TERM_customIntrHandler;
#endif /* !defined (CY_REMOVE_UART_TERM_CUSTOM_INTR_HANDLER) */
#endif /* (UART_TERM_SCB_IRQ_INTERNAL) */

extern UART_TERM_BACKUP_STRUCT UART_TERM_backup;

#if(UART_TERM_SCB_MODE_UNCONFIG_CONST_CFG)
    /* Common configuration variables */
    extern uint8 UART_TERM_scbMode;
    extern uint8 UART_TERM_scbEnableWake;
    extern uint8 UART_TERM_scbEnableIntr;

    /* I2C configuration variables */
    extern uint8 UART_TERM_mode;
    extern uint8 UART_TERM_acceptAddr;

    /* SPI/UART configuration variables */
    extern volatile uint8 * UART_TERM_rxBuffer;
    extern uint8   UART_TERM_rxDataBits;
    extern uint32  UART_TERM_rxBufferSize;

    extern volatile uint8 * UART_TERM_txBuffer;
    extern uint8   UART_TERM_txDataBits;
    extern uint32  UART_TERM_txBufferSize;

    /* EZI2C configuration variables */
    extern uint8 UART_TERM_numberOfAddr;
    extern uint8 UART_TERM_subAddrSize;
#endif /* (UART_TERM_SCB_MODE_UNCONFIG_CONST_CFG) */

#if (! (UART_TERM_SCB_MODE_I2C_CONST_CFG || \
        UART_TERM_SCB_MODE_EZI2C_CONST_CFG))
    extern uint16 UART_TERM_IntrTxMask;
#endif /* (! (UART_TERM_SCB_MODE_I2C_CONST_CFG || \
              UART_TERM_SCB_MODE_EZI2C_CONST_CFG)) */


/***************************************
*        Conditional Macro
****************************************/

#if(UART_TERM_SCB_MODE_UNCONFIG_CONST_CFG)
    /* Defines run time operation mode */
    #define UART_TERM_SCB_MODE_I2C_RUNTM_CFG     (UART_TERM_SCB_MODE_I2C      == UART_TERM_scbMode)
    #define UART_TERM_SCB_MODE_SPI_RUNTM_CFG     (UART_TERM_SCB_MODE_SPI      == UART_TERM_scbMode)
    #define UART_TERM_SCB_MODE_UART_RUNTM_CFG    (UART_TERM_SCB_MODE_UART     == UART_TERM_scbMode)
    #define UART_TERM_SCB_MODE_EZI2C_RUNTM_CFG   (UART_TERM_SCB_MODE_EZI2C    == UART_TERM_scbMode)
    #define UART_TERM_SCB_MODE_UNCONFIG_RUNTM_CFG \
                                                        (UART_TERM_SCB_MODE_UNCONFIG == UART_TERM_scbMode)

    /* Defines wakeup enable */
    #define UART_TERM_SCB_WAKE_ENABLE_CHECK       (0u != UART_TERM_scbEnableWake)
#endif /* (UART_TERM_SCB_MODE_UNCONFIG_CONST_CFG) */

/* Defines maximum number of SCB pins */
#if (!UART_TERM_CY_SCBIP_V1)
    #define UART_TERM_SCB_PINS_NUMBER    (7u)
#else
    #define UART_TERM_SCB_PINS_NUMBER    (2u)
#endif /* (!UART_TERM_CY_SCBIP_V1) */

#endif /* (CY_SCB_PVT_UART_TERM_H) */


/* [] END OF FILE */
