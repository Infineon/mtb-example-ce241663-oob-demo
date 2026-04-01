/******************************************************************************
 * File Name:   main.c
 *
 * Description: This is the source code for the XMC5000 MCU Out of Box demo
 *              Example for ModusToolbox.
 *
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

/*******************************************************************************
 * Header Files
 *******************************************************************************/
#include "cy_pdl.h"
#include "cybsp.h"
#include "oob_demo.h"
#include "debug_uart.h"


/*******************************************************************************
 * Macros
 ********************************************************************************/

 /*******************************************************************************
 * Global Variables
 ********************************************************************************/
/* The index of current demo */
volatile uint8_t cur_demo_index = 0;

/* OOB demos list */
stc_obb_demo_t obb_demos_list[] =
{
  {CMD_HELLO_WORD, init_helloworld,      main_helloworld,      exit_helloworld},
  {CMD_GPIO_INTR,  init_gpio_interrupt,  main_gpio_interrupt,  exit_gpio_interrupt},
  {CMD_SAR_ADC,    init_sar_adc,         main_sar_adc,         exit_sar_adc},
  {CMD_PWM,        init_pwm_square_wave, main_pwm_square_wave, exit_pwm_square_wave},
  {0, NULL, NULL, NULL},
};

/*******************************************************************************
 * Function Prototypes
 ********************************************************************************/
void startup_message(void);


/*******************************************************************************
* Function Definitions
*******************************************************************************/

/********************************************************************************
 * Function Name: main
 ********************************************************************************
 * Summary:
 * The main function performs the following actions:
 *  1. Initial UART component.
 *  2. Show 4 demos navigation interfaces on the UART serial terminal.
 *  3. Enter the "Hello world" demo (default demo) automatically
 *  4. You can enter 1~4 key for change the demos
 *
 * Parameters:
 *  None
 *
 * Return:
 *  int
 *
 *
 *******************************************************************************/
int main(void)
{
    cy_rslt_t result;

    /* Initialize the device and board peripherals */
    result = cybsp_init();
    if (result != CY_RSLT_SUCCESS)
    {
        CY_ASSERT(0);
    }

    /* Initialize UART port */
    debug_uart_init();

    /* Enable global interrupts */
    __enable_irq();

    /* Initialize Hello world demo */
    cur_demo_index = 0;
    if(obb_demos_list[cur_demo_index].pfn_init != NULL)
    {
        startup_message();
        obb_demos_list[cur_demo_index].pfn_init();
    }

    for (;;)
    {
        /* Received UART command */
        if(debug_uart_rec_flag)
        {
            debug_uart_rec_flag = false;
            
            /* Check demo command */
            if((CMD_HELLO_WORD <= debug_uart_rec_cmd) && (debug_uart_rec_cmd <= CMD_PWM))
            {
                for(int i = 0; i < (sizeof(obb_demos_list)/sizeof(stc_obb_demo_t)); i++)
                {
                    if(debug_uart_rec_cmd == obb_demos_list[i].command)
                    {
                        /* Execute'exit' function of last demo */
                        if(obb_demos_list[cur_demo_index].pfn_exit != NULL)
                        {
                            obb_demos_list[cur_demo_index].pfn_exit();
                        }
                        /* Update the index of current demo */
                        cur_demo_index = i;
                        /* Execute 'init' function of current demo */
                        if(obb_demos_list[cur_demo_index].pfn_init != NULL)
                        {
                            startup_message();
                            obb_demos_list[cur_demo_index].pfn_init();
                        }
                        break;
                    }
                }
            }
            else
            {
                /* Received other command */
                if(obb_demos_list[cur_demo_index].pfn_main != NULL)
                {
                    obb_demos_list[cur_demo_index].pfn_main(debug_uart_rec_cmd);
                }
            }
        }

        /* Execute the main loop of current demo */
        if(obb_demos_list[cur_demo_index].pfn_main != NULL)
        {
            obb_demos_list[cur_demo_index].pfn_main(0x00);
        }
    }
}

/********************************************************************************
 * Function Name: startup_message
 ********************************************************************************
 * Summary:
 * Prints demo options message on the UART debug port
 *
 * Parameters:
 *  none
 *
 * Return:
 *  none
 *
 *******************************************************************************/
void startup_message(void)
{
    printf("\x1b[2J\x1b[;H");
    printf("**************************************************************************\r\n");
    printf("**  XMC5000 MCU: Running the out-of-the-box (OOB) demo project  **\r\n");
    printf("**************************************************************************\r\n");
    printf("Enter an option from 1 - 4 to run the selected demo:\r\n");
    printf("\r\n");
    printf("\r\n");
    printf("1. Hello world\r\n");
    printf("2. GPIO interrupt\r\n");
    printf("3. SAR ADC basic\r\n");
    printf("4. PWM Square Wave\r\n\n");
    printf("For more projects visit our code examples repositories:\r\n");
    printf("https://github.com/Infineon/Code-Examples-for-ModusToolbox-Software\r\n");
    printf("For detailed steps refer to the README document\r\n\n");
    printf("\r\n");
}

/* [] END OF FILE */
