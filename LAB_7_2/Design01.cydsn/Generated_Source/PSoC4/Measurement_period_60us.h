/*******************************************************************************
* File Name: Measurement_period_60us.h
* Version 2.10
*
* Description:
*  This file provides constants and parameter values for the Measurement_period_60us
*  component.
*
* Note:
*  None
*
********************************************************************************
* Copyright 2013-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions,
* disclaimers, and limitations in the end user license agreement accompanying
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_TCPWM_Measurement_period_60us_H)
#define CY_TCPWM_Measurement_period_60us_H


#include "CyLib.h"
#include "cytypes.h"
#include "cyfitter.h"


/*******************************************************************************
* Internal Type defines
*******************************************************************************/

/* Structure to save state before go to sleep */
typedef struct
{
    uint8  enableState;
} Measurement_period_60us_BACKUP_STRUCT;


/*******************************************************************************
* Variables
*******************************************************************************/
extern uint8  Measurement_period_60us_initVar;


/***************************************
*   Conditional Compilation Parameters
****************************************/

#define Measurement_period_60us_CY_TCPWM_V2                    (CYIPBLOCK_m0s8tcpwm_VERSION == 2u)
#define Measurement_period_60us_CY_TCPWM_4000                  (CY_PSOC4_4000)

/* TCPWM Configuration */
#define Measurement_period_60us_CONFIG                         (1lu)

/* Quad Mode */
/* Parameters */
#define Measurement_period_60us_QUAD_ENCODING_MODES            (0lu)
#define Measurement_period_60us_QUAD_AUTO_START                (1lu)

/* Signal modes */
#define Measurement_period_60us_QUAD_INDEX_SIGNAL_MODE         (0lu)
#define Measurement_period_60us_QUAD_PHIA_SIGNAL_MODE          (3lu)
#define Measurement_period_60us_QUAD_PHIB_SIGNAL_MODE          (3lu)
#define Measurement_period_60us_QUAD_STOP_SIGNAL_MODE          (0lu)

/* Signal present */
#define Measurement_period_60us_QUAD_INDEX_SIGNAL_PRESENT      (0lu)
#define Measurement_period_60us_QUAD_STOP_SIGNAL_PRESENT       (0lu)

/* Interrupt Mask */
#define Measurement_period_60us_QUAD_INTERRUPT_MASK            (1lu)

/* Timer/Counter Mode */
/* Parameters */
#define Measurement_period_60us_TC_RUN_MODE                    (0lu)
#define Measurement_period_60us_TC_COUNTER_MODE                (0lu)
#define Measurement_period_60us_TC_COMP_CAP_MODE               (2lu)
#define Measurement_period_60us_TC_PRESCALER                   (0lu)

/* Signal modes */
#define Measurement_period_60us_TC_RELOAD_SIGNAL_MODE          (0lu)
#define Measurement_period_60us_TC_COUNT_SIGNAL_MODE           (3lu)
#define Measurement_period_60us_TC_START_SIGNAL_MODE           (0lu)
#define Measurement_period_60us_TC_STOP_SIGNAL_MODE            (0lu)
#define Measurement_period_60us_TC_CAPTURE_SIGNAL_MODE         (0lu)

/* Signal present */
#define Measurement_period_60us_TC_RELOAD_SIGNAL_PRESENT       (0lu)
#define Measurement_period_60us_TC_COUNT_SIGNAL_PRESENT        (0lu)
#define Measurement_period_60us_TC_START_SIGNAL_PRESENT        (0lu)
#define Measurement_period_60us_TC_STOP_SIGNAL_PRESENT         (0lu)
#define Measurement_period_60us_TC_CAPTURE_SIGNAL_PRESENT      (0lu)

/* Interrupt Mask */
#define Measurement_period_60us_TC_INTERRUPT_MASK              (1lu)

/* PWM Mode */
/* Parameters */
#define Measurement_period_60us_PWM_KILL_EVENT                 (0lu)
#define Measurement_period_60us_PWM_STOP_EVENT                 (0lu)
#define Measurement_period_60us_PWM_MODE                       (4lu)
#define Measurement_period_60us_PWM_OUT_N_INVERT               (0lu)
#define Measurement_period_60us_PWM_OUT_INVERT                 (0lu)
#define Measurement_period_60us_PWM_ALIGN                      (0lu)
#define Measurement_period_60us_PWM_RUN_MODE                   (0lu)
#define Measurement_period_60us_PWM_DEAD_TIME_CYCLE            (0lu)
#define Measurement_period_60us_PWM_PRESCALER                  (0lu)

