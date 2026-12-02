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
#ifndef PRS_H
#define PRS_H

/*******************************************************************************
 * @brief Initializes the PRS for the combined Hall-sensor signal.
 *
 * Routes the three Hall-sensor GPIO signals to asynchronous PRS channels,
 * combines them using XOR operations, and outputs the resulting
 * sector-change signal on the Hall XOR GPIO pin.
 ******************************************************************************/
void prsInit(void);

#endif
