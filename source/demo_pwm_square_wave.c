/*******************************************************************************
* File Name:   demo_pwm_square_wave.c
*
* Description: This is the source code for the PWM square wave code example
*              for ModusToolbox.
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

/******************************************************************************
* Macros
*******************************************************************************/
/* PWM Frequency = 1Hz, 10Hz, 20Hz */
#define Period_1Hz          (10000u)
#define Period_10Hz         (1000u)
#define Period_20Hz         (500u)

/*******************************************************************************
* Global Variables
*******************************************************************************/

/*******************************************************************************
 * Function Prototypes
 ********************************************************************************/


/*******************************************************************************
 * Function Name: init_pwm_square_wave
 ********************************************************************************
 * Summary:
 * This function is used to initialize the pwm demo.
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void init_pwm_square_wave(void)
{
    /* PWM output is routed to the user LED on the kit */
    Cy_GPIO_SetHSIOM(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN, CYBSP_USER_LED_HSIOM);

    /* initialize PWM */
    if(CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(TCPWM_PWM_HW, TCPWM_PWM_NUM, &TCPWM_PWM_config))
    {
        CY_ASSERT(0);
    }
    Cy_TCPWM_PWM_Enable(TCPWM_PWM_HW, TCPWM_PWM_NUM);
    Cy_TCPWM_TriggerStart_Single(TCPWM_PWM_HW, TCPWM_PWM_NUM);
    
    printf("****************** Running PWM square-wave output demo ******************\r\n");
    printf("In this demo, the PWM output at 1 Hz generated on USER LED1\r\n");
    printf("Press 'w'     : the PWM output at 1 Hz generated on USER LED1\r\n");
    printf("Press 'e'     : the PWM output at 10 Hz generated on USER LED1\r\n");
    printf("Press 's'     : the PWM output at 20 Hz generated on USER LED1\r\n");
    printf("\r\n");
}

/*******************************************************************************
* Function Name: main_pwm_square_wave
********************************************************************************
* Summary:
* This is the main function for PWM demo.
*
* Parameters:
*  command: UART received command
*
* Return:
*  int
*
*******************************************************************************/
void main_pwm_square_wave(uint8_t command)
{
    switch(command)
    {
        case CMD_W_KEY:
            Cy_TCPWM_PWM_SetCompare0BufVal(TCPWM_PWM_HW,TCPWM_PWM_NUM,Period_1Hz/2);
            Cy_TCPWM_PWM_SetPeriod1(TCPWM_PWM_HW, TCPWM_PWM_NUM, Period_1Hz);
            Cy_TCPWM_TriggerCaptureOrSwap_Single(TCPWM_PWM_HW, TCPWM_PWM_NUM);
            printf("PWM 1 Hz frequency is running.\r\n");
            break;
        
        case CMD_E_KEY:
            Cy_TCPWM_PWM_SetCompare0BufVal(TCPWM_PWM_HW,TCPWM_PWM_NUM,Period_10Hz/2);
            Cy_TCPWM_PWM_SetPeriod1(TCPWM_PWM_HW, TCPWM_PWM_NUM, Period_10Hz);
            Cy_TCPWM_TriggerCaptureOrSwap_Single(TCPWM_PWM_HW, TCPWM_PWM_NUM);
            printf("PWM 10 Hz frequency is running.\r\n");
            break;

        case CMD_S_KEY:
            Cy_TCPWM_PWM_SetCompare0BufVal(TCPWM_PWM_HW,TCPWM_PWM_NUM,Period_20Hz/2);
            Cy_TCPWM_PWM_SetPeriod1(TCPWM_PWM_HW, TCPWM_PWM_NUM, Period_20Hz);
            Cy_TCPWM_TriggerCaptureOrSwap_Single(TCPWM_PWM_HW, TCPWM_PWM_NUM);
            printf("PWM 20 Hz frequency is running.\r\n");
            break;
        
        default:
            break;
    }
}

/*******************************************************************************
 * Function Name: exit_pwm_square_wave
 ********************************************************************************
 * Summary:
 * This function is used to exit the PWM demo.
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void exit_pwm_square_wave(void)
{
    /* Disable PWM and deinitialize TCPWM block */
    Cy_TCPWM_PWM_Disable(TCPWM_PWM_HW, TCPWM_PWM_NUM);
    Cy_TCPWM_PWM_DeInit(TCPWM_PWM_HW, TCPWM_PWM_NUM, &TCPWM_PWM_config);
    
    printf("****************** Exit PWM square-wave output demo ******************\r\n\r\n");
}

/* [] END OF FILE */
