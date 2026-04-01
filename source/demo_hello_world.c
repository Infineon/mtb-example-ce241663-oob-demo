/******************************************************************************
 * File Name:   demo_helloworld.c
 *
 * Description: This is the source code for the XMC5000 Out of Box
 * Helloworld demo Example for ModusToolbox.
 *
 * Related Document: See README.md
 *
 *
*******************************************************************************
 * (c) 2025, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 * This software, associated documentation and materials ("Software") is
 * owned by Infineon Technologies AG or one of its affiliates ("Infineon")
 * and is protected by and subject to worldwide patent protection, worldwide
 * copyright laws, and international treaty provisions. Therefore, you may use
 * this Software only as provided in the license agreement accompanying the
 * software package from which you obtained this Software. If no license
 * agreement applies, then any use, reproduction, modification, translation, or
 * compilation of this Software is prohibited without the express written
 * permission of Infineon.
 *
 * Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
 * IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
 * INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
 * THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
 * SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
 * Infineon reserves the right to make changes to the Software without notice.
 * You are responsible for properly designing, programming, and testing the
 * functionality and safety of your intended application of the Software, as
 * well as complying with any legal requirements related to its use. Infineon
 * does not guarantee that the Software will be free from intrusion, data theft
 * or loss, or other breaches ("Security Breaches"), and Infineon shall have
 * no liability arising out of any Security Breaches. Unless otherwise
 * explicitly approved by Infineon, the Software may not be used in any
 * application where a failure of the Product or any consequences of the use
 * thereof can reasonably be expected to result in personal injury.
*******************************************************************************/
#include "oob_demo.h"


/*******************************************************************************
 * Macros
 *******************************************************************************/
/* Assign the timer interrupt number and priority */
#define TIMER_IRQ_NUM        (NvicMux3_IRQn)
#define TIMER_INTR_NUM       (((TIMER_IRQ_NUM << CY_SYSINT_INTRSRC_MUXIRQ_SHIFT) | TCPWM_COUNTER_IRQ))
#define TIMER_INTR_PRIORITY  (3u)

/*******************************************************************************
* Global Variables
*******************************************************************************/
/*Led blinking status*/
volatile bool led_blink_flag = true;
volatile bool timer_interrupt_flag = false;

/* Counter object used for blinking the LED state */
uint8_t led_state_counter = 0;

/*******************************************************************************
 * Function Prototypes
 *******************************************************************************/
void isr_timer(void);
void led_state_management(uint8_t state);


/*******************************************************************************
* Function Definitions
*******************************************************************************/

/*******************************************************************************
 * Function Name: init_helloworld
 *******************************************************************************
 * Summary: This function initializes TCPWM counter for Hello World demo.

 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 ******************************************************************************/
void init_helloworld(void)
{
    printf("************************ Running Hello world demo ************************\r\n");
    printf("Hello World!!!\r\n");
    printf("Press the Enter key to pause or resume blinking of the user LEDs.\r\n");
    printf("\r\n");

    /* Set LED pin to GPIO function */
    Cy_GPIO_SetHSIOM(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN, HSIOM_SEL_GPIO);

    /*TCPWM Counter Mode initial*/
    if (CY_TCPWM_SUCCESS != Cy_TCPWM_Counter_Init(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM, &TCPWM_COUNTER_config))
    {
        CY_ASSERT(0);
    }
    /* Enable the initialized counter */
    Cy_TCPWM_Counter_Enable(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM);

    /* Configure counter interrupt */
    Cy_TCPWM_SetInterruptMask(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM, CY_GPIO_INTR_EN_MASK);
    /* Configure TCPWM counter interrupt */
    const cy_stc_sysint_t tcpwmIntrCfg =
    {
        .intrSrc = (cy_sysint_int_src_t)TIMER_INTR_NUM,
        .intrPriority = TIMER_INTR_PRIORITY
    };
    Cy_SysInt_Init(&tcpwmIntrCfg, isr_timer);
    NVIC_EnableIRQ(TIMER_IRQ_NUM);

    /* Start the counter */
    Cy_TCPWM_TriggerStart_Single(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM);

    led_state_counter = 0;
    led_blink_flag = true;
    timer_interrupt_flag = false;
    led_state_management(0);
}

