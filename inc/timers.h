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
#ifndef TIMERS_H
#define TIMERS_H

#include "sl_sleeptimer.h"
#include "motor_config.h"

extern volatile bool logFlg;
extern volatile bool controlFlg;
extern volatile bool speedFlag;

extern volatile uint32_t dtHall;
extern volatile uint64_t dtSum;
extern volatile uint8_t dtIndex;
extern volatile uint8_t dtCount;
extern volatile uint32_t dtAvg;
extern volatile uint32_t prevTHall;

/*******************************************************************************
 * @brief Handles TIMER1 Hall-signal capture events.
 *
 * Calculates the interval between consecutive Hall transitions, updates the
 * moving-average buffer, and indicates that a new speed value can be calculated.
 ******************************************************************************/
void TIMER1_IRQHandler(void);

/*******************************************************************************
 * @brief Handles TIMER2 overflow events.
 *
 * Sets the control-loop flag when the configured control interval expires.
 ******************************************************************************/
void TIMER2_IRQHandler(void);

/*******************************************************************************
 * @brief Handles periodic sleeptimer events used for logging.
 *
 * @param[in] handle - Pointer to the sleeptimer handle.
 * @param[in] data   - Pointer to user-supplied callback data.
 ******************************************************************************/
void logTimer_callback(sl_sleeptimer_timer_handle_t *handle, void *data);

/*******************************************************************************
 * @brief Initializes TIMER0 for motor PWM generation.
 *
 * Configures TIMER0 in up-counting mode, initializes the PWM channels and
 * dead-time insertion, and starts the timer.
 ******************************************************************************/
void timer0Init(void);

/*******************************************************************************
 * @brief Initializes TIMER1 for motor-speed measurement.
 *
 * Configures TIMER1 to capture both edges of the combined Hall-sensor signal
 * and enables the capture interrupt used to calculate the motor speed in RPM.
 ******************************************************************************/
void timer1Init(void);

/*******************************************************************************
 * @brief Initializes TIMER2 for periodic PID control-loop execution.
 *
 * Configures the timer period and enables the overflow interrupt that triggers
 * each PID control-loop update.
 ******************************************************************************/
void timer2Init(void);

/*******************************************************************************
 * @brief Initializes the sleeptimer for periodic motor-speed logging.
 *
 * Starts a periodic timer that invokes the logging callback at the configured
 * interval to log the motor speed in RPM.
 ******************************************************************************/
void sleeptimerInit(void);

#endif
