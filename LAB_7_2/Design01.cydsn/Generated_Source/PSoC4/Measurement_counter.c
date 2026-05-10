/*******************************************************************************
* File Name: Measurement_counter.c
* Version 2.10
*
* Description:
*  This file provides the source code to the API for the Measurement_counter
*  component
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

#include "Measurement_counter.h"

uint8 Measurement_counter_initVar = 0u;


/*******************************************************************************
* Function Name: Measurement_counter_Init
********************************************************************************
*
* Summary:
*  Initialize/Restore default Measurement_counter configuration.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_Init(void)
{

    /* Set values from customizer to CTRL */
    #if (Measurement_counter__QUAD == Measurement_counter_CONFIG)
        Measurement_counter_CONTROL_REG = Measurement_counter_CTRL_QUAD_BASE_CONFIG;
        
        /* Set values from customizer to CTRL1 */
        Measurement_counter_TRIG_CONTROL1_REG  = Measurement_counter_QUAD_SIGNALS_MODES;

        /* Set values from customizer to INTR */
        Measurement_counter_SetInterruptMode(Measurement_counter_QUAD_INTERRUPT_MASK);
        
         /* Set other values */
        Measurement_counter_SetCounterMode(Measurement_counter_COUNT_DOWN);
        Measurement_counter_WritePeriod(Measurement_counter_QUAD_PERIOD_INIT_VALUE);
        Measurement_counter_WriteCounter(Measurement_counter_QUAD_PERIOD_INIT_VALUE);
    #endif  /* (Measurement_counter__QUAD == Measurement_counter_CONFIG) */

    #if (Measurement_counter__TIMER == Measurement_counter_CONFIG)
        Measurement_counter_CONTROL_REG = Measurement_counter_CTRL_TIMER_BASE_CONFIG;
        
        /* Set values from customizer to CTRL1 */
        Measurement_counter_TRIG_CONTROL1_REG  = Measurement_counter_TIMER_SIGNALS_MODES;
    
        /* Set values from customizer to INTR */
        Measurement_counter_SetInterruptMode(Measurement_counter_TC_INTERRUPT_MASK);
        
        /* Set other values from customizer */
        Measurement_counter_WritePeriod(Measurement_counter_TC_PERIOD_VALUE );

        #if (Measurement_counter__COMPARE == Measurement_counter_TC_COMP_CAP_MODE)
            Measurement_counter_WriteCompare(Measurement_counter_TC_COMPARE_VALUE);

            #if (1u == Measurement_counter_TC_COMPARE_SWAP)
                Measurement_counter_SetCompareSwap(1u);
                Measurement_counter_WriteCompareBuf(Measurement_counter_TC_COMPARE_BUF_VALUE);
            #endif  /* (1u == Measurement_counter_TC_COMPARE_SWAP) */
        #endif  /* (Measurement_counter__COMPARE == Measurement_counter_TC_COMP_CAP_MODE) */

        /* Initialize counter value */
        #if (Measurement_counter_CY_TCPWM_V2 && Measurement_counter_TIMER_UPDOWN_CNT_USED && !Measurement_counter_CY_TCPWM_4000)
            Measurement_counter_WriteCounter(1u);
        #elif(Measurement_counter__COUNT_DOWN == Measurement_counter_TC_COUNTER_MODE)
            Measurement_counter_WriteCounter(Measurement_counter_TC_PERIOD_VALUE);
        #else
            Measurement_counter_WriteCounter(0u);
        #endif /* (Measurement_counter_CY_TCPWM_V2 && Measurement_counter_TIMER_UPDOWN_CNT_USED && !Measurement_counter_CY_TCPWM_4000) */
    #endif  /* (Measurement_counter__TIMER == Measurement_counter_CONFIG) */

    #if (Measurement_counter__PWM_SEL == Measurement_counter_CONFIG)
        Measurement_counter_CONTROL_REG = Measurement_counter_CTRL_PWM_BASE_CONFIG;

        #if (Measurement_counter__PWM_PR == Measurement_counter_PWM_MODE)
            Measurement_counter_CONTROL_REG |= Measurement_counter_CTRL_PWM_RUN_MODE;
            Measurement_counter_WriteCounter(Measurement_counter_PWM_PR_INIT_VALUE);
        #else
            Measurement_counter_CONTROL_REG |= Measurement_counter_CTRL_PWM_ALIGN | Measurement_counter_CTRL_PWM_KILL_EVENT;
            
            /* Initialize counter value */
            #if (Measurement_counter_CY_TCPWM_V2 && Measurement_counter_PWM_UPDOWN_CNT_USED && !Measurement_counter_CY_TCPWM_4000)
                Measurement_counter_WriteCounter(1u);
            #elif (Measurement_counter__RIGHT == Measurement_counter_PWM_ALIGN)
                Measurement_counter_WriteCounter(Measurement_counter_PWM_PERIOD_VALUE);
            #else 
                Measurement_counter_WriteCounter(0u);
            #endif  /* (Measurement_counter_CY_TCPWM_V2 && Measurement_counter_PWM_UPDOWN_CNT_USED && !Measurement_counter_CY_TCPWM_4000) */
        #endif  /* (Measurement_counter__PWM_PR == Measurement_counter_PWM_MODE) */

        #if (Measurement_counter__PWM_DT == Measurement_counter_PWM_MODE)
            Measurement_counter_CONTROL_REG |= Measurement_counter_CTRL_PWM_DEAD_TIME_CYCLE;
        #endif  /* (Measurement_counter__PWM_DT == Measurement_counter_PWM_MODE) */

        #if (Measurement_counter__PWM == Measurement_counter_PWM_MODE)
            Measurement_counter_CONTROL_REG |= Measurement_counter_CTRL_PWM_PRESCALER;
        #endif  /* (Measurement_counter__PWM == Measurement_counter_PWM_MODE) */

        /* Set values from customizer to CTRL1 */
        Measurement_counter_TRIG_CONTROL1_REG  = Measurement_counter_PWM_SIGNALS_MODES;
    
        /* Set values from customizer to INTR */
        Measurement_counter_SetInterruptMode(Measurement_counter_PWM_INTERRUPT_MASK);

        /* Set values from customizer to CTRL2 */
        #if (Measurement_counter__PWM_PR == Measurement_counter_PWM_MODE)
            Measurement_counter_TRIG_CONTROL2_REG =
                    (Measurement_counter_CC_MATCH_NO_CHANGE    |
                    Measurement_counter_OVERLOW_NO_CHANGE      |
                    Measurement_counter_UNDERFLOW_NO_CHANGE);
        #else
            #if (Measurement_counter__LEFT == Measurement_counter_PWM_ALIGN)
                Measurement_counter_TRIG_CONTROL2_REG = Measurement_counter_PWM_MODE_LEFT;
            #endif  /* ( Measurement_counter_PWM_LEFT == Measurement_counter_PWM_ALIGN) */

            #if (Measurement_counter__RIGHT == Measurement_counter_PWM_ALIGN)
                Measurement_counter_TRIG_CONTROL2_REG = Measurement_counter_PWM_MODE_RIGHT;
            #endif  /* ( Measurement_counter_PWM_RIGHT == Measurement_counter_PWM_ALIGN) */

            #if (Measurement_counter__CENTER == Measurement_counter_PWM_ALIGN)
                Measurement_counter_TRIG_CONTROL2_REG = Measurement_counter_PWM_MODE_CENTER;
            #endif  /* ( Measurement_counter_PWM_CENTER == Measurement_counter_PWM_ALIGN) */

            #if (Measurement_counter__ASYMMETRIC == Measurement_counter_PWM_ALIGN)
                Measurement_counter_TRIG_CONTROL2_REG = Measurement_counter_PWM_MODE_ASYM;
            #endif  /* (Measurement_counter__ASYMMETRIC == Measurement_counter_PWM_ALIGN) */
        #endif  /* (Measurement_counter__PWM_PR == Measurement_counter_PWM_MODE) */

        /* Set other values from customizer */
        Measurement_counter_WritePeriod(Measurement_counter_PWM_PERIOD_VALUE );
        Measurement_counter_WriteCompare(Measurement_counter_PWM_COMPARE_VALUE);

        #if (1u == Measurement_counter_PWM_COMPARE_SWAP)
            Measurement_counter_SetCompareSwap(1u);
            Measurement_counter_WriteCompareBuf(Measurement_counter_PWM_COMPARE_BUF_VALUE);
        #endif  /* (1u == Measurement_counter_PWM_COMPARE_SWAP) */

        #if (1u == Measurement_counter_PWM_PERIOD_SWAP)
            Measurement_counter_SetPeriodSwap(1u);
            Measurement_counter_WritePeriodBuf(Measurement_counter_PWM_PERIOD_BUF_VALUE);
        #endif  /* (1u == Measurement_counter_PWM_PERIOD_SWAP) */
    #endif  /* (Measurement_counter__PWM_SEL == Measurement_counter_CONFIG) */
    
}


