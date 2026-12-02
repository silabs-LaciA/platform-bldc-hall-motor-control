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
#include <stdint.h>
#include <stddef.h>
#include "em_gpio.h"
#include "em_timer.h"
#include "motor_pin_config.h"
#include "motor_config.h"
#include "hall.h"
#include "pwm.h"

const bldc_states_t bldc_states[6] =
{
  { PHASE_A, PHASE_B },   // 1: A+ B-
  { PHASE_A, PHASE_C },   // 2: A+ C-
  { PHASE_B, PHASE_C },   // 3: B+ C-
  { PHASE_B, PHASE_A },   // 4: B+ A-
  { PHASE_C, PHASE_A },   // 5: C+ A-
  { PHASE_C, PHASE_B }    // 6: C+ B-
};

/*******************************************************************************
 * @brief Initializes the PWM channels and routes the timer outputs.
 *
 * Configures three TIMER0 capture/compare channels for PWM operation, sets
 * the PWM period and initial duty cycle, and routes the main and complementary
 * outputs to the corresponding motor-control GPIO pins.
 ******************************************************************************/
void pwmInit(void)
{
  dtiInit();
  TIMER_InitCC_TypeDef initCc = TIMER_INITCC_DEFAULT;
  initCc.mode = timerCCModePWM;

  TIMER_InitCC(TIMER0, 0, &initCc);
  TIMER_InitCC(TIMER0, 1, &initCc);
  TIMER_InitCC(TIMER0, 2, &initCc);

  TIMER_TopSet(TIMER0, PWM_TOP);

  TIMER_CompareBufSet(TIMER0, 0, PWM_DEFAULT_DUTY_CYCLE_PERCENT);
  TIMER_CompareBufSet(TIMER0, 1, PWM_DEFAULT_DUTY_CYCLE_PERCENT);
  TIMER_CompareBufSet(TIMER0, 2, PWM_DEFAULT_DUTY_CYCLE_PERCENT);

  GPIO->TIMERROUTE[0].CC0ROUTE =
    (GPIO_PORT_PWMHA << _GPIO_TIMER_CC0ROUTE_PORT_SHIFT)
    | (GPIO_PIN_PWMHA << _GPIO_TIMER_CC0ROUTE_PIN_SHIFT);

  GPIO->TIMERROUTE[0].CC1ROUTE =
    (GPIO_PORT_PWMHB << _GPIO_TIMER_CC1ROUTE_PORT_SHIFT)
    | (GPIO_PIN_PWMHB << _GPIO_TIMER_CC1ROUTE_PIN_SHIFT);

  GPIO->TIMERROUTE[0].CC2ROUTE =
    (GPIO_PORT_PWMHC << _GPIO_TIMER_CC2ROUTE_PORT_SHIFT)
    | (GPIO_PIN_PWMHC << _GPIO_TIMER_CC2ROUTE_PIN_SHIFT);

  GPIO->TIMERROUTE[0].CDTI0ROUTE =
    (GPIO_PORT_PWMLA << _GPIO_TIMER_CDTI0ROUTE_PORT_SHIFT)
    | (GPIO_PIN_PWMLA << _GPIO_TIMER_CDTI0ROUTE_PIN_SHIFT);

  GPIO->TIMERROUTE[0].CDTI1ROUTE =
    (GPIO_PORT_PWMLB << _GPIO_TIMER_CDTI1ROUTE_PORT_SHIFT)
    | (GPIO_PIN_PWMLB << _GPIO_TIMER_CDTI1ROUTE_PIN_SHIFT);

  GPIO->TIMERROUTE[0].CDTI2ROUTE =
    (GPIO_PORT_PWMLC << _GPIO_TIMER_CDTI2ROUTE_PORT_SHIFT)
    | (GPIO_PIN_PWMLC << _GPIO_TIMER_CDTI2ROUTE_PIN_SHIFT);
}

/*******************************************************************************
 * @brief Initializes the TIMER0 dead-time insertion feature.
 *
 * Configures the rising-edge and falling-edge dead times for the complementary
 * PWM outputs and enables dead-time insertion.
 ******************************************************************************/
void dtiInit(void)
{
  TIMER_InitDTI_TypeDef dti = TIMER_INITDTI_DEFAULT;

  dti.enable = false;
  dti.activeLowOut = false;
  dti.invertComplementaryOut = false;
  dti.autoRestart = true;
  dti.prescale = timerPrescale1;
  dti.riseTime = DT_TICKS;
  dti.fallTime = DT_TICKS;
  dti.outputsEnableMask = 0;
  dti.faultAction = timerDtiFaultActionNone;

  TIMER_InitDTI(TIMER0, &dti);
  TIMER_EnableDTI(TIMER0, true);
}