/* Signal modes */
#define Measurement_period_60us_PWM_RELOAD_SIGNAL_MODE         (0lu)
#define Measurement_period_60us_PWM_COUNT_SIGNAL_MODE          (3lu)
#define Measurement_period_60us_PWM_START_SIGNAL_MODE          (0lu)
#define Measurement_period_60us_PWM_STOP_SIGNAL_MODE           (0lu)
#define Measurement_period_60us_PWM_SWITCH_SIGNAL_MODE         (0lu)

/* Signal present */
#define Measurement_period_60us_PWM_RELOAD_SIGNAL_PRESENT      (0lu)
#define Measurement_period_60us_PWM_COUNT_SIGNAL_PRESENT       (0lu)
#define Measurement_period_60us_PWM_START_SIGNAL_PRESENT       (0lu)
#define Measurement_period_60us_PWM_STOP_SIGNAL_PRESENT        (0lu)
#define Measurement_period_60us_PWM_SWITCH_SIGNAL_PRESENT      (0lu)

/* Interrupt Mask */
#define Measurement_period_60us_PWM_INTERRUPT_MASK             (1lu)


/***************************************
*    Initial Parameter Constants
***************************************/

/* Timer/Counter Mode */
#define Measurement_period_60us_TC_PERIOD_VALUE                (60lu)
#define Measurement_period_60us_TC_COMPARE_VALUE               (65535lu)
#define Measurement_period_60us_TC_COMPARE_BUF_VALUE           (65535lu)
#define Measurement_period_60us_TC_COMPARE_SWAP                (0lu)

/* PWM Mode */
#define Measurement_period_60us_PWM_PERIOD_VALUE               (12lu)
#define Measurement_period_60us_PWM_PERIOD_BUF_VALUE           (65535lu)
#define Measurement_period_60us_PWM_PERIOD_SWAP                (0lu)
#define Measurement_period_60us_PWM_COMPARE_VALUE              (6lu)
#define Measurement_period_60us_PWM_COMPARE_BUF_VALUE          (65535lu)
#define Measurement_period_60us_PWM_COMPARE_SWAP               (0lu)


/***************************************
*    Enumerated Types and Parameters
***************************************/

#define Measurement_period_60us__LEFT 0
#define Measurement_period_60us__RIGHT 1
#define Measurement_period_60us__CENTER 2
#define Measurement_period_60us__ASYMMETRIC 3

#define Measurement_period_60us__X1 0
#define Measurement_period_60us__X2 1
#define Measurement_period_60us__X4 2

#define Measurement_period_60us__PWM 4
#define Measurement_period_60us__PWM_DT 5
#define Measurement_period_60us__PWM_PR 6

#define Measurement_period_60us__INVERSE 1
#define Measurement_period_60us__DIRECT 0

#define Measurement_period_60us__CAPTURE 2
#define Measurement_period_60us__COMPARE 0

#define Measurement_period_60us__TRIG_LEVEL 3
#define Measurement_period_60us__TRIG_RISING 0
#define Measurement_period_60us__TRIG_FALLING 1
#define Measurement_period_60us__TRIG_BOTH 2

#define Measurement_period_60us__INTR_MASK_TC 1
#define Measurement_period_60us__INTR_MASK_CC_MATCH 2
#define Measurement_period_60us__INTR_MASK_NONE 0
#define Measurement_period_60us__INTR_MASK_TC_CC 3

#define Measurement_period_60us__UNCONFIG 8
#define Measurement_period_60us__TIMER 1
#define Measurement_period_60us__QUAD 3
#define Measurement_period_60us__PWM_SEL 7

#define Measurement_period_60us__COUNT_UP 0
#define Measurement_period_60us__COUNT_DOWN 1
#define Measurement_period_60us__COUNT_UPDOWN0 2
#define Measurement_period_60us__COUNT_UPDOWN1 3


