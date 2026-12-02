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
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "sl_cli.h"
#include "sl_cli_arguments.h"
#include "sl_cli_instances.h"
#include "sl_cli_handles.h"
#include "sl_assert.h"
#include "cli.h"
#include "app.h"
#include "motor_config.h"
#include "speed.h"

static void rpm_cmd(const sl_cli_command_arg_t *arguments);
static void dir_cmd(const sl_cli_command_arg_t *arguments);
static void mode_cmd(const sl_cli_command_arg_t *arguments);
static void fw_cmd(const sl_cli_command_arg_t *arguments);
static void app_help_cmd(const sl_cli_command_arg_t *arguments);

static const sl_cli_command_info_t cmd_app_help =
  SL_CLI_COMMAND(app_help_cmd,
                 "Show app commands",
                 "",
                 { SL_CLI_ARG_END, });

static const sl_cli_command_info_t cmd_rpm =
  SL_CLI_COMMAND(rpm_cmd,
                 "Set motor speed (RPM)",
                 "<rpm>",
                 { SL_CLI_ARG_UINT32, SL_CLI_ARG_END, });

static const sl_cli_command_info_t cmd_dir =
  SL_CLI_COMMAND(dir_cmd,
                 "Set motor direction (0=FWD, 1=REV)",
                 "<0|1>",
                 { SL_CLI_ARG_UINT8, SL_CLI_ARG_END, });

static const sl_cli_command_info_t cmd_fw =
  SL_CLI_COMMAND(fw_cmd,
                 "Set operating mode (0=Normal, 1=Field weakening)",
                 "<0|1>",
                 { SL_CLI_ARG_UINT8, SL_CLI_ARG_END, });

static const sl_cli_command_info_t cmd_mode =
  SL_CLI_COMMAND(mode_cmd,
                 "Set control mode (0=Duty, 1=Speed)",
                 "<0|1>",
                 { SL_CLI_ARG_UINT8, SL_CLI_ARG_END, });

static sl_cli_command_entry_t cmd_table[] = {
  { "rpm", &cmd_rpm, false },
  { "dir", &cmd_dir, false },
  { "mode", &cmd_mode, false },
  { "fw", &cmd_fw, false },
  { "app_help", &cmd_app_help, false },
  { NULL, NULL, false }
};

static sl_cli_command_group_t cmd_group = {
  { NULL },
  false,
  cmd_table
};

/*******************************************************************************
 * @brief Handles the CLI command for setting the reference motor speed.
 *
 * @param[in] arguments - Pointer to the CLI command arguments containing the
 *                        reference speed in RPM.
 ******************************************************************************/
static void rpm_cmd(const sl_cli_command_arg_t *arguments)
{
  uint32_t rpm = sl_cli_get_argument_uint32(arguments, 0);

  uint32_t max_rpm =
    (operationMode == MOTOR_OPERATION_MODE_FIELD_WEAKENING)
    ? FW_MAX_RPM
    : NORMAL_MAX_RPM;

  if (rpm > max_rpm) {
    printf("Error: maximum speed in the current operating mode is %lu RPM\r\n",
           (unsigned long)max_rpm);
    return;
  }

  app_set_reference_rpm(rpm);

  printf("New reference speed set to: %lu RPM\r\n",
         (unsigned long)rpm);
}

/*******************************************************************************
 * @brief Handles the CLI command for setting the motor direction.
 *
 * Accepts 0 for forward rotation and 1 for reverse rotation.
 *
 * @param[in] arguments - Pointer to the CLI command arguments containing the
 *                        requested motor direction.
 ******************************************************************************/
static void dir_cmd(const sl_cli_command_arg_t *arguments)
{
  uint8_t dir = sl_cli_get_argument_uint8(arguments, 0);

  if ((dir != 0) && (dir != 1)) {
    printf("Error: direction must be 0 or 1 \r\n");
    return;
  }

  app_set_direction(dir);
  printf("Direction set to %u\r\n", dir);
}

/*******************************************************************************
 * @brief Handles the CLI command for setting the motor control mode.
 *
 * Accepts 0 for open-loop duty control and 1 for speed control.
 *
 * @param[in] arguments - Pointer to the CLI command arguments containing the
 *                        requested control mode.
 ******************************************************************************/
static void mode_cmd(const sl_cli_command_arg_t *arguments)
{
  uint8_t control_mode = sl_cli_get_argument_uint8(arguments, 0);

  if ((control_mode != 0) && (control_mode != 1)) {
    printf("Error: Control mode must be 0 or 1 \r\n");
    return;
  }

  app_set_control_mode(control_mode);
  printf("Control mode set to %u\r\n", control_mode);
}

/*******************************************************************************
 * @brief Handles the CLI command for selecting the motor operating mode.
 *
 * Accepts 0 for normal operation and 1 for field-weakening operation.
 *
 * @param[in] arguments - Pointer to the CLI command arguments containing the
 *                        requested operating mode.
 ******************************************************************************/
static void fw_cmd(const sl_cli_command_arg_t *arguments)
{
  uint8_t op_mode = sl_cli_get_argument_uint8(arguments, 0);

  if ((op_mode != 0U) && (op_mode != 1U)) {
    printf("Error: operating mode must be 0 or 1\r\n");
    return;
  }

  if (op_mode == MOTOR_OPERATION_MODE_NORMAL) {
    printf("Operating mode set to normal\r\n");
    if (rpm_reference_runtime > NORMAL_MAX_RPM) {
      rpm_reference_runtime = NORMAL_MAX_RPM;
    }
  } else {
    printf("Operating mode set to field weakening\r\n");
  }

  app_set_operation_mode(op_mode);
}

/*******************************************************************************
 * @brief Displays the available application CLI commands and their usage.
 *
 * @param[in] arguments - Pointer to the CLI command arguments. This parameter
 *                        is unused.
 ******************************************************************************/
static void app_help_cmd(const sl_cli_command_arg_t *arguments)
{
  (void)arguments;

  printf("Commands:\r\n");
  printf("  rpm  <rpm>   Set motor speed reference\r\n");
  printf("  dir  <0|1>   0=FWD, 1=REV\r\n");
  printf("  mode <0|1>   0=Duty, 1=Speed\r\n");
  printf("  fw   <0|1>   0=Normal, 1=Field weakening\r\n");
}

/*******************************************************************************
 * @brief Initializes the application CLI.
 *
 * Registers the application command group and indicates that the CLI is ready.
 ******************************************************************************/
void cli_app_init(void)
{
  bool status = sl_cli_command_add_command_group(sl_cli_CLI_VCOM_handle,
                                                 &cmd_group);
  EFM_ASSERT(status);

  printf("CLI ready.\r\n");
}
