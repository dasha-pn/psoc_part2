/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/
#include <project.h>
#include <stdio.h>

volatile uint32_t echo_start = 0;
volatile uint32_t echo_end = 0;
volatile uint8_t edge_count = 0;
volatile uint8_t measure_done = 0;

CY_ISR(TCPWM_ISR_Handler)
{
    uint32_t intr = TCPWM_GetInterruptSource();
    
    if (intr & TCPWM_INTR_MASK_CC_MATCH)
    {
        uint32_t cap = TCPWM_ReadCapture();
        
        if (edge_count == 0)
        {
            //перший фронт (rising)
            echo_start = cap;
            edge_count = 1;
        }
        else if (edge_count == 1)
        {
            //другий фронт (falling)
            echo_end = cap;
            edge_count = 0;
            measure_done = 1;
        }
        
        TCPWM_ClearInterrupt(TCPWM_INTR_MASK_CC_MATCH);
    }
}

void uart_send_string(const char *str)
{
    while (*str != '\0')
    {
        UART_UartPutChar((uint32)*str);
        str++;
    }
}

void trigger_pulse(void)
{
    Pin_TRIG_Write(1u);
    CyDelayUs(10);
    Pin_TRIG_Write(0u);
}

int main(void)
{
    CyGlobalIntEnable;

    UART_Start();
    TCPWM_Start();
    
    TCPWM_SetInterruptMode(TCPWM_INTR_MASK_CC_MATCH);
    isr_timer_StartEx(TCPWM_ISR_Handler);
    
    Pin_TRIG_Write(0u);
    Pin_LED_Write(0u);
    
    char buffer[64];
    
    for(;;)
    {
        measure_done = 0;
        edge_count = 0;

        TCPWM_ClearInterrupt(TCPWM_INTR_MASK_CC_MATCH);
        
        trigger_pulse();
        
        uint16_t timeout = 6000;
        while (!measure_done && timeout > 0)
        {
            CyDelayUs(10);
            timeout--;
        }
        
        if (!measure_done)
        {
            uart_send_string("No echo\r\n");
            Pin_LED_Write(0u);
        }
        else
        {
            uint32_t pulse_duration;
            
            if (echo_end >= echo_start)
            {
                pulse_duration = echo_end - echo_start;
            }
            else
            {
                uint32_t period = TCPWM_ReadPeriod();
                pulse_duration = (period - echo_start) + echo_end + 1;
            }
            /* швидкість звуку ~340 м/с = 0.034 см/мкс
             * відстань = (час * 0.034) / 2
             * спрощена формула: час / 58 */
            uint32_t distance_cm = pulse_duration / 58u;
            
            if (distance_cm < 1|| distance_cm > 400)
            {
                sprintf(buffer, "Out of range: %lu cm\r\n", 
                        (unsigned long)distance_cm);
                uart_send_string(buffer);
                Pin_LED_Write(0u);
            }
            else
            {
                sprintf(buffer, "Distance: %lu cm\r\n", 
                        (unsigned long)distance_cm);
                uart_send_string(buffer);
                
                if (distance_cm > 50u)
                {
                    Pin_LED_Write(1u);
                }
                else
                {
                    Pin_LED_Write(0u);
                }
            }
        }
        CyDelay(250);
    }
}

/* [] END OF FILE */