/* Prescaler */
#define Measurement_period_60us_PRESCALE_DIVBY1                ((uint32)(0u << Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_PRESCALE_DIVBY2                ((uint32)(1u << Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_PRESCALE_DIVBY4                ((uint32)(2u << Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_PRESCALE_DIVBY8                ((uint32)(3u << Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_PRESCALE_DIVBY16               ((uint32)(4u << Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_PRESCALE_DIVBY32               ((uint32)(5u << Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_PRESCALE_DIVBY64               ((uint32)(6u << Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_PRESCALE_DIVBY128              ((uint32)(7u << Measurement_period_60us_PRESCALER_SHIFT))

/* TCPWM set modes */
#define Measurement_period_60us_MODE_TIMER_COMPARE             ((uint32)(Measurement_period_60us__COMPARE         <<  \
                                                                  Measurement_period_60us_MODE_SHIFT))
#define Measurement_period_60us_MODE_TIMER_CAPTURE             ((uint32)(Measurement_period_60us__CAPTURE         <<  \
                                                                  Measurement_period_60us_MODE_SHIFT))
#define Measurement_period_60us_MODE_QUAD                      ((uint32)(Measurement_period_60us__QUAD            <<  \
                                                                  Measurement_period_60us_MODE_SHIFT))
#define Measurement_period_60us_MODE_PWM                       ((uint32)(Measurement_period_60us__PWM             <<  \
                                                                  Measurement_period_60us_MODE_SHIFT))
#define Measurement_period_60us_MODE_PWM_DT                    ((uint32)(Measurement_period_60us__PWM_DT          <<  \
                                                                  Measurement_period_60us_MODE_SHIFT))
#define Measurement_period_60us_MODE_PWM_PR                    ((uint32)(Measurement_period_60us__PWM_PR          <<  \
                                                                  Measurement_period_60us_MODE_SHIFT))

/* Quad Modes */
#define Measurement_period_60us_MODE_X1                        ((uint32)(Measurement_period_60us__X1              <<  \
                                                                  Measurement_period_60us_QUAD_MODE_SHIFT))
#define Measurement_period_60us_MODE_X2                        ((uint32)(Measurement_period_60us__X2              <<  \
                                                                  Measurement_period_60us_QUAD_MODE_SHIFT))
#define Measurement_period_60us_MODE_X4                        ((uint32)(Measurement_period_60us__X4              <<  \
                                                                  Measurement_period_60us_QUAD_MODE_SHIFT))

/* Counter modes */
#define Measurement_period_60us_COUNT_UP                       ((uint32)(Measurement_period_60us__COUNT_UP        <<  \
                                                                  Measurement_period_60us_UPDOWN_SHIFT))
#define Measurement_period_60us_COUNT_DOWN                     ((uint32)(Measurement_period_60us__COUNT_DOWN      <<  \
                                                                  Measurement_period_60us_UPDOWN_SHIFT))
#define Measurement_period_60us_COUNT_UPDOWN0                  ((uint32)(Measurement_period_60us__COUNT_UPDOWN0   <<  \
                                                                  Measurement_period_60us_UPDOWN_SHIFT))
#define Measurement_period_60us_COUNT_UPDOWN1                  ((uint32)(Measurement_period_60us__COUNT_UPDOWN1   <<  \
                                                                  Measurement_period_60us_UPDOWN_SHIFT))

/* PWM output invert */
#define Measurement_period_60us_INVERT_LINE                    ((uint32)(Measurement_period_60us__INVERSE         <<  \
                                                                  Measurement_period_60us_INV_OUT_SHIFT))
#define Measurement_period_60us_INVERT_LINE_N                  ((uint32)(Measurement_period_60us__INVERSE         <<  \
                                                                  Measurement_period_60us_INV_COMPL_OUT_SHIFT))

/* Trigger modes */
#define Measurement_period_60us_TRIG_RISING                    ((uint32)Measurement_period_60us__TRIG_RISING)
#define Measurement_period_60us_TRIG_FALLING                   ((uint32)Measurement_period_60us__TRIG_FALLING)
#define Measurement_period_60us_TRIG_BOTH                      ((uint32)Measurement_period_60us__TRIG_BOTH)
#define Measurement_period_60us_TRIG_LEVEL                     ((uint32)Measurement_period_60us__TRIG_LEVEL)

/* Interrupt mask */
#define Measurement_period_60us_INTR_MASK_TC                   ((uint32)Measurement_period_60us__INTR_MASK_TC)
#define Measurement_period_60us_INTR_MASK_CC_MATCH             ((uint32)Measurement_period_60us__INTR_MASK_CC_MATCH)

