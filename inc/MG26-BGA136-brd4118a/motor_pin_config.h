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
#ifndef MOTOR_PIN_CONFIG_H
#define MOTOR_PIN_CONFIG_H

// TX -> P2 connect to F16 PC01
// RX -> P0 connect to F18 PC06

#define GPIO_PORT_HALL_A                    gpioPortB
#define GPIO_PIN_HALL_A                     4
#define GPIO_PORT_HALL_B                    gpioPortB
#define GPIO_PIN_HALL_B                     1
#define GPIO_PORT_HALL_C                    gpioPortB
#define GPIO_PIN_HALL_C                     3

#define GPIO_PORT_HALL_XOR                  gpioPortA
#define GPIO_PIN_HALL_XOR                   7

#define GPIO_PORT_PWMHA                     gpioPortB
#define GPIO_PIN_PWMHA                      0
#define GPIO_PORT_PWMLA                     gpioPortA
#define GPIO_PIN_PWMLA                      8

#define GPIO_PORT_PWMHB                     gpioPortA
#define GPIO_PIN_PWMHB                      9
#define GPIO_PORT_PWMLB                     gpioPortA
#define GPIO_PIN_PWMLB                      10

#define GPIO_PORT_PWMHC                     gpioPortA
#define GPIO_PIN_PWMHC                      0
#define GPIO_PORT_PWMLC                     gpioPortB
#define GPIO_PIN_PWMLC                      2

#define GPIO_PORT_ENGATE                    gpioPortA
#define GPIO_PIN_ENGATE                     4

#define GPIO_PORT_VSENA                     gpioPortD
#define GPIO_PIN_VSENA                      8
#define GPIO_PORT_VSENB                     gpioPortC
#define GPIO_PIN_VSENB                      5
#define GPIO_PORT_VSENC                     gpioPortC
#define GPIO_PIN_VSENC                      7

#define GPIO_PORT_VPOT                      gpioPortD
#define GPIO_PIN_VPOT                       10

#define IADC_POS_INPUT                      iadcPosInputPortDPin10
#define IADC_INPUT_BUS                      CDBUSALLOC
#define IADC_INPUT_BUSALLOC                 GPIO_CDBUSALLOC_CDEVEN0_ADC0

// SPI IMU CS (USED FOR BUTTON)
#define GPIO_PORT_BUTTON                    gpioPortA
#define GPIO_PIN_BUTTON                     6

// SPI SCK (NOT USED)
#define GPIO_PORT_SPI_SCK                   gpioPortC
#define GPIO_PIN_SPI_SCK                    3

// SPI CS (NOT USED)
#define GPIO_PORT_SPI_CS_MOTOR              gpioPortC
#define GPIO_PIN_SPI_CS_MOTOR               8

#endif
