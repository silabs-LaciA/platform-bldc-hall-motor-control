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
#include "timers.h"
#include "speed.h"
#include "em_core.h"
#include "em_cmu.h"
#include "motor_config.h"
#include "pid.h"

volatile uint32_t motorSpeed = 0;
volatile bool motorStopped = false;

/*******************************************************************************
 * @brief Calculates the motor speed from the Hall-sensor transition intervals.
 *
 * Computes the average time between Hall transitions and converts it to
 * revolutions per minute using the timer frequency and motor pole-pair count.
 ******************************************************************************/
void calcSpeed(void)
{
  if (speedFlag) {
    uint64_t sum;
    uint32_t count;

    CORE_DECLARE_IRQ_STATE;
    CORE_ENTER_ATOMIC();

    sum = dtSum;
    count = dtCount;
    speedFlag = false;

    CORE_EXIT_ATOMIC();

    if (count > 0U) {
      uint32_t avg = (uint32_t)(sum / count);

      if (avg > 0U) {
        motorSpeed =
          (60ULL * CORE_FREQUENCY)
          / ((uint64_t)avg * 6ULL * MOTOR_POLEPAIRS);
      }
    }
  }
}

/*******************************************************************************
 * @brief Detects whether the motor has stalled.
 *
 * A stall occurs when the motor is commanded to run but no Hall edges
 * are detected within the configured timeout.
 ******************************************************************************/
void isStopped(void)
{
  uint32_t lastCapture;

  CORE_DECLARE_IRQ_STATE;
  CORE_ENTER_ATOMIC();
  lastCapture = prevTHall;
  CORE_EXIT_ATOMIC();

  uint32_t timer1ClockHz = CMU_ClockFreqGet(cmuClock_TIMER1);
  uint32_t now = TIMER1->CNT;
  uint32_t stopTimeoutTicks = timer1ClockHz * MOTOR_STOP_TIMEOUT_MS / 1000U;

  if ((uint32_t)(now - lastCapture) >= stopTimeoutTicks) {
    motorStopped = true;
    motorSpeed = 0U;
    controlFlg = false;
    pid.prevError = 0;
  }
}