/* PWM Output Controls */
#define Measurement_period_60us_CC_MATCH_SET                   (0x00u)
#define Measurement_period_60us_CC_MATCH_CLEAR                 (0x01u)
#define Measurement_period_60us_CC_MATCH_INVERT                (0x02u)
#define Measurement_period_60us_CC_MATCH_NO_CHANGE             (0x03u)
#define Measurement_period_60us_OVERLOW_SET                    (0x00u)
#define Measurement_period_60us_OVERLOW_CLEAR                  (0x04u)
#define Measurement_period_60us_OVERLOW_INVERT                 (0x08u)
#define Measurement_period_60us_OVERLOW_NO_CHANGE              (0x0Cu)
#define Measurement_period_60us_UNDERFLOW_SET                  (0x00u)
#define Measurement_period_60us_UNDERFLOW_CLEAR                (0x10u)
#define Measurement_period_60us_UNDERFLOW_INVERT               (0x20u)
#define Measurement_period_60us_UNDERFLOW_NO_CHANGE            (0x30u)

/* PWM Align */
#define Measurement_period_60us_PWM_MODE_LEFT                  (Measurement_period_60us_CC_MATCH_CLEAR        |   \
                                                         Measurement_period_60us_OVERLOW_SET           |   \
                                                         Measurement_period_60us_UNDERFLOW_NO_CHANGE)
#define Measurement_period_60us_PWM_MODE_RIGHT                 (Measurement_period_60us_CC_MATCH_SET          |   \
                                                         Measurement_period_60us_OVERLOW_NO_CHANGE     |   \
                                                         Measurement_period_60us_UNDERFLOW_CLEAR)
#define Measurement_period_60us_PWM_MODE_ASYM                  (Measurement_period_60us_CC_MATCH_INVERT       |   \
                                                         Measurement_period_60us_OVERLOW_SET           |   \
                                                         Measurement_period_60us_UNDERFLOW_CLEAR)

#if (Measurement_period_60us_CY_TCPWM_V2)
    #if(Measurement_period_60us_CY_TCPWM_4000)
        #define Measurement_period_60us_PWM_MODE_CENTER                (Measurement_period_60us_CC_MATCH_INVERT       |   \
                                                                 Measurement_period_60us_OVERLOW_NO_CHANGE     |   \
                                                                 Measurement_period_60us_UNDERFLOW_CLEAR)
    #else
        #define Measurement_period_60us_PWM_MODE_CENTER                (Measurement_period_60us_CC_MATCH_INVERT       |   \
                                                                 Measurement_period_60us_OVERLOW_SET           |   \
                                                                 Measurement_period_60us_UNDERFLOW_CLEAR)
    #endif /* (Measurement_period_60us_CY_TCPWM_4000) */
#else
    #define Measurement_period_60us_PWM_MODE_CENTER                (Measurement_period_60us_CC_MATCH_INVERT       |   \
                                                             Measurement_period_60us_OVERLOW_NO_CHANGE     |   \
                                                             Measurement_period_60us_UNDERFLOW_CLEAR)
#endif /* (Measurement_period_60us_CY_TCPWM_NEW) */

/* Command operations without condition */
#define Measurement_period_60us_CMD_CAPTURE                    (0u)
#define Measurement_period_60us_CMD_RELOAD                     (8u)
#define Measurement_period_60us_CMD_STOP                       (16u)
#define Measurement_period_60us_CMD_START                      (24u)

/* Status */
#define Measurement_period_60us_STATUS_DOWN                    (1u)
#define Measurement_period_60us_STATUS_RUNNING                 (2u)


/***************************************
*        Function Prototypes
****************************************/

void   Measurement_period_60us_Init(void);
void   Measurement_period_60us_Enable(void);
void   Measurement_period_60us_Start(void);
void   Measurement_period_60us_Stop(void);

void   Measurement_period_60us_SetMode(uint32 mode);
void   Measurement_period_60us_SetCounterMode(uint32 counterMode);
void   Measurement_period_60us_SetPWMMode(uint32 modeMask);
void   Measurement_period_60us_SetQDMode(uint32 qdMode);

void   Measurement_period_60us_SetPrescaler(uint32 prescaler);
void   Measurement_period_60us_TriggerCommand(uint32 mask, uint32 command);
void   Measurement_period_60us_SetOneShot(uint32 oneShotEnable);
uint32 Measurement_period_60us_ReadStatus(void);

