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
#ifndef HALL_H
#define HALL_H
#include <stdint.h>

typedef enum {
  DIR_CW = 0,
  DIR_CCW = 1
} motor_dir_t;

typedef enum {
  HALL0 = 0b010,
  HALL1 = 0b011,
  HALL2 = 0b001,
  HALL3 = 0b101,
  HALL4 = 0b100,
  HALL5 = 0b110
} hall_t;

extern volatile uint8_t currHallState;
extern volatile motor_dir_t  direction;
extern volatile uint8_t currSector;

/*******************************************************************************
 * @brief Converts the current Hall-sensor state to a commutation sector.
 *
 * Determines the Hall-state index and applies the appropriate sector offset
 * according to the selected motor direction. Invalid Hall states are ignored.
 ******************************************************************************/
void hallToSector(void);

/*******************************************************************************
 * @brief Reads and stores the current Hall-sensor state.
 *
 * Reads the three Hall-sensor inputs and combines them into a three-bit value.
 ******************************************************************************/
void readHall(void);

#endif