/*******************************************************************************
 * @brief Disables all motor-drive outputs.
 *
 * Disconnects the TIMER0 outputs from the GPIO pins and drives all high-side
 * and low-side control pins low.
 ******************************************************************************/
void disablePWMOutputs(void)
{
  GPIO->TIMERROUTE[0].ROUTEEN = 0;
  GPIO_PinOutClear(GPIO_PORT_PWMHA, GPIO_PIN_PWMHA);
  GPIO_PinOutClear(GPIO_PORT_PWMHB, GPIO_PIN_PWMHB);
  GPIO_PinOutClear(GPIO_PORT_PWMHC, GPIO_PIN_PWMHC);
  GPIO_PinOutClear(GPIO_PORT_PWMLA, GPIO_PIN_PWMLA);
  GPIO_PinOutClear(GPIO_PORT_PWMLB, GPIO_PIN_PWMLB);
  GPIO_PinOutClear(GPIO_PORT_PWMLC, GPIO_PIN_PWMLC);
}

/*******************************************************************************
 * @brief Activates the low-side inverter output required for the current sector.
 *
 * Activates the low-side output of the conducting phase and clears the other
 * two low-side outputs according to the active commutation sector.
 ******************************************************************************/
void lowSideSet(void)
{
  switch (bldc_states[currSector].low_phase) {
    case PHASE_A:
      GPIO_PinOutSet(GPIO_PORT_PWMLA, GPIO_PIN_PWMLA);
      GPIO_PinOutClear(GPIO_PORT_PWMLB, GPIO_PIN_PWMLB);
      GPIO_PinOutClear(GPIO_PORT_PWMLC, GPIO_PIN_PWMLC);
      break;
    case PHASE_B:
      GPIO_PinOutClear(GPIO_PORT_PWMLA, GPIO_PIN_PWMLA);
      GPIO_PinOutSet(GPIO_PORT_PWMLB, GPIO_PIN_PWMLB);
      GPIO_PinOutClear(GPIO_PORT_PWMLC, GPIO_PIN_PWMLC);
      break;
    case PHASE_C:
      GPIO_PinOutClear(GPIO_PORT_PWMLA, GPIO_PIN_PWMLA);
      GPIO_PinOutClear(GPIO_PORT_PWMLB, GPIO_PIN_PWMLB);
      GPIO_PinOutSet(GPIO_PORT_PWMLC, GPIO_PIN_PWMLC);
      break;
  }
}

/*******************************************************************************
 * @brief Activates the high-side inverter PWM outputs
 * required for the current sector.
 *
 * Routes the TIMER0 main and complementary PWM outputs for the active phase
 * and enables the corresponding DTI outputs.
 ******************************************************************************/
void highSideSet()
{
  switch (bldc_states[currSector].high_phase) {
    case PHASE_A:
      GPIO->TIMERROUTE[0].ROUTEEN = GPIO_TIMER_ROUTEEN_CC0PEN
                                    | GPIO_TIMER_ROUTEEN_CCC0PEN;

      TIMER0->DTOGEN = TIMER_DTOGEN_DTOGCC0EN | TIMER_DTOGEN_DTOGCDTI0EN;
      break;

    case PHASE_B:
      GPIO->TIMERROUTE[0].ROUTEEN = GPIO_TIMER_ROUTEEN_CC1PEN
                                    | GPIO_TIMER_ROUTEEN_CCC1PEN;

      TIMER0->DTOGEN = TIMER_DTOGEN_DTOGCC1EN | TIMER_DTOGEN_DTOGCDTI1EN;
      break;

    case PHASE_C:
      GPIO->TIMERROUTE[0].ROUTEEN = GPIO_TIMER_ROUTEEN_CC2PEN
                                    | GPIO_TIMER_ROUTEEN_CCC2PEN;

      TIMER0->DTOGEN = TIMER_DTOGEN_DTOGCC2EN | TIMER_DTOGEN_DTOGCDTI2EN;
      break;
  }
}

/*******************************************************************************
 * @brief Sets the PWM duty cycle for all three motor phases.
 *
 * @param[in] duty_tenths_percent - Duty cycle in tenths of a percent.
 *                                   Range: 0–1000 (0.0%–100.0%).
 ******************************************************************************/
void dutySet(float duty_percent)
{
  uint32_t duty = (uint32_t)((duty_percent * PWM_TOP) / 1000U);
  TIMER_CompareBufSet(TIMER0, 0, duty);
  TIMER_CompareBufSet(TIMER0, 1, duty);
  TIMER_CompareBufSet(TIMER0, 2, duty);
}
