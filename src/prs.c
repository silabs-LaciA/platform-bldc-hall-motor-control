/***************************************************************************//**
 * @file
 * @brief Top level application functions
 *******************************************************************************
 * # License
 * <b>Copyright 2020 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/
#include "motor_pin_config.h"
#include "em_cmu.h"
#include "em_prs.h"
#include "prs.h"

/*******************************************************************************
 * @brief Initializes the PRS for the combined Hall-sensor signal.
 *
 * Routes the three Hall-sensor GPIO signals to asynchronous PRS channels,
 * combines them using XOR operations, and outputs the resulting
 * sector-change signal on the Hall XOR GPIO pin.
 ******************************************************************************/
void prsInit(void)
{
  CMU_ClockEnable(cmuClock_PRS, true);

  PRS_SourceAsyncSignalSet(0,
                           PRS_ASYNC_CH_CTRL_SOURCESEL_GPIO,
                           PRS_ASYNC_CH_CTRL_SIGSEL_GPIOPIN4);

  PRS_SourceAsyncSignalSet(1,
                           PRS_ASYNC_CH_CTRL_SOURCESEL_GPIO,
                           PRS_ASYNC_CH_CTRL_SIGSEL_GPIOPIN1);

  PRS_SourceAsyncSignalSet(2,
                           PRS_ASYNC_CH_CTRL_SOURCESEL_GPIO,
                           PRS_ASYNC_CH_CTRL_SIGSEL_GPIOPIN3);

  PRS_Combine(1, 0, prsLogic_A_XOR_B);
  PRS_Combine(2, 1, prsLogic_A_XOR_B);
  PRS_PinOutput(2, prsTypeAsync, GPIO_PORT_HALL_XOR, GPIO_PIN_HALL_XOR);
}
