/*******************************************************************************
* File Name:   demo_gpio_interrupt.c
*
* Description: This code example demonstrates the use of GPIO configured as an
*              input pin to generate interrupts.
*
* Related Document: See README.md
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

/*******************************************************************************
* Header Files
*******************************************************************************/
#include "oob_demo.h"


/*******************************************************************************
* Macros
*******************************************************************************/
#define DELAY_SHORT_MS          (250)   /* milliseconds */
#define DELAY_LONG_MS           (500)   /* milliseconds */

#define LED_BLINK_COUNT         (4)

/* Assign the user button GPIO interrupt number and priority */
#define GPIO_IRQ_NUM           (NvicMux3_IRQn)
#define GPIO_INTR_NUM          (((GPIO_IRQ_NUM << CY_SYSINT_INTRSRC_MUXIRQ_SHIFT) | CYBSP_USER_BTN_IRQ))
#define GPIO_INTR_PRIORITY     (3u)

/*******************************************************************************
 * Function Prototypes
 ********************************************************************************/
void gpio_interrupt_handler(void);

/*******************************************************************************
* Global Variables
*******************************************************************************/
uint32_t delay_led_blink = DELAY_LONG_MS;
volatile bool gpio_intr_flag = false;


/*******************************************************************************
* Function Definitions
*******************************************************************************/
/********************************************************************************
 * Function Name: blink_led
 ********************************************************************************
 * Summary:
 * User defined blink led function
 *
 * Parameters:
 *  delay: Delay between LED toggles
 *
 * Return:
 *  void
 *
 *******************************************************************************/
static void blink_led(uint32_t delay)
{
    for(int count = 0; count < LED_BLINK_COUNT; count++)
    {
        /* Turn ON LED1 Pin */
        Cy_GPIO_Write(CYBSP_USER_LED4_PORT, CYBSP_USER_LED4_PIN, LED_ON);
        /* Delay between LED toggles */
        Cy_SysLib_Delay(delay);

        /* Turn OFF LED1 Pin */
        Cy_GPIO_Write(CYBSP_USER_LED4_PORT, CYBSP_USER_LED4_PIN, LED_OFF);
        /* Delay between LED toggles */
        Cy_SysLib_Delay(delay);
    }
}

/********************************************************************************
 * Function Name: init_gpio_interrupt
 ********************************************************************************
 * Summary:
 *  Initialize the GPIO interrupt demo
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void init_gpio_interrupt(void)
{
    /* Enable GPIO interrupt mask */
    Cy_GPIO_SetInterruptMask(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_NUM, 1);

    /* Configure CPU GPIO interrupt vector */
    cy_stc_sysint_t intrCfg =
    {
        .intrSrc = (cy_sysint_int_src_t)GPIO_INTR_NUM,
        .intrPriority = GPIO_INTR_PRIORITY
    };
    Cy_SysInt_Init(&intrCfg, gpio_interrupt_handler);
    NVIC_ClearPendingIRQ(GPIO_IRQ_NUM);
    NVIC_EnableIRQ(GPIO_IRQ_NUM);
    
    /* printing the message */
    printf("*********************** Running GPIO interrupt demo **********************\r\n");
    printf("GPIO Interrupt demo started successfully. \r\n");
    printf("Press the USER_BTN1 to blink USER_LED4 for four times with short delay and long delay alternatively. \r\n");

    delay_led_blink = DELAY_LONG_MS;
    gpio_intr_flag = false;
}

/********************************************************************************
 * Function Name: main_gpio_interrupt
 ********************************************************************************
 * Summary:
 *  System entrance point for the GPIO interrupt demo
 *
 * Parameters:
 *  param
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void main_gpio_interrupt(uint8_t param)
{
    (void)param;

    if(gpio_intr_flag)
    {
        gpio_intr_flag = false;
        /* Update LED toggle delay */
        if (DELAY_LONG_MS == delay_led_blink)
        {
            delay_led_blink = DELAY_SHORT_MS;
        }
        else
        {
            delay_led_blink = DELAY_LONG_MS;
        }
        blink_led(delay_led_blink);
    }
}

/********************************************************************************
 * Function Name: init_gpio_interrupt
 ********************************************************************************
 * Summary:
 *  Initialize the GPIO interrupt demo
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void exit_gpio_interrupt(void)
{
    /* Disable GPIO interrupt mask */
    Cy_GPIO_SetInterruptMask(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_NUM, 0);
    /* printing the message */
    printf("*********************** Exit GPIO interrupt demo **********************\r\n\r\n");
}

/********************************************************************************
 * Function Name: gpio_interrupt_handler
 ********************************************************************************
 * Summary:
 *   GPIO interrupt handler.
 *
 * Parameters:
 *  void
 *
 *******************************************************************************/
void gpio_interrupt_handler(void)
{
    /* Clears the triggered pin interrupt */
    Cy_GPIO_ClearInterrupt(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_NUM);
    gpio_intr_flag = true;
}

/* [] END OF FILE */
