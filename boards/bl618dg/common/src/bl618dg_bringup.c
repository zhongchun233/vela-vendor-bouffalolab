/****************************************************************************
 * vendor/bouffalolab/boards/bl618dg/common/src/bl618dg_bringup.c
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

#include <sys/types.h>
#include <syslog.h>

#include "bl618dg_board_common.h"
#include "bl618dg_systemreset.h"

#ifdef CONFIG_BL618DG_WDT
#  include "bl618dg_wdt.h"
#endif

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: bl618dg_bringup
 *
 * Description:
 *   Complete board initialization for NSH. UART0 is registered by the
 *   architecture serial hook and the ROMFS is mounted by NSH. Read the
 *   reset cause before WDT0 registration.
 *
 * Returned Value:
 *   Zero (OK). A watchdog registration failure is logged.
 *
 ****************************************************************************/

int bl618dg_bringup(void)
{
#ifdef CONFIG_BL618DG_WDT
  int ret;
#endif

#ifdef CONFIG_BOARDCTL_RESET_CAUSE
  bl618dg_reset_reason_initialize();
#endif

#ifdef CONFIG_BL618DG_WDT
  ret = bl618dg_wdt_initialize("/dev/watchdog0");
  if (ret < 0)
    {
      syslog(LOG_ERR, "ERROR: Failed to initialize watchdog driver: %d\n",
             ret);
    }
#endif

  return OK;
}
