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
#ifndef SPEED_H
#define SPEED_H
#include <stdint.h>
#include <stdbool.h>

extern volatile uint32_t motorSpeed;
extern volatile bool motorStopped;

/*******************************************************************************
 * @brief Calculates the motor speed from the Hall-sensor transition intervals.
 *
 * Computes the average time between Hall transitions and converts it to
 * revolutions per minute using the timer frequency and motor pole-pair count.
 ******************************************************************************/
void calcSpeed(void);

/*******************************************************************************
 * @brief Detects whether the motor has stalled.
 *
 * A stall occurs when the motor is commanded to run but no Hall edges
 * are detected within the configured timeout.
 ******************************************************************************/
void isStopped(void);

#endif
