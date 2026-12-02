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
#ifndef PWM_H
#define PWM_H
#include <stdint.h>

typedef enum {
  PHASE_A = 0,
  PHASE_B = 1,
  PHASE_C = 2
} phase_t;

typedef struct {
  phase_t high_phase;
  phase_t low_phase;
} bldc_states_t;

extern const bldc_states_t bldc_states[6];

/*******************************************************************************
 * @brief Initializes the PWM channels and routes the timer outputs.
 *
 * Configures three TIMER0 capture/compare channels for PWM operation, sets
 * the PWM period and initial duty cycle, and routes the main and complementary
 * outputs to the corresponding motor-control GPIO pins.
 ******************************************************************************/
void pwmInit(void);

/*******************************************************************************
 * @brief Initializes the TIMER0 dead-time insertion feature.
 *
 * Configures the rising-edge and falling-edge dead times for the complementary
 * PWM outputs and enables dead-time insertion.
 ******************************************************************************/
void dtiInit(void);

/*******************************************************************************
 * @brief Disables all motor-drive outputs.
 *
 * Disconnects the TIMER0 outputs from the GPIO pins and drives all high-side
 * and low-side control pins low.
 ******************************************************************************/
void disablePWMOutputs(void);

/*******************************************************************************
 * @brief Activates the low-side inverter output required for the current sector.
 *
 * Activates the low-side output of the conducting phase and clears the other
 * two low-side outputs according to the active commutation sector.
 ******************************************************************************/
void lowSideSet(void);

/*******************************************************************************
 * @brief Activates the high-side inverter PWM outputs
 * required for the current sector.
 *
 * Routes the TIMER0 main and complementary PWM outputs for the active phase
 * and enables the corresponding DTI outputs.
 ******************************************************************************/
void highSideSet(void);

/*******************************************************************************
 * @brief Sets the PWM duty cycle for all three motor phases.
 *
 * @param[in] duty_tenths_percent - Duty cycle in tenths of a percent.
 *                                   Range: 0–1000 (0.0%–100.0%).
 ******************************************************************************/
void dutySet(float duty);

#endif
