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
#ifndef GPIO_H
#define GPIO_H
#include <stdint.h>
#include <stdbool.h>

extern volatile bool hallChange;
extern volatile bool modeChangeReq;

/*******************************************************************************
 * @brief Initializes the GPIO pins and external interrupts.
 ******************************************************************************/
void gpioInit(void);

/*******************************************************************************
 * @brief Handles Hall-sensor GPIO interrupts.
 *
 * Sets a flag to indicate that the Hall-sensor state has changed.
 *
 * @param[in] int_no  - GPIO interrupt number.
 * @param[in] context - Pointer to the callback context.
 ******************************************************************************/
void hall_irq_callback(uint8_t int_no, void *context);

/*******************************************************************************
 * @brief Handles the push-button GPIO interrupt.
 *
 * Sets a flag to request a change of the motor control mode.
 *
 * @param[in] int_no  - GPIO interrupt number.
 * @param[in] context - Pointer to the callback context.
 ******************************************************************************/
void button_irq_callback(uint8_t int_no, void *context);

#endif
