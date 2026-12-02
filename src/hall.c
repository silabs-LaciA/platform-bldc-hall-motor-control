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
#include "app.h"
#include "em_gpio.h"
#include "motor_pin_config.h"
#include "hall.h"
#include "motor_config.h"

volatile uint8_t currHallState = 0;
volatile motor_dir_t direction = DIR_CCW;
volatile uint8_t currSector = 0;

/************************************************************************************
 * @brief Converts the current Hall-sensor state to a commutation sector.
 *
 * Determines the Hall-state index and applies the appropriate sector offset
 * according to the selected motor direction. Invalid Hall states are ignored.
 ***********************************************************************************/
void hallToSector(void)
{
  uint8_t hallIdx;

  switch ((hall_t) currHallState) {
    case HALL0:
      hallIdx = 0;
      break;
    case HALL1:
      hallIdx = 1;
      break;
    case HALL2:
      hallIdx = 2;
      break;
    case HALL3:
      hallIdx = 3;
      break;
    case HALL4:
      hallIdx = 4;
      break;
    case HALL5:
      hallIdx = 5;
      break;
    default:
      return;
  }

  if (operationMode == MOTOR_OPERATION_MODE_NORMAL) {
    if (direction == DIR_CW) {
      currSector = (hallIdx + NORMAL_CW_SECTOR_ADVANCE) % SECTOR_COUNT;
    } else {
      currSector = (hallIdx + NORMAL_CCW_SECTOR_ADVANCE) % SECTOR_COUNT;
    }
  } else {
    if (direction == DIR_CW) {
      currSector = (hallIdx + FW_CW_SECTOR_ADVANCE) % SECTOR_COUNT;
    } else {
      currSector = (hallIdx + FW_CCW_SECTOR_ADVANCE) % SECTOR_COUNT;
    }
  }
}

/*******************************************************************************
 * @brief Reads and stores the current Hall-sensor state.
 *
 * Reads the three Hall-sensor inputs and combines them into a three-bit value.
 ******************************************************************************/
void readHall(void)
{
  uint8_t hall1 = GPIO_PinInGet(GPIO_PORT_HALL_A, GPIO_PIN_HALL_A);
  uint8_t hall2 = GPIO_PinInGet(GPIO_PORT_HALL_B, GPIO_PIN_HALL_B);
  uint8_t hall3 = GPIO_PinInGet(GPIO_PORT_HALL_C, GPIO_PIN_HALL_C);
  currHallState = (hall1 << 2) | (hall2 << 1) | hall3;
}
