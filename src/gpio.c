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
#include "sl_gpio.h"
#include "em_cmu.h"
#include "motor_pin_config.h"
#include "speed.h"
#include "gpio.h"

volatile bool hallChange = false;
volatile bool modeChangeReq = false;

/*******************************************************************************
 * @brief Handles Hall-sensor GPIO interrupts.
 *
 * Sets a flag to indicate that the Hall-sensor state has changed.
 *
 * @param[in] int_no  - GPIO interrupt number.
 * @param[in] context - Pointer to the callback context.
 ******************************************************************************/
void hall_irq_callback(uint8_t int_no, void *context)
{
  (void)int_no;
  (void)context;
  hallChange = true;
  motorStopped = false;
}

/*******************************************************************************
 * @brief Handles the push-button GPIO interrupt.
 *
 * Sets a flag to request a change of the motor control mode.
 *
 * @param[in] int_no  - GPIO interrupt number.
 * @param[in] context - Pointer to the callback context.
 ******************************************************************************/
void button_irq_callback(uint8_t int_no, void *context)
{
  (void)int_no;
  (void)context;
  modeChangeReq = true;
}

/*******************************************************************************
 * @brief Initializes the GPIO pins and external interrupts.
 ******************************************************************************/
void gpioInit(void)
{
  CMU_ClockEnable(cmuClock_GPIO, true);

  GPIO_PinModeSet(GPIO_PORT_HALL_A, GPIO_PIN_HALL_A,
                  gpioModeInputPullFilter, 0);

  GPIO_PinModeSet(GPIO_PORT_HALL_B, GPIO_PIN_HALL_B,
                  gpioModeInputPullFilter, 0);

  GPIO_PinModeSet(GPIO_PORT_HALL_C, GPIO_PIN_HALL_C,
                  gpioModeInputPullFilter, 0);

  GPIO_PinModeSet(GPIO_PORT_HALL_XOR, GPIO_PIN_HALL_XOR,
                  gpioModePushPull, 0);

  GPIO_PinModeSet(GPIO_PORT_PWMHA, GPIO_PIN_PWMHA,
                  gpioModePushPullAlternate, 0);

  GPIO_PinModeSet(GPIO_PORT_PWMLA, GPIO_PIN_PWMLA,
                  gpioModePushPullAlternate, 0);

  GPIO_PinModeSet(GPIO_PORT_PWMHB, GPIO_PIN_PWMHB,
                  gpioModePushPullAlternate, 0);

  GPIO_PinModeSet(GPIO_PORT_PWMLB, GPIO_PIN_PWMLB,
                  gpioModePushPullAlternate, 0);

  GPIO_PinModeSet(GPIO_PORT_PWMHC, GPIO_PIN_PWMHC,
                  gpioModePushPullAlternate, 0);

  GPIO_PinModeSet(GPIO_PORT_PWMLC, GPIO_PIN_PWMLC,
                  gpioModePushPullAlternate, 0);

  GPIO_PinModeSet(GPIO_PORT_VSENA, GPIO_PIN_VSENA,
                  gpioModeInput, 0);

  GPIO_PinModeSet(GPIO_PORT_VSENB, GPIO_PIN_VSENB,
                  gpioModeInput, 0);

  GPIO_PinModeSet(GPIO_PORT_VSENC, GPIO_PIN_VSENC,
                  gpioModeInput, 0);

  GPIO_PinModeSet(GPIO_PORT_VPOT, GPIO_PIN_VPOT,
                  gpioModeInput, 0);

  GPIO_PinModeSet(GPIO_PORT_ENGATE, GPIO_PIN_ENGATE,
                  gpioModePushPull, 0);

  GPIO_PinModeSet(GPIO_PORT_BUTTON, GPIO_PIN_BUTTON,
                  gpioModeInputPull, 1);

  GPIO_PinModeSet(GPIO_PORT_SPI_CS_MOTOR, GPIO_PIN_SPI_CS_MOTOR,
                  gpioModePushPull, 1);

  GPIO_PinModeSet(GPIO_PORT_SPI_SCK, GPIO_PIN_SPI_SCK,
                  gpioModePushPull, 0);

  sl_gpio_t hall_a_gpio = { .port = GPIO_PORT_HALL_A, .pin = GPIO_PIN_HALL_A };
  sl_gpio_t hall_b_gpio = { .port = GPIO_PORT_HALL_B, .pin = GPIO_PIN_HALL_B };
  sl_gpio_t hall_c_gpio = { .port = GPIO_PORT_HALL_C, .pin = GPIO_PIN_HALL_C };
  sl_gpio_t button_gpio = { .port = GPIO_PORT_BUTTON, .pin = GPIO_PIN_BUTTON };

  int32_t hall_a_int_no = GPIO_PIN_HALL_A;
  int32_t hall_b_int_no = GPIO_PIN_HALL_B;
  int32_t hall_c_int_no = GPIO_PIN_HALL_C;
  int32_t button_int_no = GPIO_PIN_BUTTON;

  sl_gpio_configure_external_interrupt(&hall_a_gpio,
                                       &hall_a_int_no,
                                       SL_GPIO_INTERRUPT_RISING_FALLING_EDGE,
                                       hall_irq_callback,
                                       NULL);

  sl_gpio_configure_external_interrupt(&hall_b_gpio,
                                       &hall_b_int_no,
                                       SL_GPIO_INTERRUPT_RISING_FALLING_EDGE,
                                       hall_irq_callback,
                                       NULL);

  sl_gpio_configure_external_interrupt(&hall_c_gpio,
                                       &hall_c_int_no,
                                       SL_GPIO_INTERRUPT_RISING_FALLING_EDGE,
                                       hall_irq_callback,
                                       NULL);

  sl_gpio_configure_external_interrupt(&button_gpio,
                                       &button_int_no,
                                       SL_GPIO_INTERRUPT_FALLING_EDGE,
                                       button_irq_callback,
                                       NULL);
}
