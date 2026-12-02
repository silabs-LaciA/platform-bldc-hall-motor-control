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

#ifndef APP_H
#define APP_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
  CTRL_OPEN_LOOP = 0,
  CTRL_SPEED = 1,
} control_mode_t;

typedef enum {
  MOTOR_OPERATION_MODE_NORMAL = 0,
  MOTOR_OPERATION_MODE_FIELD_WEAKENING = 1
} motor_operation_mode_t;

extern volatile uint32_t rpm_reference_runtime;
extern volatile control_mode_t controlMode;
extern volatile bool motorStarted;
extern volatile motor_operation_mode_t operationMode;

/************************************************************************************
 * @brief Sets the reference motor speed.
 *
 * @param[in] rpm - Reference motor speed in revolutions per minute.
 ***********************************************************************************/
void app_set_reference_rpm(uint32_t rpm);

/************************************************************************************
 * @brief Sets the motor direction (CW or CCW).
 *
 * @param[in] dir - Motor direction: 0 for CW and 1 for CCW.
 ***********************************************************************************/
void app_set_direction(uint8_t dir);

/************************************************************************************
 * @brief Sets the motor control mode to either speed control or open-loop
 *        duty-cycle control using the potentiometer.
 *
 * @param[in] control_mode - Motor control mode:
 *                   0 for speed control and 1 for open-loop control.
 ***********************************************************************************/
void app_set_control_mode(uint8_t control_mode);

/************************************************************************************
 * @brief Sets the motor operating mode.
 *
 * Selects either normal or field-weakening operation.
 *
 * @param[in] op_mode - Operating mode: 0 for normal operation and 1 for
 *                      field-weakening operation.
 ***********************************************************************************/
void app_set_operation_mode(uint8_t op_mode);

/************************************************************************************
 * @brief Initialize application.
 ***********************************************************************************/
void app_init(void);

/************************************************************************************
 * @brief App ticking function.
 ***********************************************************************************/
void app_process_action(void);

#endif // APP_H
