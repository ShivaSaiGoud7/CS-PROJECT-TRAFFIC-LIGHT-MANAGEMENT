/***********************************************************************************************************************
* DISCLAIMER
* This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products.
* No other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
* applicable laws, including copyright laws. 
* THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING THIS SOFTWARE, WHETHER EXPRESS, IMPLIED
* OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
* NON-INFRINGEMENT.  ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED.TO THE MAXIMUM EXTENT PERMITTED NOT PROHIBITED BY
* LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES SHALL BE LIABLE FOR ANY DIRECT,
* INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO THIS SOFTWARE, EVEN IF RENESAS OR
* ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
* Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability 
* of this software. By using this software, you agree to the additional terms and conditions found by accessing the 
* following link:
* http://www.renesas.com/disclaimer
*
* Copyright (C) 2021, 2025 Renesas Electronics Corporation. All rights reserved.
***********************************************************************************************************************/

/***********************************************************************************************************************
* File Name        : Config_CSI11_user.c
* Component Version: 1.7.0
* Device(s)        : R7F100GAJxSP
* Description      : This file implements device driver for Config_CSI11.
***********************************************************************************************************************/
/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_macrodriver.h"
#include "r_cg_userdefine.h"
#include "Config_CSI11.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
#pragma interrupt r_Config_CSI11_interrupt(vect=INTCSI11)
/* Start user code for pragma. Do not edit comment generated here */

extern uint8_t IP_DATA;
extern uint8_t OP_DATA;

int SOEND;
int SIEND;

/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
extern volatile uint8_t * gp_csi11_tx_address;    /* csi11 send buffer address */
extern volatile uint16_t g_csi11_tx_count;        /* csi11 send data count */
extern volatile uint8_t * gp_csi11_rx_address;    /* csi11 receive buffer address */
/* Start user code for global. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
* Function Name: R_Config_CSI11_Create_UserInit
* Description  : This function adds user code after initializing the CSI11.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void R_Config_CSI11_Create_UserInit(void)
{
    /* Start user code for user init. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_CSI11_callback_sendend
* Description  : This function is a callback function when CSI11 finishes transmission.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
static void r_Config_CSI11_callback_sendend(void)
{
    /* Start user code for r_Config_CSI11_callback_sendend. Do not edit comment generated here */
    
    SOEND = 1;
    
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_CSI11_callback_receiveend
* Description  : This function is a callback function when CSI11 finishes reception.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
static void r_Config_CSI11_callback_receiveend(void)
{
    /* Start user code for r_Config_CSI11_callback_receiveend. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_CSI11_callback_error
* Description  : This function is a callback function when CSI11 reception error occurs.
* Arguments    : err_type -
*                    error type value
* Return Value : None
***********************************************************************************************************************/
static void r_Config_CSI11_callback_error(uint8_t err_type)
{
    /* Start user code for r_Config_CSI11_callback_error. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_CSI11_interrupt
* Description  : This function is INTCSI11 interrupt service routine.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
//static void __near r_Config_CSI11_interrupt(void)
//{
//    uint8_t err_type;
//    volatile uint8_t sio_dummy;

//    err_type = (uint8_t)(SSR03 & _0001_SAU_OVERRUN_ERROR);
//    SIR03 = (uint16_t)err_type;

//    if (1U == err_type)
//    {
//        r_Config_CSI11_callback_error(err_type);    /* overrun error occurs */
//    }
//    else
//    {
//        if (g_csi11_tx_count > 0U)
//        {
//            if (0U != gp_csi11_rx_address)
//            {
//                *gp_csi11_rx_address = SIO11;
//                gp_csi11_rx_address++;
//            }
//            else
//            {
//                sio_dummy = SIO11;
//            }

//            if (0U != gp_csi11_tx_address)
//            {
//                SIO11 = *gp_csi11_tx_address;
//                gp_csi11_tx_address++;
//            }
//            else
//            {
//                SIO11 = 0xFFU;
//            }

//            g_csi11_tx_count--;
//        }
//        else 
//        {
//            if (0U == g_csi11_tx_count)
//            {
//                if (0U != gp_csi11_rx_address)
//                {
//                    *gp_csi11_rx_address = SIO11;
//                }
//                else
//                {
//                    sio_dummy = SIO11;
//                }
//            }

//            r_Config_CSI11_callback_sendend();    /* complete send */
//            r_Config_CSI11_callback_receiveend();    /* complete receive */
//        }
//    }
//}

static void __near r_Config_CSI11_interrupt(void)
{
    uint8_t err_type;

    err_type = (uint8_t)(SSR03 & _0001_SAU_OVERRUN_ERROR);
    SIR03 = (uint16_t)err_type;

    if (1U != err_type)
    {
        if (g_csi11_tx_count > 0U)
        {
            SIO11 = *gp_csi11_tx_address;
            gp_csi11_tx_address++;
            g_csi11_tx_count--;
        }
        else
        {
            r_Config_CSI11_callback_sendend();    /* complete send */
        }
    }
}

/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
