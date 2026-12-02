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
#ifndef IADC_H
#define IADC_H
#include "em_iadc.h"

#define CLK_SRC_ADC_FREQ                    20000000
#define CLK_ADC_FREQ                        10000000

extern volatile bool iadcFlag;

/*******************************************************************************
 * @brief Handles the IADC single-conversion-complete interrupt.
 *
 * Reads the conversion result, converts it to a duty-cycle percentage
 * with 0.1% resolution, and sets a flag to indicate that a new sample
 * is available.
 ******************************************************************************/
void IADC_IRQHandler(void);

/*******************************************************************************
 * @brief Handles the IADC single-conversion-complete interrupt.
 *
 * Reads the conversion result, converts it to a duty-cycle percentage, and
 * sets a flag to indicate that a new sample is available.
 ******************************************************************************/
void iadcInit(void);

#endif
