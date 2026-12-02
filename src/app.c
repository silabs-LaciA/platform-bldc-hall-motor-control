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
#include "em_gpio.h"
#include "em_cmu.h"
#include "sl_iostream_rtt.h"
#include "SEGGER_RTT.h"
#include "cli.h"
#include "sl_cli_instances.h"
#include "sl_iostream_handles.h"
#include "stdbool.h"

#include "motor_pin_config.h"
#include "motor_config.h"
#include "gpio.h"
#include "iadc.h"
#include "pwm.h"
#include "prs.h"
#include "hall.h"
#include "pid.h"
#include "timers.h"
#include "speed.h"
#include "app.h"
#include "em_core.h"

volatile uint32_t rpm_reference_runtime = REFERENCE_RPM;
volatile control_mode_t controlMode = CTRL_SPEED;
volatile bool motorStarted = false;
volatile motor_operation_mode_t operationMode = MOTOR_OPERATION_MODE_NORMAL;
volatile bool pendingHall = false;

/*******************************************************************************
 * @brief Initializes peripherals and interrupt priorities.
 ******************************************************************************/
void app_init(void)
{
  CMU_HFRCODPLLBandSet(cmuHFRCODPLLFreq_38M0Hz);
  gpioInit();
  prsInit();
  timer0Init();
  timer1Init();
  timer2Init();
  iadcInit();
  cli_app_init();
  sleeptimerInit();
  GPIO_PinOutSet(GPIO_PORT_ENGATE, GPIO_PIN_ENGATE);
  disablePWMOutputs();

  NVIC_SetPriority(GPIO_ODD_IRQn, 1);
  NVIC_SetPriority(GPIO_EVEN_IRQn, 1);
  NVIC_SetPriority(TIMER0_IRQn, 1);
  NVIC_SetPriority(TIMER1_IRQn, 2);
  NVIC_SetPriority(TIMER2_IRQn, 3);
  NVIC_SetPriority(IADC_IRQn, 3);
  NVIC_SetPriority(SYSRTC_APP_IRQn, 6);
}

/*******************************************************************************
 * @brief Motor control loop
 ******************************************************************************/
void app_process_action(void)
{
  if (modeChangeReq) {
    motorStarted = false;
    if (controlMode == CTRL_SPEED) {
      controlMode = CTRL_OPEN_LOOP;
    } else {
      controlMode = CTRL_SPEED;
    }
    disablePWMOutputs();
    modeChangeReq = false;
  }

  if (!motorStarted) {
    readHall();
    hallToSector();
    lowSideSet();
    highSideSet();
    motorStarted = true;
    dutySet(PWM_DEFAULT_DUTY_CYCLE_PERCENT);
    return;
  }

  CORE_DECLARE_IRQ_STATE;
  CORE_ENTER_CRITICAL();

  pendingHall = hallChange;
  hallChange = false;

  CORE_EXIT_CRITICAL();

  if (pendingHall) {
    readHall();
    hallToSector();
    lowSideSet();
    highSideSet();
  }

  if (speedFlag) {
    calcSpeed();
  } else {
    isStopped();
  }

  switch (controlMode) {
    case CTRL_OPEN_LOOP:
      IADC_command(IADC0, iadcCmdStartSingle);
      if (iadcFlag) {
        dutySet(pid.u);
        iadcFlag = false;
      }
      break;

    case CTRL_SPEED:
      if (controlFlg) {
        pid.reference = (float)rpm_reference_runtime;
        PIDupdate(motorSpeed);
        dutySet(pid.u);
        controlFlg = false;
      }
      break;
  }

  if (logFlg) {
    SEGGER_RTT_printf(0, "DUTY: %u.%u%% RPM: %u\r\n",
                      (uint32_t)pid.u / 10U,
                      (uint32_t)pid.u % 10U,
                      (uint32_t)motorSpeed);
    logFlg = false;
  }
}

/************************************************************************************
 * @brief Sets the reference motor speed.
 *
 * @param[in] rpm - Reference motor speed in revolutions per minute.
 ***********************************************************************************/
void app_set_reference_rpm(uint32_t rpm)
{
  rpm_reference_runtime = rpm;
  if (motorStopped) {
    motorStarted = false;
  }
}

/************************************************************************************
 * @brief Sets the motor direction (CW or CCW).
 *
 * @param[in] dir - Motor direction: 0 for CW and 1 for CCW.
 ***********************************************************************************/
void app_set_direction(uint8_t dir)
{
  direction = (motor_dir_t)dir;
}

/************************************************************************************
 * @brief Sets the motor control mode to either speed control or open-loop
 *        duty-cycle control using the potentiometer.
 *
 * @param[in] mode - Motor control mode:
 *                   0 for speed control and 1 for open-loop control.
 ***********************************************************************************/
void app_set_control_mode(uint8_t control_mode)
{
  controlMode = (control_mode_t)control_mode;
}

/************************************************************************************
 * @brief Sets the motor operating mode.
 *
 * Selects either normal or field-weakening operation.
 *
 * @param[in] op_mode - Operating mode: 0 for normal operation and 1 for
 *                      field-weakening operation.
 ***********************************************************************************/
void app_set_operation_mode(uint8_t op_mode)
{
  operationMode = (motor_operation_mode_t)op_mode;
}
