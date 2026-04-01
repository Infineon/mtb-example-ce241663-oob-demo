/*******************************************************************************
 * File Name:   debug_uart.c
 *
 * Description: Debug UART function for communication with terminal and
 * get the user input.
 *
 * Related Document: See README.md
 *
*******************************************************************************
 * (c) 2024-2025, Infineon Technologies AG, or an affiliate of Infineon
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
#include "cy_retarget_io.h"
#include "mtb_hal.h"

/*******************************************************************************
* Macros
*******************************************************************************/
/* Assign the debug UART interrupt number and priority */
#define UART_IRQ_NUM        (NvicMux0_IRQn)
#define UART_INTR_NUM       (((UART_IRQ_NUM << CY_SYSINT_INTRSRC_MUXIRQ_SHIFT) | DEBUG_UART_IRQ))
#define UART_INTR_PRIORITY  (3u)

/*******************************************************************************
 * Global Variables
 *******************************************************************************/
 /* UART received flag */
volatile bool debug_uart_rec_flag = false;

/* UART received command. */
uint8_t debug_uart_rec_cmd = 0;

/* For the Retarget -IO (Debug UART) usage */
static cy_stc_scb_uart_context_t DEBUG_UART_context;/** UART context */
static mtb_hal_uart_t DEBUG_UART_hal_obj;           /** Debug UART HAL object  */

/*******************************************************************************
 * Function Prototypes
 *******************************************************************************/
static void debug_uart_event_handler(uint32_t event);


/*******************************************************************************
* Function Definitions
*******************************************************************************/
/*******************************************************************************
* Function Name: debug_uart_interrupt_handler
********************************************************************************
* Summary:
* This function is registered to be called when UART interrupt occurs.
*
* Parameters:
*  void
*
* Return:
*  void
*
*******************************************************************************/
static void debug_uart_interrupt_handler(void)
{
    Cy_SCB_UART_Interrupt(DEBUG_UART_HW, &DEBUG_UART_context);
}

/*******************************************************************************
 * Function Name: uart_port_init
 ********************************************************************************
 * Summary:
 * Initialize the uart port to print in the Serial monitor and get the user input.
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void debug_uart_init(void)
{
     cy_rslt_t result;

    /* Initialize retarget-io to use the debug UART port */
    result = (cy_rslt_t)Cy_SCB_UART_Init(DEBUG_UART_HW, &DEBUG_UART_config, &DEBUG_UART_context);
    /* UART init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }
    
    /* Set RX interrupt mask register */
    Cy_SCB_SetRxInterruptMask(DEBUG_UART_HW, CY_SCB_RX_INTR_NOT_EMPTY);

    /* Registers a callback function that notifies that uart_callback_events occurred in the Cy_SCB_UART_Interrupt.*/
    Cy_SCB_UART_RegisterCallback(DEBUG_UART_HW, debug_uart_event_handler, &DEBUG_UART_context);

    /* Configuring UART interrupt */
    cy_stc_sysint_t intrCfg =
    {
        .intrSrc = (cy_sysint_int_src_t)UART_INTR_NUM,
        .intrPriority = UART_INTR_PRIORITY,
    };
    Cy_SysInt_Init(&intrCfg, debug_uart_interrupt_handler);
    NVIC_EnableIRQ(UART_IRQ_NUM);

    /* Enable UART */
    Cy_SCB_UART_Enable(DEBUG_UART_HW);

    /* Setup the HAL UART */
    result = mtb_hal_uart_setup(&DEBUG_UART_hal_obj, &DEBUG_UART_hal_config, &DEBUG_UART_context, NULL);
    /* HAL UART init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* Initialize retarget-io to use the debug UART port */
    result = cy_retarget_io_init(&DEBUG_UART_hal_obj);
    /* retarget-io init failed. Stop program execution */
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    debug_uart_rec_flag = false;
    debug_uart_rec_cmd = 0;
}

/********************************************************************************
 * Function Name: debug_uart_event_handler
 ********************************************************************************
 * Summary:
 * Debug UART interrupt event handler callback function
 *
 * Parameters:
 *  handler_arg: user defined argument
 *  event: uart interrupt event source
 *
 * Return:
 *  none
 *
 *******************************************************************************/
static void debug_uart_event_handler(uint32_t event)
{
    if (event == CY_SCB_UART_TRANSMIT_ERR_EVENT)
    {
        CY_ASSERT(0);
        /* An error occurred in Tx */
        /* Insert application code to handle Tx error */
    }
    else if (event == CY_SCB_UART_TRANSMIT_DONE_EVENT)
    {
        Cy_SCB_UART_ClearRingBuffer(DEBUG_UART_HW, &DEBUG_UART_context);
        /* All Tx data has been transmitted */
        /* Insert application code to handle Tx done */
    }
    else if (event == CY_SCB_UART_RECEIVE_DONE_EVENT)
    {
        CY_ASSERT(0);
        /* All Rx data has been received */
        /* Insert application code to handle Rx done */
    }
    else if (event == CY_SCB_UART_RECEIVE_NOT_EMTPY)
    {
        /* Get input command */
        uint32_t read_value = Cy_SCB_UART_Get(DEBUG_UART_HW);
        debug_uart_rec_cmd = (uint8_t)read_value;
        debug_uart_rec_flag = true;
    }
}

/* [] END OF FILE */
