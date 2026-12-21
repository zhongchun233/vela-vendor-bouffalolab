/****************************************************************************
 * vendor/bouffalolab/chips/bl618dg/bl618dg_systemreset.c
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <sys/param.h>

#include <nuttx/arch.h>

#include "bl618dg_systemreset.h"
#include "bl618dg_wdt.h"

#include "bl618dg_sdk.h"
#include "bl618dg_glb.h"
#include "bl618dg_lp.h"
#include "bl618dg_sys.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#ifdef CONFIG_BOARDCTL_RESET_CAUSE
/* The SDK stores its reset reason in reset_keep in HBN RAM.
 * The check value is RST_REASON_CHK_VAL in bl618dg_sys.c.
 */

#define BL618DG_RESET_KEEP \
  (&((iot2lp_para_t *)IOT2LP_PARA_ADDR)->reset_keep)
#define BL618DG_RESET_KEEP_CHK       0xbf1ba55au
#endif

/****************************************************************************
 * Private Data
 ****************************************************************************/

#ifdef CONFIG_BOARDCTL_RESET_CAUSE
static enum bl618dg_reset_reason_e g_bl618dg_reset_reason =
  BL618DG_RESET_POWER_ON;

/* SDK BL_RST_REASON_E codes stored in reset_keep. */

static const uint8_t g_bl618dg_reset_keep_code[] =
{
  [BL618DG_RESET_POWER_ON] = BL_RST_POWER_ON,
  [BL618DG_RESET_WATCHDOG] = BL_RST_WATCHDOG,
  [BL618DG_RESET_FATAL]    = BL_RST_FATAL_EXCEPTION,
  [BL618DG_RESET_SOFTWARE] = BL_RST_SOFTWARE,
};
#endif

/****************************************************************************
 * Public Functions
 ****************************************************************************/

#ifdef CONFIG_BOARDCTL_RESET_CAUSE
/****************************************************************************
 * Name: bl618dg_reset_reason_initialize
 *
 * Description:
 *   Determine the reset reason at boot. Use a mapped reset_keep reason
 *   with a valid check word, otherwise check and clear the watchdog status.
 *   Invalidate reset_keep in either case. Default to power-on reset.
 *
 * Input Parameters:
 *   None
 *
 * Returned Value:
 *   None
 *
 ****************************************************************************/

void bl618dg_reset_reason_initialize(void)
{
  uint32_t saved = BL618DG_RESET_KEEP->reset_reason;
  bool valid = (saved ^ BL618DG_RESET_KEEP_CHK) ==
               BL618DG_RESET_KEEP->reset_reason_chk;
  uint32_t timer_status;
  unsigned int reason;
  bool aon_watchdog;

  for (reason = 0; valid && reason < nitems(g_bl618dg_reset_keep_code);
       reason++)
    {
      if (g_bl618dg_reset_keep_code[reason] == saved)
        {
          break;
        }
    }

  BL618DG_RESET_KEEP->reset_reason = BL_RST_POWER_ON;
  BL618DG_RESET_KEEP->reset_reason_chk = BL_RST_POWER_ON;

  if (valid && reason < nitems(g_bl618dg_reset_keep_code))
    {
      g_bl618dg_reset_reason = (enum bl618dg_reset_reason_e)reason;
    }
  else
    {
      timer_status = getreg32(TIMER_BASE + TIMER_WSR_OFFSET);
      aon_watchdog = AON_Wdg_Status_Get() == SET;

      if (aon_watchdog || (timer_status & TIMER_WTS) != 0)
        {
          g_bl618dg_reset_reason = BL618DG_RESET_WATCHDOG;
        }

      /* WDT status is sticky until cleared with the access key. */

      putreg16(BL618DG_WDT_ACCESS_KEY1, TIMER_BASE + TIMER_WFAR_OFFSET);
      putreg16(BL618DG_WDT_ACCESS_KEY2, TIMER_BASE + TIMER_WSAR_OFFSET);
      putreg32(timer_status & ~TIMER_WTS, TIMER_BASE + TIMER_WSR_OFFSET);

      if (aon_watchdog)
        {
          AON_Wdg_Status_Clear();
        }
    }
}

/****************************************************************************
 * Name: bl618dg_reset_reason_set
 *
 * Description:
 *   Record the SDK reset reason and check word in HBN RAM.
 *
 * Input Parameters:
 *   reason - Reset reason to record
 *
 ****************************************************************************/

void bl618dg_reset_reason_set(enum bl618dg_reset_reason_e reason)
{
  uint32_t code;

  DEBUGASSERT(reason < nitems(g_bl618dg_reset_keep_code));
  code = g_bl618dg_reset_keep_code[reason];
  BL618DG_RESET_KEEP->reset_reason = code;
  BL618DG_RESET_KEEP->reset_reason_chk = code ^ BL618DG_RESET_KEEP_CHK;
}

/****************************************************************************
 * Name: bl618dg_reset_reason_get
 *
 * Description:
 *   Return the reset reason determined at boot by
 *   bl618dg_reset_reason_initialize().
 *
 ****************************************************************************/

enum bl618dg_reset_reason_e bl618dg_reset_reason_get(void)
{
  return g_bl618dg_reset_reason;
}
#endif

/****************************************************************************
 * Name: up_systemreset
 *
 * Description:
 *   Switch the 32K clock to RC, wait 1 ms and power off the 32K crystal.
 *   Disable interrupts, software-reset the wireless blocks, wait 10 ms
 *   and trigger a software power-on reset.
 *
 * Returned Value:
 *   Does not return.
 *
 ****************************************************************************/

void up_systemreset(void)
{
  HBN_32K_Sel(HBN_32K_RC);
  up_mdelay(1);
  AON_Power_Off_Xtal_32K();

  up_irq_save();

  GLB_AHB_MCU_Software_Reset(GLB_AHB_MCU_SW_WIFI);
  GLB_AHB_MCU_Software_Reset(GLB_AHB_MCU_SW_BTDM);
  GLB_AHB_MCU_Software_Reset(GLB_AHB_MCU_SW_ZIGBEE);
  GLB_AHB_MCU_Software_Reset(GLB_AHB_MCU_SW_BLE2);
  GLB_AHB_MCU_Software_Reset(GLB_AHB_MCU_SW_ZIGBEE2);

  up_mdelay(10);
  GLB_SW_POR_Reset();

  for (; ; )
    {
    }
}