void   Measurement_period_60us_SetPWMSyncKill(uint32 syncKillEnable);
void   Measurement_period_60us_SetPWMStopOnKill(uint32 stopOnKillEnable);
void   Measurement_period_60us_SetPWMDeadTime(uint32 deadTime);
void   Measurement_period_60us_SetPWMInvert(uint32 mask);

void   Measurement_period_60us_SetInterruptMode(uint32 interruptMask);
uint32 Measurement_period_60us_GetInterruptSourceMasked(void);
uint32 Measurement_period_60us_GetInterruptSource(void);
void   Measurement_period_60us_ClearInterrupt(uint32 interruptMask);
void   Measurement_period_60us_SetInterrupt(uint32 interruptMask);

void   Measurement_period_60us_WriteCounter(uint32 count);
uint32 Measurement_period_60us_ReadCounter(void);

uint32 Measurement_period_60us_ReadCapture(void);
uint32 Measurement_period_60us_ReadCaptureBuf(void);

void   Measurement_period_60us_WritePeriod(uint32 period);
uint32 Measurement_period_60us_ReadPeriod(void);
void   Measurement_period_60us_WritePeriodBuf(uint32 periodBuf);
uint32 Measurement_period_60us_ReadPeriodBuf(void);

void   Measurement_period_60us_WriteCompare(uint32 compare);
uint32 Measurement_period_60us_ReadCompare(void);
void   Measurement_period_60us_WriteCompareBuf(uint32 compareBuf);
uint32 Measurement_period_60us_ReadCompareBuf(void);

void   Measurement_period_60us_SetPeriodSwap(uint32 swapEnable);
void   Measurement_period_60us_SetCompareSwap(uint32 swapEnable);

void   Measurement_period_60us_SetCaptureMode(uint32 triggerMode);
void   Measurement_period_60us_SetReloadMode(uint32 triggerMode);
void   Measurement_period_60us_SetStartMode(uint32 triggerMode);
void   Measurement_period_60us_SetStopMode(uint32 triggerMode);
void   Measurement_period_60us_SetCountMode(uint32 triggerMode);

void   Measurement_period_60us_SaveConfig(void);
void   Measurement_period_60us_RestoreConfig(void);
void   Measurement_period_60us_Sleep(void);
void   Measurement_period_60us_Wakeup(void);


/***************************************
*             Registers
***************************************/

#define Measurement_period_60us_BLOCK_CONTROL_REG              (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TCPWM_CTRL )
#define Measurement_period_60us_BLOCK_CONTROL_PTR              ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TCPWM_CTRL )
#define Measurement_period_60us_COMMAND_REG                    (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TCPWM_CMD )
#define Measurement_period_60us_COMMAND_PTR                    ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TCPWM_CMD )
#define Measurement_period_60us_INTRRUPT_CAUSE_REG             (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TCPWM_INTR_CAUSE )
#define Measurement_period_60us_INTRRUPT_CAUSE_PTR             ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TCPWM_INTR_CAUSE )
#define Measurement_period_60us_CONTROL_REG                    (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__CTRL )
#define Measurement_period_60us_CONTROL_PTR                    ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__CTRL )
#define Measurement_period_60us_STATUS_REG                     (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__STATUS )
#define Measurement_period_60us_STATUS_PTR                     ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__STATUS )
#define Measurement_period_60us_COUNTER_REG                    (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__COUNTER )
#define Measurement_period_60us_COUNTER_PTR                    ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__COUNTER )
#define Measurement_period_60us_COMP_CAP_REG                   (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__CC )
#define Measurement_period_60us_COMP_CAP_PTR                   ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__CC )
#define Measurement_period_60us_COMP_CAP_BUF_REG               (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__CC_BUFF )
#define Measurement_period_60us_COMP_CAP_BUF_PTR               ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__CC_BUFF )
#define Measurement_period_60us_PERIOD_REG                     (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__PERIOD )
#define Measurement_period_60us_PERIOD_PTR                     ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__PERIOD )
#define Measurement_period_60us_PERIOD_BUF_REG                 (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__PERIOD_BUFF )
#define Measurement_period_60us_PERIOD_BUF_PTR                 ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__PERIOD_BUFF )
#define Measurement_period_60us_TRIG_CONTROL0_REG              (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TR_CTRL0 )
#define Measurement_period_60us_TRIG_CONTROL0_PTR              ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TR_CTRL0 )
#define Measurement_period_60us_TRIG_CONTROL1_REG              (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TR_CTRL1 )
#define Measurement_period_60us_TRIG_CONTROL1_PTR              ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TR_CTRL1 )
#define Measurement_period_60us_TRIG_CONTROL2_REG              (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TR_CTRL2 )
#define Measurement_period_60us_TRIG_CONTROL2_PTR              ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__TR_CTRL2 )
#define Measurement_period_60us_INTERRUPT_REQ_REG              (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR )
#define Measurement_period_60us_INTERRUPT_REQ_PTR              ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR )
#define Measurement_period_60us_INTERRUPT_SET_REG              (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR_SET )
#define Measurement_period_60us_INTERRUPT_SET_PTR              ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR_SET )
#define Measurement_period_60us_INTERRUPT_MASK_REG             (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR_MASK )
#define Measurement_period_60us_INTERRUPT_MASK_PTR             ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR_MASK )
#define Measurement_period_60us_INTERRUPT_MASKED_REG           (*(reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR_MASKED )
#define Measurement_period_60us_INTERRUPT_MASKED_PTR           ( (reg32 *) Measurement_period_60us_cy_m0s8_tcpwm_1__INTR_MASKED )


