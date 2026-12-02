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
#include "pid.h"
#include "pwm.h"
#include "motor_config.h"

volatile PID_f_t pid = {
  .reference = REFERENCE_RPM,
  .Kp = KP,
  .Ki = KI,
  .Dmin = PWM_MIN_DUTY_CYCLE_PERCENT,
  .Dmax = PWM_MAX_DUTY_CYCLE_PERCENT,
  .u = PWM_DEFAULT_DUTY_CYCLE_PERCENT,
  .prevError = 0.0f
};

/*******************************************************************************
 * @brief Updates the motor duty cycle using the PI controller.
 *
 * Calculates the speed-control error, updates and limits the controller output,
 * and applies the resulting duty cycle.
 *
 * @param[in] measured - Measured motor speed in revolutions per minute.
 ******************************************************************************/
void PIDupdate(float measured)
{
  float error = pid.reference - measured;

  float delta =
    pid.Kp * (error - pid.prevError)  + pid.Ki * error * TS;

  float new_u = pid.u + delta;

  if (new_u > pid.Dmax) {
    new_u = pid.Dmax;
  } else if (new_u < pid.Dmin) {
    new_u = pid.Dmin;
  }

  if (new_u != pid.u) {
    pid.u = new_u;
    dutySet(pid.u);
  }

  pid.prevError = error;
}
