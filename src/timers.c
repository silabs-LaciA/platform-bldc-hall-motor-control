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
#include "em_timer.h"
#include "motor_pin_config.h"
#include "motor_config.h"
#include "em_cmu.h"
#include "timers.h"
#include "pwm.h"
#include "speed.h"

volatile bool logFlg = false;
volatile bool controlFlg = false;
volatile bool speedFlag = false;

volatile uint32_t dtHall = 0;
volatile uint32_t actTHall = 0;
volatile uint32_t prevTHall = 0;
volatile uint32_t dtBuffer[HALL_AVG_SIZE];
volatile uint8_t dtIndex = 0;
volatile uint64_t dtSum = 0;
volatile uint8_t dtCount = 0;
volatile uint32_t dtAvg = 0;
sl_sleeptimer_timer_handle_t logTimer;

/*******************************************************************************
 * @brief Handles TIMER1 Hall-signal capture events.
 *
 * Calculates the interval between consecutive Hall transitions, updates the
 * moving-average buffer, and indicates that a new speed value can be calculated.
 ******************************************************************************/
void TIMER1_IRQHandler(void)
{
  uint32_t flags = TIMER_IntGet(TIMER1);
  TIMER_IntClear(TIMER1, flags);

  if (flags & TIMER_IF_CC0) {
    actTHall = TIMER1->CC[0].ICF;
    dtHall = (actTHall - prevTHall);
    prevTHall = actTHall;

    dtSum -= dtBuffer[dtIndex];
    dtBuffer[dtIndex] = dtHall;
    dtSum += dtHall;
    dtIndex++;

    if (dtIndex >= HALL_AVG_SIZE) {
      dtIndex = 0;
    }
    if (dtCount < HALL_AVG_SIZE) {
      dtCount++;
    }

    speedFlag = true;
  }
}

/*******************************************************************************
 * @brief Handles TIMER2 overflow events.
 *
 * Sets the control-loop flag when the configured control interval expires.
 ******************************************************************************/
void TIMER2_IRQHandler(void)
{
  uint32_t flags = TIMER_IntGet(TIMER2);
  TIMER_IntClear(TIMER2, TIMER_IF_OF);

  if (flags & TIMER_IF_OF) {
    controlFlg = true;
  }
}

/*******************************************************************************
 * @brief Handles periodic sleeptimer events used for logging.
 *
 * @param[in] handle - Pointer to the sleeptimer handle.
 * @param[in] data   - Pointer to user-supplied callback data.
 ******************************************************************************/
void logTimer_callback(sl_sleeptimer_timer_handle_t *handle, void *data)
{
  (void) &handle;
  (void) &data;
  logFlg = true;
}

/*******************************************************************************
 * @brief Initializes TIMER0 for motor PWM generation.
 *
 * Configures TIMER0 in up-counting mode, initializes the PWM channels and
 * dead-time insertion, and starts the timer.
 ******************************************************************************/
void timer0Init(void)
{
  CMU_ClockEnable(cmuClock_TIMER0, true);

  TIMER_Init_TypeDef timerInit = TIMER_INIT_DEFAULT;
  timerInit.clkSel = timerClkSelHFPerClk;
  timerInit.enable = false;
  timerInit.mode = timerModeUp;
  timerInit.prescale = timerPrescale1;
  TIMER_Init(TIMER0, &timerInit);
  pwmInit();
  TIMER_Enable(TIMER0, true);
}

/*******************************************************************************
 * @brief Initializes TIMER1 in input capture mode for motor-speed measurement.
 *
 * Configures TIMER1 to capture both edges of the combined Hall-sensor signal
 * and enables the capture interrupt used to calculate the motor speed in RPM.
 ******************************************************************************/
void timer1Init(void)
{
  CMU_ClockEnable(cmuClock_TIMER1, true);

  TIMER_Init_TypeDef timerInit = TIMER_INIT_DEFAULT;
  timerInit.clkSel = timerClkSelHFPerClk;
  timerInit.enable = false;
  timerInit.mode = timerModeUp;
  timerInit.prescale = timerPrescale1;
  TIMER_Init(TIMER1, &timerInit);

  TIMER_TopSet(TIMER1, 0xFFFFFFFF);

  TIMER_InitCC_TypeDef initCc = TIMER_INITCC_DEFAULT;
  initCc.mode = timerCCModeCapture;
  initCc.edge = timerEdgeBoth;
  initCc.eventCtrl = timerEventEveryEdge;
  initCc.filter = true;

  TIMER_InitCC(TIMER1, 0, &initCc);

  GPIO->TIMERROUTE[1].CC0ROUTE =
    (GPIO_PORT_HALL_XOR << _GPIO_TIMER_CC0ROUTE_PORT_SHIFT)
    | (GPIO_PIN_HALL_XOR << _GPIO_TIMER_CC0ROUTE_PIN_SHIFT);

  GPIO->TIMERROUTE[1].ROUTEEN =
    GPIO_TIMER_ROUTEEN_CC0PEN;

  TIMER_IntEnable(TIMER1, TIMER_IEN_CC0);
  NVIC_EnableIRQ(TIMER1_IRQn);
  TIMER_Enable(TIMER1, true);
}

/*******************************************************************************
 * @brief Initializes TIMER2 for periodic PID control-loop execution.
 *
 * Configures the timer period and enables the overflow interrupt that triggers
 * each PID control-loop update.
 ******************************************************************************/
void timer2Init(void)
{
  CMU_ClockEnable(cmuClock_TIMER2, true);

  TIMER_Init_TypeDef timerInit = TIMER_INIT_DEFAULT;
  timerInit.clkSel = timerClkSelHFPerClk;
  timerInit.enable = false;
  timerInit.mode = timerModeUp;
  timerInit.prescale = timerPrescale8;
  TIMER_Init(TIMER2, &timerInit);

  TIMER_TopSet(TIMER2, (uint32_t) TIMER2_TOP);

  TIMER_IntEnable(TIMER2, TIMER_IEN_OF);
  NVIC_EnableIRQ(TIMER2_IRQn);
  TIMER_Enable(TIMER2, true);
}

/*******************************************************************************
 * @brief Initializes the sleeptimer for periodic motor-speed logging.
 *
 * Starts a periodic timer that invokes the logging callback at the configured
 * interval to log the motor speed in RPM.
 ******************************************************************************/
void sleeptimerInit(void)
{
  sl_sleeptimer_init();
  sl_sleeptimer_start_periodic_timer_ms(&logTimer,
                                        LOG_TIMEOUT,
                                        logTimer_callback,
                                        NULL, 0, 0);
}