/*******************************************************************************
* Function Name: Measurement_counter_Enable
********************************************************************************
*
* Summary:
*  Enables the Measurement_counter.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_Enable(void)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();
    Measurement_counter_BLOCK_CONTROL_REG |= Measurement_counter_MASK;
    CyExitCriticalSection(enableInterrupts);

    /* Start Timer or PWM if start input is absent */
    #if (Measurement_counter__PWM_SEL == Measurement_counter_CONFIG)
        #if (0u == Measurement_counter_PWM_START_SIGNAL_PRESENT)
            Measurement_counter_TriggerCommand(Measurement_counter_MASK, Measurement_counter_CMD_START);
        #endif /* (0u == Measurement_counter_PWM_START_SIGNAL_PRESENT) */
    #endif /* (Measurement_counter__PWM_SEL == Measurement_counter_CONFIG) */

    #if (Measurement_counter__TIMER == Measurement_counter_CONFIG)
        #if (0u == Measurement_counter_TC_START_SIGNAL_PRESENT)
            Measurement_counter_TriggerCommand(Measurement_counter_MASK, Measurement_counter_CMD_START);
        #endif /* (0u == Measurement_counter_TC_START_SIGNAL_PRESENT) */
    #endif /* (Measurement_counter__TIMER == Measurement_counter_CONFIG) */
    
    #if (Measurement_counter__QUAD == Measurement_counter_CONFIG)
        #if (0u != Measurement_counter_QUAD_AUTO_START)
            Measurement_counter_TriggerCommand(Measurement_counter_MASK, Measurement_counter_CMD_RELOAD);
        #endif /* (0u != Measurement_counter_QUAD_AUTO_START) */
    #endif  /* (Measurement_counter__QUAD == Measurement_counter_CONFIG) */
}


