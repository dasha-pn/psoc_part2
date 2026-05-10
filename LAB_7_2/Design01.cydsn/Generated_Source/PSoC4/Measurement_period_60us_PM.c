/*******************************************************************************
* File Name: Measurement_period_60us_PM.c
* Version 2.10
*
* Description:
*  This file contains the setup, control, and status commands to support
*  the component operations in the low power mode.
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

#include "Measurement_period_60us.h"

static Measurement_period_60us_BACKUP_STRUCT Measurement_period_60us_backup;


/*******************************************************************************
* Function Name: Measurement_period_60us_SaveConfig
********************************************************************************
*
* Summary:
*  All configuration registers are retention. Nothing to save here.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_period_60us_SaveConfig(void)
{

}


/*******************************************************************************
* Function Name: Measurement_period_60us_Sleep
********************************************************************************
*
* Summary:
*  Stops the component operation and saves the user configuration.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_period_60us_Sleep(void)
{
    if(0u != (Measurement_period_60us_BLOCK_CONTROL_REG & Measurement_period_60us_MASK))
    {
        Measurement_period_60us_backup.enableState = 1u;
    }
    else
    {
        Measurement_period_60us_backup.enableState = 0u;
    }

    Measurement_period_60us_Stop();
    Measurement_period_60us_SaveConfig();
}


/*******************************************************************************
* Function Name: Measurement_period_60us_RestoreConfig
********************************************************************************
*
* Summary:
*  All configuration registers are retention. Nothing to restore here.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_period_60us_RestoreConfig(void)
{

}


/*******************************************************************************
* Function Name: Measurement_period_60us_Wakeup
********************************************************************************
*
* Summary:
*  Restores the user configuration and restores the enable state.
*
* Parameters:
*  None
*
* Return:
*  None
*
*******************************************************************************/
void Measurement_period_60us_Wakeup(void)
{
    Measurement_period_60us_RestoreConfig();

    if(0u != Measurement_period_60us_backup.enableState)
    {
        Measurement_period_60us_Enable();
    }
}


/* [] END OF FILE */