/***************************************
*       Registers Constants
***************************************/

/* Mask */
#define Measurement_period_60us_MASK                           ((uint32)Measurement_period_60us_cy_m0s8_tcpwm_1__TCPWM_CTRL_MASK)

/* Shift constants for control register */
#define Measurement_period_60us_RELOAD_CC_SHIFT                (0u)
#define Measurement_period_60us_RELOAD_PERIOD_SHIFT            (1u)
#define Measurement_period_60us_PWM_SYNC_KILL_SHIFT            (2u)
#define Measurement_period_60us_PWM_STOP_KILL_SHIFT            (3u)
#define Measurement_period_60us_PRESCALER_SHIFT                (8u)
#define Measurement_period_60us_UPDOWN_SHIFT                   (16u)
#define Measurement_period_60us_ONESHOT_SHIFT                  (18u)
#define Measurement_period_60us_QUAD_MODE_SHIFT                (20u)
#define Measurement_period_60us_INV_OUT_SHIFT                  (20u)
#define Measurement_period_60us_INV_COMPL_OUT_SHIFT            (21u)
#define Measurement_period_60us_MODE_SHIFT                     (24u)

/* Mask constants for control register */
#define Measurement_period_60us_RELOAD_CC_MASK                 ((uint32)(Measurement_period_60us_1BIT_MASK        <<  \
                                                                            Measurement_period_60us_RELOAD_CC_SHIFT))
#define Measurement_period_60us_RELOAD_PERIOD_MASK             ((uint32)(Measurement_period_60us_1BIT_MASK        <<  \
                                                                            Measurement_period_60us_RELOAD_PERIOD_SHIFT))
#define Measurement_period_60us_PWM_SYNC_KILL_MASK             ((uint32)(Measurement_period_60us_1BIT_MASK        <<  \
                                                                            Measurement_period_60us_PWM_SYNC_KILL_SHIFT))
#define Measurement_period_60us_PWM_STOP_KILL_MASK             ((uint32)(Measurement_period_60us_1BIT_MASK        <<  \
                                                                            Measurement_period_60us_PWM_STOP_KILL_SHIFT))
#define Measurement_period_60us_PRESCALER_MASK                 ((uint32)(Measurement_period_60us_8BIT_MASK        <<  \
                                                                            Measurement_period_60us_PRESCALER_SHIFT))
#define Measurement_period_60us_UPDOWN_MASK                    ((uint32)(Measurement_period_60us_2BIT_MASK        <<  \
                                                                            Measurement_period_60us_UPDOWN_SHIFT))
#define Measurement_period_60us_ONESHOT_MASK                   ((uint32)(Measurement_period_60us_1BIT_MASK        <<  \
                                                                            Measurement_period_60us_ONESHOT_SHIFT))
#define Measurement_period_60us_QUAD_MODE_MASK                 ((uint32)(Measurement_period_60us_3BIT_MASK        <<  \
                                                                            Measurement_period_60us_QUAD_MODE_SHIFT))
#define Measurement_period_60us_INV_OUT_MASK                   ((uint32)(Measurement_period_60us_2BIT_MASK        <<  \
                                                                            Measurement_period_60us_INV_OUT_SHIFT))
