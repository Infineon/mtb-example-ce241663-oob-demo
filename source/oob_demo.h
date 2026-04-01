/******************************************************************************
 * File Name:   oob_demo.h
 *
 * Description: This file contains variables and function prototypes for OOB demo.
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

#ifndef _OOB_DEMO_H_
#define _OOB_DEMO_H_

/*******************************************************************************
* Header Files
*******************************************************************************/
#include "cy_pdl.h"
#include "cybsp.h"
#include <stdio.h>

/*******************************************************************************
 * Macros
 *******************************************************************************/
/* UART received command definition for demos */
#define CMD_HELLO_WORD           0x31
#define CMD_GPIO_INTR            0x32
#define CMD_SAR_ADC              0x33
#define CMD_PWM                  0x34

/* Enter key command definition */
#define CMD_ENTER_KEY            0x0D

/* PWM frequency updating command definition */
#define CMD_W_KEY                0x77
#define CMD_E_KEY                0x65
#define CMD_S_KEY                0x73

/* LED states */
#define LED_ON                   (1)
#define LED_OFF                  (0)

/* Function pointer type */
typedef void (*func_ptr_t)(void);
typedef void (*func_ptr_arg_t)(uint8_t param);

/* OBB demo structure */
 typedef struct stc_obb_demo
 {
    uint8_t         command;  /* Demo command */
    func_ptr_t      pfn_init; /* Initialize function for demo */
    func_ptr_arg_t  pfn_main; /* Main function for demo */
    func_ptr_t      pfn_exit; /* Exit function for demo */
 } stc_obb_demo_t;

/*******************************************************************************
 * External Functions
 *******************************************************************************/
void init_helloworld(void);
void main_helloworld(uint8_t command);
void exit_helloworld(void);

void init_gpio_interrupt(void);
void main_gpio_interrupt(uint8_t param);
void exit_gpio_interrupt(void);

void init_sar_adc(void);
void main_sar_adc(uint8_t param);
void exit_sar_adc(void);

void init_pwm_square_wave(void);
void main_pwm_square_wave(uint8_t command);
void exit_pwm_square_wave(void);

/*******************************************************************************
 * External Variables
 *******************************************************************************/

#endif /* _OOB_DEMO_H_ */

/* [] END OF FILE */