/*******************************************************************************
 * Function Name: main_helloworld
 ********************************************************************************
 * Summary:
 * This is the main function for hello world demo, it checks for the status of 
 * a flag set by the interrupt and toggles an LED at 1Hz to create an LED blinky.
 * It also checks whether the Enter key was pressed and stops/restarts LED 
 * blinking.
 *
 * Parameters:
 *  command: UART received command
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void main_helloworld(uint8_t command)
{
    if(command == CMD_ENTER_KEY)
    {
        /* Pause LED blinking by stopping the timer */
        if (led_blink_flag)
        {
            led_blink_flag = false;
            Cy_TCPWM_TriggerStopOrKill_Single(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM);
            printf("LED blinking paused \r\n");
        }
        else /* Resume LED blinking by starting the timer */
        {
            led_blink_flag = true;
            Cy_TCPWM_TriggerStart_Single(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM);
            printf("LED blinking resumed \r\n");
        }
    }

    /* Check if timer elapsed (interrupt fired) and toggle the LED */
    if (timer_interrupt_flag)
    {
        /* Clear the flag */
        timer_interrupt_flag = false;

        led_state_counter++;
        if(led_state_counter > 3)
        {
            led_state_counter = 0;
        }

        /* switch the USER LED state */
        led_state_management(led_state_counter);
    }
}

/*******************************************************************************
 * Function Name: exit_helloworld
 *******************************************************************************
 * Summary: This function exit Hello World demo to disable counter.

 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 ******************************************************************************/
void exit_helloworld(void)
{
    /* Disable TCPWM */
    Cy_TCPWM_Counter_Disable(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM);
    Cy_TCPWM_Counter_DeInit(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM, &TCPWM_COUNTER_config);
    /* Turn off LEDs */
    led_state_management(0);

    printf("************************ Exit Hello world demo ************************\r\n\r\n");
}

/*******************************************************************************
 * Function Name: isr_timer
 ********************************************************************************
 * Summary:
 * This is the interrupt handler function for the timer interrupt.
 *
 * Parameters:
 *    callback_arg    Arguments passed to the interrupt callback
 *    event            Timer/counter interrupt triggers
 *
 *******************************************************************************/
void isr_timer(void)
{
    uint32_t interrupts = Cy_TCPWM_GetInterruptStatusMasked(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM);

    /* Clear the interrupt */
    Cy_TCPWM_ClearInterrupt(TCPWM_COUNTER_HW, TCPWM_COUNTER_NUM, interrupts);

    if (0UL != (CY_TCPWM_INT_ON_TC & interrupts))
    {
        /* Set the interrupt flag and process it from the main while(1) loop */
        timer_interrupt_flag = true;
    }
}

/*******************************************************************************
 * Function Name: led_state_management
 ********************************************************************************
 * Summary:
 * This function is for switching LEDs states.
 *
 * Parameters:
 *  state: Next states of LEDs
 *
 * Return:
 *  none
 *
 *******************************************************************************/
void led_state_management(uint8_t state)
{
    /* array contains two LEDs display status 00 - 01 - 10 - 11 */
    uint8_t array[] = {0,1,2,3};

    /* Turn on/off the LED depending upon the bit set/cleared*/
    Cy_GPIO_Write(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN, (array[state]&0x01) ? LED_ON : LED_OFF);
    Cy_GPIO_Write(CYBSP_USER_LED4_PORT, CYBSP_USER_LED4_PIN, (array[state]&0x02) ? LED_ON : LED_OFF);
}

/* [] END OF FILE */