#define Measurement_period_60us_MODE_MASK                      ((uint32)(Measurement_period_60us_3BIT_MASK        <<  \
                                                                            Measurement_period_60us_MODE_SHIFT))

/* Shift constants for trigger control register 1 */
#define Measurement_period_60us_CAPTURE_SHIFT                  (0u)
#define Measurement_period_60us_COUNT_SHIFT                    (2u)
#define Measurement_period_60us_RELOAD_SHIFT                   (4u)
#define Measurement_period_60us_STOP_SHIFT                     (6u)
#define Measurement_period_60us_START_SHIFT                    (8u)

/* Mask constants for trigger control register 1 */
#define Measurement_period_60us_CAPTURE_MASK                   ((uint32)(Measurement_period_60us_2BIT_MASK        <<  \
                                                                  Measurement_period_60us_CAPTURE_SHIFT))
#define Measurement_period_60us_COUNT_MASK                     ((uint32)(Measurement_period_60us_2BIT_MASK        <<  \
                                                                  Measurement_period_60us_COUNT_SHIFT))
#define Measurement_period_60us_RELOAD_MASK                    ((uint32)(Measurement_period_60us_2BIT_MASK        <<  \
                                                                  Measurement_period_60us_RELOAD_SHIFT))
#define Measurement_period_60us_STOP_MASK                      ((uint32)(Measurement_period_60us_2BIT_MASK        <<  \
                                                                  Measurement_period_60us_STOP_SHIFT))
#define Measurement_period_60us_START_MASK                     ((uint32)(Measurement_period_60us_2BIT_MASK        <<  \
                                                                  Measurement_period_60us_START_SHIFT))

/* MASK */
#define Measurement_period_60us_1BIT_MASK                      ((uint32)0x01u)
#define Measurement_period_60us_2BIT_MASK                      ((uint32)0x03u)
#define Measurement_period_60us_3BIT_MASK                      ((uint32)0x07u)
#define Measurement_period_60us_6BIT_MASK                      ((uint32)0x3Fu)
#define Measurement_period_60us_8BIT_MASK                      ((uint32)0xFFu)
#define Measurement_period_60us_16BIT_MASK                     ((uint32)0xFFFFu)

/* Shift constant for status register */
#define Measurement_period_60us_RUNNING_STATUS_SHIFT           (30u)


/***************************************
*    Initial Constants
***************************************/

#define Measurement_period_60us_CTRL_QUAD_BASE_CONFIG                                                          \
        (((uint32)(Measurement_period_60us_QUAD_ENCODING_MODES     << Measurement_period_60us_QUAD_MODE_SHIFT))       |\
         ((uint32)(Measurement_period_60us_CONFIG                  << Measurement_period_60us_MODE_SHIFT)))

#define Measurement_period_60us_CTRL_PWM_BASE_CONFIG                                                           \
        (((uint32)(Measurement_period_60us_PWM_STOP_EVENT          << Measurement_period_60us_PWM_STOP_KILL_SHIFT))   |\
         ((uint32)(Measurement_period_60us_PWM_OUT_INVERT          << Measurement_period_60us_INV_OUT_SHIFT))         |\
         ((uint32)(Measurement_period_60us_PWM_OUT_N_INVERT        << Measurement_period_60us_INV_COMPL_OUT_SHIFT))   |\
         ((uint32)(Measurement_period_60us_PWM_MODE                << Measurement_period_60us_MODE_SHIFT)))

#define Measurement_period_60us_CTRL_PWM_RUN_MODE                                                              \
            ((uint32)(Measurement_period_60us_PWM_RUN_MODE         << Measurement_period_60us_ONESHOT_SHIFT))
            
#define Measurement_period_60us_CTRL_PWM_ALIGN                                                                 \
            ((uint32)(Measurement_period_60us_PWM_ALIGN            << Measurement_period_60us_UPDOWN_SHIFT))

#define Measurement_period_60us_CTRL_PWM_KILL_EVENT                                                            \
             ((uint32)(Measurement_period_60us_PWM_KILL_EVENT      << Measurement_period_60us_PWM_SYNC_KILL_SHIFT))

#define Measurement_period_60us_CTRL_PWM_DEAD_TIME_CYCLE                                                       \
            ((uint32)(Measurement_period_60us_PWM_DEAD_TIME_CYCLE  << Measurement_period_60us_PRESCALER_SHIFT))

