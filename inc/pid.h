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
#ifndef PID_H
#define PID_H

#include <stdint.h>

typedef struct {
  float reference;
  float Kp;
  float Ki;
  float Dmin;
  float Dmax;
  float u;
  float prevError;
} PID_f_t;

extern volatile PID_f_t pid;

/*******************************************************************************
 * @brief Updates the motor duty cycle using the PI controller.
 *
 * Calculates the speed-control error, updates and limits the controller output,
 * and applies the resulting duty cycle.
 *
 * @param[in] measured - Measured motor speed in revolutions per minute.
 ******************************************************************************/
void PIDupdate(float measured);

#endif