/*******************************************************************************
* Function Name: Measurement_counter_Start
********************************************************************************
*
* Summary:
*  Initializes the Measurement_counter with default customizer
*  values when called the first time and enables the Measurement_counter.
*  For subsequent calls the configuration is left unchanged and the component is
*  just enabled.
*
* Parameters:
*  None
*
* Return:
*  None
*
* Global variables:
*  Measurement_counter_initVar: global variable is used to indicate initial
*  configuration of this component.  The variable is initialized to zero and set
*  to 1 the first time Measurement_counter_Start() is called. This allows
*  enabling/disabling a component without re-initialization in all subsequent
*  calls to the Measurement_counter_Start() routine.
*
*******************************************************************************/
void Measurement_counter_Start(void)
{
    if (0u == Measurement_counter_initVar)
    {
        Measurement_counter_Init();
        Measurement_counter_initVar = 1u;
    }

    Measurement_counter_Enable();
}


/*******************************************************************************
* Function Name: Measurement_counter_Stop
********************************************************************************
*
* Summary:
*  Disables the Measurement_counter.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_Stop(void)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_BLOCK_CONTROL_REG &= (uint32)~Measurement_counter_MASK;

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetMode
********************************************************************************
*
* Summary:
*  Sets the operation mode of the Measurement_counter. This function is used when
*  configured as a generic Measurement_counter and the actual mode of operation is
*  set at runtime. The mode must be set while the component is disabled.
*
* Parameters:
*  mode: Mode for the Measurement_counter to operate in
*   Values:
*   - Measurement_counter_MODE_TIMER_COMPARE - Timer / Counter with
*                                                 compare capability
*         - Measurement_counter_MODE_TIMER_CAPTURE - Timer / Counter with
*                                                 capture capability
*         - Measurement_counter_MODE_QUAD - Quadrature decoder
*         - Measurement_counter_MODE_PWM - PWM
*         - Measurement_counter_MODE_PWM_DT - PWM with dead time
*         - Measurement_counter_MODE_PWM_PR - PWM with pseudo random capability
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetMode(uint32 mode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_MODE_MASK;
    Measurement_counter_CONTROL_REG |= mode;

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetQDMode
********************************************************************************
*
* Summary:
*  Sets the the Quadrature Decoder to one of the 3 supported modes.
*  Its functionality is only applicable to Quadrature Decoder operation.
*
* Parameters:
*  qdMode: Quadrature Decoder mode
*   Values:
*         - Measurement_counter_MODE_X1 - Counts on phi 1 rising
*         - Measurement_counter_MODE_X2 - Counts on both edges of phi1 (2x faster)
*         - Measurement_counter_MODE_X4 - Counts on both edges of phi1 and phi2
*                                        (4x faster)
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetQDMode(uint32 qdMode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_QUAD_MODE_MASK;
    Measurement_counter_CONTROL_REG |= qdMode;

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetPrescaler
********************************************************************************
*
* Summary:
*  Sets the prescaler value that is applied to the clock input.  Not applicable
*  to a PWM with the dead time mode or Quadrature Decoder mode.
*
* Parameters:
*  prescaler: Prescaler divider value
*   Values:
*         - Measurement_counter_PRESCALE_DIVBY1    - Divide by 1 (no prescaling)
*         - Measurement_counter_PRESCALE_DIVBY2    - Divide by 2
*         - Measurement_counter_PRESCALE_DIVBY4    - Divide by 4
*         - Measurement_counter_PRESCALE_DIVBY8    - Divide by 8
*         - Measurement_counter_PRESCALE_DIVBY16   - Divide by 16
*         - Measurement_counter_PRESCALE_DIVBY32   - Divide by 32
*         - Measurement_counter_PRESCALE_DIVBY64   - Divide by 64
*         - Measurement_counter_PRESCALE_DIVBY128  - Divide by 128
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetPrescaler(uint32 prescaler)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_PRESCALER_MASK;
    Measurement_counter_CONTROL_REG |= prescaler;

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetOneShot
********************************************************************************
*
* Summary:
*  Writes the register that controls whether the Measurement_counter runs
*  continuously or stops when terminal count is reached.  By default the
*  Measurement_counter operates in the continuous mode.
*
* Parameters:
*  oneShotEnable
*   Values:
*     - 0 - Continuous
*     - 1 - Enable One Shot
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetOneShot(uint32 oneShotEnable)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_ONESHOT_MASK;
    Measurement_counter_CONTROL_REG |= ((uint32)((oneShotEnable & Measurement_counter_1BIT_MASK) <<
                                                               Measurement_counter_ONESHOT_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetPWMMode
********************************************************************************
*
* Summary:
*  Writes the control register that determines what mode of operation the PWM
*  output lines are driven in.  There is a setting for what to do on a
*  comparison match (CC_MATCH), on an overflow (OVERFLOW) and on an underflow
*  (UNDERFLOW).  The value for each of the three must be ORed together to form
*  the mode.
*
* Parameters:
*  modeMask: A combination of three mode settings.  Mask must include a value
*  for each of the three or use one of the preconfigured PWM settings.
*   Values:
*     - CC_MATCH_SET        - Set on comparison match
*     - CC_MATCH_CLEAR      - Clear on comparison match
*     - CC_MATCH_INVERT     - Invert on comparison match
*     - CC_MATCH_NO_CHANGE  - No change on comparison match
*     - OVERLOW_SET         - Set on overflow
*     - OVERLOW_CLEAR       - Clear on  overflow
*     - OVERLOW_INVERT      - Invert on overflow
*     - OVERLOW_NO_CHANGE   - No change on overflow
*     - UNDERFLOW_SET       - Set on underflow
*     - UNDERFLOW_CLEAR     - Clear on underflow
*     - UNDERFLOW_INVERT    - Invert on underflow
*     - UNDERFLOW_NO_CHANGE - No change on underflow
*     - PWM_MODE_LEFT       - Setting for left aligned PWM.  Should be combined
*                             with up counting mode
*     - PWM_MODE_RIGHT      - Setting for right aligned PWM.  Should be combined
*                             with down counting mode
*     - PWM_MODE_CENTER     - Setting for center aligned PWM.  Should be
*                             combined with up/down 0 mode
*     - PWM_MODE_ASYM       - Setting for asymmetric PWM.  Should be combined
*                             with up/down 1 mode
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetPWMMode(uint32 modeMask)
{
    Measurement_counter_TRIG_CONTROL2_REG = (modeMask & Measurement_counter_6BIT_MASK);
}



/*******************************************************************************
* Function Name: Measurement_counter_SetPWMSyncKill
********************************************************************************
*
* Summary:
*  Writes the register that controls whether the PWM kill signal (stop input)
*  causes asynchronous or synchronous kill operation.  By default the kill
*  operation is asynchronous.  This functionality is only applicable to the PWM
*  and PWM with dead time modes.
*
*  For Synchronous mode the kill signal disables both the line and line_n
*  signals until the next terminal count.
*
*  For Asynchronous mode the kill signal disables both the line and line_n
*  signals when the kill signal is present.  This mode should only be used
*  when the kill signal (stop input) is configured in the pass through mode
*  (Level sensitive signal).

*
* Parameters:
*  syncKillEnable
*   Values:
*     - 0 - Asynchronous
*     - 1 - Synchronous
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetPWMSyncKill(uint32 syncKillEnable)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_PWM_SYNC_KILL_MASK;
    Measurement_counter_CONTROL_REG |= ((uint32)((syncKillEnable & Measurement_counter_1BIT_MASK)  <<
                                               Measurement_counter_PWM_SYNC_KILL_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetPWMStopOnKill
********************************************************************************
*
* Summary:
*  Writes the register that controls whether the PWM kill signal (stop input)
*  causes the PWM counter to stop.  By default the kill operation does not stop
*  the counter.  This functionality is only applicable to the three PWM modes.
*
*
* Parameters:
*  stopOnKillEnable
*   Values:
*     - 0 - Don't stop
*     - 1 - Stop
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetPWMStopOnKill(uint32 stopOnKillEnable)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_PWM_STOP_KILL_MASK;
    Measurement_counter_CONTROL_REG |= ((uint32)((stopOnKillEnable & Measurement_counter_1BIT_MASK)  <<
                                                         Measurement_counter_PWM_STOP_KILL_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetPWMDeadTime
********************************************************************************
*
* Summary:
*  Writes the dead time control value.  This value delays the rising edge of
*  both the line and line_n signals the designated number of cycles resulting
*  in both signals being inactive for that many cycles.  This functionality is
*  only applicable to the PWM in the dead time mode.

*
* Parameters:
*  Dead time to insert
*   Values: 0 to 255
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetPWMDeadTime(uint32 deadTime)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_PRESCALER_MASK;
    Measurement_counter_CONTROL_REG |= ((uint32)((deadTime & Measurement_counter_8BIT_MASK) <<
                                                          Measurement_counter_PRESCALER_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetPWMInvert
********************************************************************************
*
* Summary:
*  Writes the bits that control whether the line and line_n outputs are
*  inverted from their normal output values.  This functionality is only
*  applicable to the three PWM modes.
*
* Parameters:
*  mask: Mask of outputs to invert.
*   Values:
*         - Measurement_counter_INVERT_LINE   - Inverts the line output
*         - Measurement_counter_INVERT_LINE_N - Inverts the line_n output
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetPWMInvert(uint32 mask)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_INV_OUT_MASK;
    Measurement_counter_CONTROL_REG |= mask;

    CyExitCriticalSection(enableInterrupts);
}



/*******************************************************************************
* Function Name: Measurement_counter_WriteCounter
********************************************************************************
*
* Summary:
*  Writes a new 16bit counter value directly into the counter register, thus
*  setting the counter (not the period) to the value written. It is not
*  advised to write to this field when the counter is running.
*
* Parameters:
*  count: value to write
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_WriteCounter(uint32 count)
{
    Measurement_counter_COUNTER_REG = (count & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadCounter
********************************************************************************
*
* Summary:
*  Reads the current counter value.
*
* Parameters:
*  None
*
* Return:
*  Current counter value
*
*******************************************************************************/
uint32 Measurement_counter_ReadCounter(void)
{
    return (Measurement_counter_COUNTER_REG & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetCounterMode
********************************************************************************
*
* Summary:
*  Sets the counter mode.  Applicable to all modes except Quadrature Decoder
*  and the PWM with a pseudo random output.
*
* Parameters:
*  counterMode: Enumerated counter type values
*   Values:
*     - Measurement_counter_COUNT_UP       - Counts up
*     - Measurement_counter_COUNT_DOWN     - Counts down
*     - Measurement_counter_COUNT_UPDOWN0  - Counts up and down. Terminal count
*                                         generated when counter reaches 0
*     - Measurement_counter_COUNT_UPDOWN1  - Counts up and down. Terminal count
*                                         generated both when counter reaches 0
*                                         and period
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetCounterMode(uint32 counterMode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_UPDOWN_MASK;
    Measurement_counter_CONTROL_REG |= counterMode;

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_WritePeriod
********************************************************************************
*
* Summary:
*  Writes the 16 bit period register with the new period value.
*  To cause the counter to count for N cycles this register should be written
*  with N-1 (counts from 0 to period inclusive).
*
* Parameters:
*  period: Period value
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_WritePeriod(uint32 period)
{
    Measurement_counter_PERIOD_REG = (period & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadPeriod
********************************************************************************
*
* Summary:
*  Reads the 16 bit period register.
*
* Parameters:
*  None
*
* Return:
*  Period value
*
*******************************************************************************/
uint32 Measurement_counter_ReadPeriod(void)
{
    return (Measurement_counter_PERIOD_REG & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetCompareSwap
********************************************************************************
*
* Summary:
*  Writes the register that controls whether the compare registers are
*  swapped. When enabled in the Timer/Counter mode(without capture) the swap
*  occurs at a TC event. In the PWM mode the swap occurs at the next TC event
*  following a hardware switch event.
*
* Parameters:
*  swapEnable
*   Values:
*     - 0 - Disable swap
*     - 1 - Enable swap
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetCompareSwap(uint32 swapEnable)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_RELOAD_CC_MASK;
    Measurement_counter_CONTROL_REG |= (swapEnable & Measurement_counter_1BIT_MASK);

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_WritePeriodBuf
********************************************************************************
*
* Summary:
*  Writes the 16 bit period buf register with the new period value.
*
* Parameters:
*  periodBuf: Period value
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_WritePeriodBuf(uint32 periodBuf)
{
    Measurement_counter_PERIOD_BUF_REG = (periodBuf & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadPeriodBuf
********************************************************************************
*
* Summary:
*  Reads the 16 bit period buf register.
*
* Parameters:
*  None
*
* Return:
*  Period value
*
*******************************************************************************/
uint32 Measurement_counter_ReadPeriodBuf(void)
{
    return (Measurement_counter_PERIOD_BUF_REG & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetPeriodSwap
********************************************************************************
*
* Summary:
*  Writes the register that controls whether the period registers are
*  swapped. When enabled in Timer/Counter mode the swap occurs at a TC event.
*  In the PWM mode the swap occurs at the next TC event following a hardware
*  switch event.
*
* Parameters:
*  swapEnable
*   Values:
*     - 0 - Disable swap
*     - 1 - Enable swap
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetPeriodSwap(uint32 swapEnable)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_CONTROL_REG &= (uint32)~Measurement_counter_RELOAD_PERIOD_MASK;
    Measurement_counter_CONTROL_REG |= ((uint32)((swapEnable & Measurement_counter_1BIT_MASK) <<
                                                            Measurement_counter_RELOAD_PERIOD_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_WriteCompare
********************************************************************************
*
* Summary:
*  Writes the 16 bit compare register with the new compare value. Not
*  applicable for Timer/Counter with Capture or in Quadrature Decoder modes.
*
* Parameters:
*  compare: Compare value
*
* Return:
*  None
*
* Note:
*  It is not recommended to use the value equal to "0" or equal to 
*  "period value" in Center or Asymmetric align PWM modes on the 
*  PSoC 4100/PSoC 4200 devices.
*  PSoC 4000 devices write the 16 bit compare register with the decremented 
*  compare value in the Up counting mode (except 0x0u), and the incremented 
*  compare value in the Down counting mode (except 0xFFFFu).
*
*******************************************************************************/
void Measurement_counter_WriteCompare(uint32 compare)
{
    #if (Measurement_counter_CY_TCPWM_4000)
        uint32 currentMode;
    #endif /* (Measurement_counter_CY_TCPWM_4000) */

    #if (Measurement_counter_CY_TCPWM_4000)
        currentMode = ((Measurement_counter_CONTROL_REG & Measurement_counter_UPDOWN_MASK) >> Measurement_counter_UPDOWN_SHIFT);

        if (((uint32)Measurement_counter__COUNT_DOWN == currentMode) && (0xFFFFu != compare))
        {
            compare++;
        }
        else if (((uint32)Measurement_counter__COUNT_UP == currentMode) && (0u != compare))
        {
            compare--;
        }
        else
        {
        }
        
    
    #endif /* (Measurement_counter_CY_TCPWM_4000) */
    
    Measurement_counter_COMP_CAP_REG = (compare & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadCompare
********************************************************************************
*
* Summary:
*  Reads the compare register. Not applicable for Timer/Counter with Capture
*  or in Quadrature Decoder modes.
*  PSoC 4000 devices read the incremented compare register value in the 
*  Up counting mode (except 0xFFFFu), and the decremented value in the 
*  Down counting mode (except 0x0u).
*
* Parameters:
*  None
*
* Return:
*  Compare value
*
* Note:
*  PSoC 4000 devices read the incremented compare register value in the 
*  Up counting mode (except 0xFFFFu), and the decremented value in the 
*  Down counting mode (except 0x0u).
*
*******************************************************************************/
uint32 Measurement_counter_ReadCompare(void)
{
    #if (Measurement_counter_CY_TCPWM_4000)
        uint32 currentMode;
        uint32 regVal;
    #endif /* (Measurement_counter_CY_TCPWM_4000) */

    #if (Measurement_counter_CY_TCPWM_4000)
        currentMode = ((Measurement_counter_CONTROL_REG & Measurement_counter_UPDOWN_MASK) >> Measurement_counter_UPDOWN_SHIFT);
        
        regVal = Measurement_counter_COMP_CAP_REG;
        
        if (((uint32)Measurement_counter__COUNT_DOWN == currentMode) && (0u != regVal))
        {
            regVal--;
        }
        else if (((uint32)Measurement_counter__COUNT_UP == currentMode) && (0xFFFFu != regVal))
        {
            regVal++;
        }
        else
        {
        }

        return (regVal & Measurement_counter_16BIT_MASK);
    #else
        return (Measurement_counter_COMP_CAP_REG & Measurement_counter_16BIT_MASK);
    #endif /* (Measurement_counter_CY_TCPWM_4000) */
}


/*******************************************************************************
* Function Name: Measurement_counter_WriteCompareBuf
********************************************************************************
*
* Summary:
*  Writes the 16 bit compare buffer register with the new compare value. Not
*  applicable for Timer/Counter with Capture or in Quadrature Decoder modes.
*
* Parameters:
*  compareBuf: Compare value
*
* Return:
*  None
*
* Note:
*  It is not recommended to use the value equal to "0" or equal to 
*  "period value" in Center or Asymmetric align PWM modes on the 
*  PSoC 4100/PSoC 4200 devices.
*  PSoC 4000 devices write the 16 bit compare register with the decremented 
*  compare value in the Up counting mode (except 0x0u), and the incremented 
*  compare value in the Down counting mode (except 0xFFFFu).
*
*******************************************************************************/
void Measurement_counter_WriteCompareBuf(uint32 compareBuf)
{
    #if (Measurement_counter_CY_TCPWM_4000)
        uint32 currentMode;
    #endif /* (Measurement_counter_CY_TCPWM_4000) */

    #if (Measurement_counter_CY_TCPWM_4000)
        currentMode = ((Measurement_counter_CONTROL_REG & Measurement_counter_UPDOWN_MASK) >> Measurement_counter_UPDOWN_SHIFT);

        if (((uint32)Measurement_counter__COUNT_DOWN == currentMode) && (0xFFFFu != compareBuf))
        {
            compareBuf++;
        }
        else if (((uint32)Measurement_counter__COUNT_UP == currentMode) && (0u != compareBuf))
        {
            compareBuf --;
        }
        else
        {
        }
    #endif /* (Measurement_counter_CY_TCPWM_4000) */
    
    Measurement_counter_COMP_CAP_BUF_REG = (compareBuf & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadCompareBuf
********************************************************************************
*
* Summary:
*  Reads the compare buffer register. Not applicable for Timer/Counter with
*  Capture or in Quadrature Decoder modes.
*
* Parameters:
*  None
*
* Return:
*  Compare buffer value
*
* Note:
*  PSoC 4000 devices read the incremented compare register value in the 
*  Up counting mode (except 0xFFFFu), and the decremented value in the 
*  Down counting mode (except 0x0u).
*
*******************************************************************************/
uint32 Measurement_counter_ReadCompareBuf(void)
{
    #if (Measurement_counter_CY_TCPWM_4000)
        uint32 currentMode;
        uint32 regVal;
    #endif /* (Measurement_counter_CY_TCPWM_4000) */

    #if (Measurement_counter_CY_TCPWM_4000)
        currentMode = ((Measurement_counter_CONTROL_REG & Measurement_counter_UPDOWN_MASK) >> Measurement_counter_UPDOWN_SHIFT);

        regVal = Measurement_counter_COMP_CAP_BUF_REG;
        
        if (((uint32)Measurement_counter__COUNT_DOWN == currentMode) && (0u != regVal))
        {
            regVal--;
        }
        else if (((uint32)Measurement_counter__COUNT_UP == currentMode) && (0xFFFFu != regVal))
        {
            regVal++;
        }
        else
        {
        }

        return (regVal & Measurement_counter_16BIT_MASK);
    #else
        return (Measurement_counter_COMP_CAP_BUF_REG & Measurement_counter_16BIT_MASK);
    #endif /* (Measurement_counter_CY_TCPWM_4000) */
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadCapture
********************************************************************************
*
* Summary:
*  Reads the captured counter value. This API is applicable only for
*  Timer/Counter with the capture mode and Quadrature Decoder modes.
*
* Parameters:
*  None
*
* Return:
*  Capture value
*
*******************************************************************************/
uint32 Measurement_counter_ReadCapture(void)
{
    return (Measurement_counter_COMP_CAP_REG & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadCaptureBuf
********************************************************************************
*
* Summary:
*  Reads the capture buffer register. This API is applicable only for
*  Timer/Counter with the capture mode and Quadrature Decoder modes.
*
* Parameters:
*  None
*
* Return:
*  Capture buffer value
*
*******************************************************************************/
uint32 Measurement_counter_ReadCaptureBuf(void)
{
    return (Measurement_counter_COMP_CAP_BUF_REG & Measurement_counter_16BIT_MASK);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetCaptureMode
********************************************************************************
*
* Summary:
*  Sets the capture trigger mode. For PWM mode this is the switch input.
*  This input is not applicable to the Timer/Counter without Capture and
*  Quadrature Decoder modes.
*
* Parameters:
*  triggerMode: Enumerated trigger mode value
*   Values:
*     - Measurement_counter_TRIG_LEVEL     - Level
*     - Measurement_counter_TRIG_RISING    - Rising edge
*     - Measurement_counter_TRIG_FALLING   - Falling edge
*     - Measurement_counter_TRIG_BOTH      - Both rising and falling edge
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetCaptureMode(uint32 triggerMode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_TRIG_CONTROL1_REG &= (uint32)~Measurement_counter_CAPTURE_MASK;
    Measurement_counter_TRIG_CONTROL1_REG |= triggerMode;

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetReloadMode
********************************************************************************
*
* Summary:
*  Sets the reload trigger mode. For Quadrature Decoder mode this is the index
*  input.
*
* Parameters:
*  triggerMode: Enumerated trigger mode value
*   Values:
*     - Measurement_counter_TRIG_LEVEL     - Level
*     - Measurement_counter_TRIG_RISING    - Rising edge
*     - Measurement_counter_TRIG_FALLING   - Falling edge
*     - Measurement_counter_TRIG_BOTH      - Both rising and falling edge
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetReloadMode(uint32 triggerMode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_TRIG_CONTROL1_REG &= (uint32)~Measurement_counter_RELOAD_MASK;
    Measurement_counter_TRIG_CONTROL1_REG |= ((uint32)(triggerMode << Measurement_counter_RELOAD_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetStartMode
********************************************************************************
*
* Summary:
*  Sets the start trigger mode. For Quadrature Decoder mode this is the
*  phiB input.
*
* Parameters:
*  triggerMode: Enumerated trigger mode value
*   Values:
*     - Measurement_counter_TRIG_LEVEL     - Level
*     - Measurement_counter_TRIG_RISING    - Rising edge
*     - Measurement_counter_TRIG_FALLING   - Falling edge
*     - Measurement_counter_TRIG_BOTH      - Both rising and falling edge
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetStartMode(uint32 triggerMode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_TRIG_CONTROL1_REG &= (uint32)~Measurement_counter_START_MASK;
    Measurement_counter_TRIG_CONTROL1_REG |= ((uint32)(triggerMode << Measurement_counter_START_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetStopMode
********************************************************************************
*
* Summary:
*  Sets the stop trigger mode. For PWM mode this is the kill input.
*
* Parameters:
*  triggerMode: Enumerated trigger mode value
*   Values:
*     - Measurement_counter_TRIG_LEVEL     - Level
*     - Measurement_counter_TRIG_RISING    - Rising edge
*     - Measurement_counter_TRIG_FALLING   - Falling edge
*     - Measurement_counter_TRIG_BOTH      - Both rising and falling edge
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetStopMode(uint32 triggerMode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_TRIG_CONTROL1_REG &= (uint32)~Measurement_counter_STOP_MASK;
    Measurement_counter_TRIG_CONTROL1_REG |= ((uint32)(triggerMode << Measurement_counter_STOP_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_SetCountMode
********************************************************************************
*
* Summary:
*  Sets the count trigger mode. For Quadrature Decoder mode this is the phiA
*  input.
*
* Parameters:
*  triggerMode: Enumerated trigger mode value
*   Values:
*     - Measurement_counter_TRIG_LEVEL     - Level
*     - Measurement_counter_TRIG_RISING    - Rising edge
*     - Measurement_counter_TRIG_FALLING   - Falling edge
*     - Measurement_counter_TRIG_BOTH      - Both rising and falling edge
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetCountMode(uint32 triggerMode)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_TRIG_CONTROL1_REG &= (uint32)~Measurement_counter_COUNT_MASK;
    Measurement_counter_TRIG_CONTROL1_REG |= ((uint32)(triggerMode << Measurement_counter_COUNT_SHIFT));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_TriggerCommand
********************************************************************************
*
* Summary:
*  Triggers the designated command to occur on the designated TCPWM instances.
*  The mask can be used to apply this command simultaneously to more than one
*  instance.  This allows multiple TCPWM instances to be synchronized.
*
* Parameters:
*  mask: A combination of mask bits for each instance of the TCPWM that the
*        command should apply to.  This function from one instance can be used
*        to apply the command to any of the instances in the design.
*        The mask value for a specific instance is available with the MASK
*        define.
*  command: Enumerated command values. Capture command only applicable for
*           Timer/Counter with Capture and PWM modes.
*   Values:
*     - Measurement_counter_CMD_CAPTURE    - Trigger Capture/Switch command
*     - Measurement_counter_CMD_RELOAD     - Trigger Reload/Index command
*     - Measurement_counter_CMD_STOP       - Trigger Stop/Kill command
*     - Measurement_counter_CMD_START      - Trigger Start/phiB command
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_TriggerCommand(uint32 mask, uint32 command)
{
    uint8 enableInterrupts;

    enableInterrupts = CyEnterCriticalSection();

    Measurement_counter_COMMAND_REG = ((uint32)(mask << command));

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: Measurement_counter_ReadStatus
********************************************************************************
*
* Summary:
*  Reads the status of the Measurement_counter.
*
* Parameters:
*  None
*
* Return:
*  Status
*   Values:
*     - Measurement_counter_STATUS_DOWN    - Set if counting down
*     - Measurement_counter_STATUS_RUNNING - Set if counter is running
*
*******************************************************************************/
uint32 Measurement_counter_ReadStatus(void)
{
    return ((Measurement_counter_STATUS_REG >> Measurement_counter_RUNNING_STATUS_SHIFT) |
            (Measurement_counter_STATUS_REG & Measurement_counter_STATUS_DOWN));
}


/*******************************************************************************
* Function Name: Measurement_counter_SetInterruptMode
********************************************************************************
*
* Summary:
*  Sets the interrupt mask to control which interrupt
*  requests generate the interrupt signal.
*
* Parameters:
*   interruptMask: Mask of bits to be enabled
*   Values:
*     - Measurement_counter_INTR_MASK_TC       - Terminal count mask
*     - Measurement_counter_INTR_MASK_CC_MATCH - Compare count / capture mask
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetInterruptMode(uint32 interruptMask)
{
    Measurement_counter_INTERRUPT_MASK_REG =  interruptMask;
}


/*******************************************************************************
* Function Name: Measurement_counter_GetInterruptSourceMasked
********************************************************************************
*
* Summary:
*  Gets the interrupt requests masked by the interrupt mask.
*
* Parameters:
*   None
*
* Return:
*  Masked interrupt source
*   Values:
*     - Measurement_counter_INTR_MASK_TC       - Terminal count mask
*     - Measurement_counter_INTR_MASK_CC_MATCH - Compare count / capture mask
*
*******************************************************************************/
uint32 Measurement_counter_GetInterruptSourceMasked(void)
{
    return (Measurement_counter_INTERRUPT_MASKED_REG);
}


/*******************************************************************************
* Function Name: Measurement_counter_GetInterruptSource
********************************************************************************
*
* Summary:
*  Gets the interrupt requests (without masking).
*
* Parameters:
*  None
*
* Return:
*  Interrupt request value
*   Values:
*     - Measurement_counter_INTR_MASK_TC       - Terminal count mask
*     - Measurement_counter_INTR_MASK_CC_MATCH - Compare count / capture mask
*
*******************************************************************************/
uint32 Measurement_counter_GetInterruptSource(void)
{
    return (Measurement_counter_INTERRUPT_REQ_REG);
}


/*******************************************************************************
* Function Name: Measurement_counter_ClearInterrupt
********************************************************************************
*
* Summary:
*  Clears the interrupt request.
*
* Parameters:
*   interruptMask: Mask of interrupts to clear
*   Values:
*     - Measurement_counter_INTR_MASK_TC       - Terminal count mask
*     - Measurement_counter_INTR_MASK_CC_MATCH - Compare count / capture mask
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_ClearInterrupt(uint32 interruptMask)
{
    Measurement_counter_INTERRUPT_REQ_REG = interruptMask;
}


/*******************************************************************************
* Function Name: Measurement_counter_SetInterrupt
********************************************************************************
*
* Summary:
*  Sets a software interrupt request.
*
* Parameters:
*   interruptMask: Mask of interrupts to set
*   Values:
*     - Measurement_counter_INTR_MASK_TC       - Terminal count mask
*     - Measurement_counter_INTR_MASK_CC_MATCH - Compare count / capture mask
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_counter_SetInterrupt(uint32 interruptMask)
{
    Measurement_counter_INTERRUPT_SET_REG = interruptMask;
}


/* [] END OF FILE */