#define Measurement_period_60us_CTRL_PWM_PRESCALER                                                             \
            ((uint32)(Measurement_period_60us_PWM_PRESCALER        << Measurement_period_60us_PRESCALER_SHIFT))

#define Measurement_period_60us_CTRL_TIMER_BASE_CONFIG                                                         \
        (((uint32)(Measurement_period_60us_TC_PRESCALER            << Measurement_period_60us_PRESCALER_SHIFT))       |\
         ((uint32)(Measurement_period_60us_TC_COUNTER_MODE         << Measurement_period_60us_UPDOWN_SHIFT))          |\
         ((uint32)(Measurement_period_60us_TC_RUN_MODE             << Measurement_period_60us_ONESHOT_SHIFT))         |\
         ((uint32)(Measurement_period_60us_TC_COMP_CAP_MODE        << Measurement_period_60us_MODE_SHIFT)))
        
#define Measurement_period_60us_QUAD_SIGNALS_MODES                                                             \
        (((uint32)(Measurement_period_60us_QUAD_PHIA_SIGNAL_MODE   << Measurement_period_60us_COUNT_SHIFT))           |\
         ((uint32)(Measurement_period_60us_QUAD_INDEX_SIGNAL_MODE  << Measurement_period_60us_RELOAD_SHIFT))          |\
         ((uint32)(Measurement_period_60us_QUAD_STOP_SIGNAL_MODE   << Measurement_period_60us_STOP_SHIFT))            |\
         ((uint32)(Measurement_period_60us_QUAD_PHIB_SIGNAL_MODE   << Measurement_period_60us_START_SHIFT)))

#define Measurement_period_60us_PWM_SIGNALS_MODES                                                              \
        (((uint32)(Measurement_period_60us_PWM_SWITCH_SIGNAL_MODE  << Measurement_period_60us_CAPTURE_SHIFT))         |\
         ((uint32)(Measurement_period_60us_PWM_COUNT_SIGNAL_MODE   << Measurement_period_60us_COUNT_SHIFT))           |\
         ((uint32)(Measurement_period_60us_PWM_RELOAD_SIGNAL_MODE  << Measurement_period_60us_RELOAD_SHIFT))          |\
         ((uint32)(Measurement_period_60us_PWM_STOP_SIGNAL_MODE    << Measurement_period_60us_STOP_SHIFT))            |\
         ((uint32)(Measurement_period_60us_PWM_START_SIGNAL_MODE   << Measurement_period_60us_START_SHIFT)))

#define Measurement_period_60us_TIMER_SIGNALS_MODES                                                            \
        (((uint32)(Measurement_period_60us_TC_CAPTURE_SIGNAL_MODE  << Measurement_period_60us_CAPTURE_SHIFT))         |\
         ((uint32)(Measurement_period_60us_TC_COUNT_SIGNAL_MODE    << Measurement_period_60us_COUNT_SHIFT))           |\
         ((uint32)(Measurement_period_60us_TC_RELOAD_SIGNAL_MODE   << Measurement_period_60us_RELOAD_SHIFT))          |\
         ((uint32)(Measurement_period_60us_TC_STOP_SIGNAL_MODE     << Measurement_period_60us_STOP_SHIFT))            |\
         ((uint32)(Measurement_period_60us_TC_START_SIGNAL_MODE    << Measurement_period_60us_START_SHIFT)))
        
#define Measurement_period_60us_TIMER_UPDOWN_CNT_USED                                                          \
                ((Measurement_period_60us__COUNT_UPDOWN0 == Measurement_period_60us_TC_COUNTER_MODE)                  ||\
                 (Measurement_period_60us__COUNT_UPDOWN1 == Measurement_period_60us_TC_COUNTER_MODE))

#define Measurement_period_60us_PWM_UPDOWN_CNT_USED                                                            \
                ((Measurement_period_60us__CENTER == Measurement_period_60us_PWM_ALIGN)                               ||\
                 (Measurement_period_60us__ASYMMETRIC == Measurement_period_60us_PWM_ALIGN))               
        
#define Measurement_period_60us_PWM_PR_INIT_VALUE              (1u)
#define Measurement_period_60us_QUAD_PERIOD_INIT_VALUE         (0x8000u)



#endif /* End CY_TCPWM_Measurement_period_60us_H */

/* [] END OF FILE */
