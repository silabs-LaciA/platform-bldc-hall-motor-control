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
#include "em_cmu.h"
#include "em_iadc.h"
#include "motor_pin_config.h"
#include "iadc.h"
#include "pwm.h"
#include "pid.h"

static volatile IADC_Result_t sample;
volatile bool iadcFlag = false;

/*******************************************************************************
 * @brief Initializes the IADC for potentiometer voltage measurement.
 *
 * Configures the IADC clock, VDD reference, input channel, oversampling, and
 * single-conversion-complete interrupt.
 ******************************************************************************/
void iadcInit(void)
{
  IADC_Init_t init = IADC_INIT_DEFAULT;
  IADC_AllConfigs_t initAllConfigs = IADC_ALLCONFIGS_DEFAULT;
  IADC_InitSingle_t initSingle = IADC_INITSINGLE_DEFAULT;
  IADC_SingleInput_t singleInput = IADC_SINGLEINPUT_DEFAULT;

  CMU_ClockEnable(cmuClock_IADC0, true);
  CMU_ClockEnable(cmuClock_GPIO, true);
  CMU_ClockSelectSet(cmuClock_IADCCLK, cmuSelect_FSRCO);

  init.srcClkPrescale = IADC_calcSrcClkPrescale(IADC0, CLK_SRC_ADC_FREQ, 0);
  init.warmup = iadcWarmupNormal;

  initAllConfigs.configs[0].reference = iadcCfgReferenceVddx;
  initAllConfigs.configs[0].vRef = 3300;
  initAllConfigs.configs[0].osrHighSpeed = iadcCfgOsrHighSpeed2x;
  initAllConfigs.configs[0].analogGain = iadcCfgAnalogGain1x;
  initAllConfigs.configs[0].adcClkPrescale =
    IADC_calcAdcClkPrescale(IADC0, CLK_ADC_FREQ, 0,
                            iadcCfgModeNormal, init.srcClkPrescale);

  singleInput.posInput = IADC_POS_INPUT;
  singleInput.negInput = iadcNegInputGnd;
  GPIO->IADC_INPUT_BUS |= IADC_INPUT_BUSALLOC;

  IADC_init(IADC0, &init, &initAllConfigs);
  IADC_initSingle(IADC0, &initSingle, &singleInput);

  IADC_clearInt(IADC0, _IADC_IF_MASK);
  IADC_enableInt(IADC0, IADC_IEN_SINGLEDONE);
  NVIC_ClearPendingIRQ(IADC_IRQn);
  NVIC_EnableIRQ(IADC_IRQn);
}

/*******************************************************************************
 * @brief Handles the IADC single-conversion-complete interrupt.
 *
 * Reads the conversion result, converts it to a duty-cycle percentage
 * with 0.1% resolution, and sets a flag to indicate that a new sample
 * is available.
 ******************************************************************************/
void IADC_IRQHandler(void)
{
  sample = IADC_pullSingleFifoResult(IADC0);
  pid.u = ((float)sample.data * 1000.0f) / 4095.0f;
  iadcFlag = true;
  IADC_clearInt(IADC0, IADC_IF_SINGLEDONE);
}
