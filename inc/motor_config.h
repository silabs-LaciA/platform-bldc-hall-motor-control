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
#ifndef MOTOR_CONFIG_H
#define MOTOR_CONFIG_H

#define MOTOR_POLEPAIRS                     8U
#define CORE_FREQUENCY                      38000000U
#define PWM_FREQ_TARGET                     30000U
#define PWM_DEFAULT_DUTY_CYCLE_PERCENT      20U
#define PRESCALER_TIMER0                    1U
#define DT_TICKS                            4U
#define LOG_TIMEOUT                         100U

#define PWM_MIN_DUTY_CYCLE_PERCENT          0U
#define PWM_MAX_DUTY_CYCLE_PERCENT          1000U
#define PWM_TOP \
  ((CORE_FREQUENCY / (PRESCALER_TIMER0 * PWM_FREQ_TARGET)) - 1U)

#define PWM_DEFAULT_DUTY_CYCLE \
  (((PWM_TOP + 1UL) * PWM_DEFAULT_DUTY_CYCLE_PERCENT) / 100UL)

#define PWM_STARTUP_DUTY_CYCLE \
  (((PWM_TOP + 1UL) * PWM_STARTUP_DUTY_CYCLE_PERCENT) / 100UL)

#define REFERENCE_RPM                       500U
#define PID_FREQ_TARGET                     400U
#define TIMER2_PRESCALER                    8U
#define TIMER2_TOP                          ((CORE_FREQUENCY      \
                                              / (TIMER2_PRESCALER \
                                                 * PID_FREQ_TARGET)) - 1U)

#define KP                                  0.0005f
#define KI                                  0.5f
#define TS                                  (1.0f / PID_FREQ_TARGET)
#define HALL_AVG_SIZE                       6U

#define SECTOR_COUNT                        6U

#define NORMAL_CW_SECTOR_ADVANCE            1U
#define NORMAL_CCW_SECTOR_ADVANCE           4U

#define FW_CW_SECTOR_ADVANCE                2U
#define FW_CCW_SECTOR_ADVANCE               3U

#define NORMAL_MAX_RPM                      5250U
#define FW_MAX_RPM                          8000U
#define MOTOR_STOP_TIMEOUT_MS               60U

#endif
