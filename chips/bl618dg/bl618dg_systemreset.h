/****************************************************************************
 * vendor/bouffalolab/chips/bl618dg/bl618dg_systemreset.h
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

#ifndef __VENDOR_BOUFFALOLAB_CHIPS_BL618DG_BL618DG_SYSTEMRESET_H
#define __VENDOR_BOUFFALOLAB_CHIPS_BL618DG_BL618DG_SYSTEMRESET_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

/****************************************************************************
 * Public Types
 ****************************************************************************/

enum bl618dg_reset_reason_e
{
  BL618DG_RESET_POWER_ON = 0,
  BL618DG_RESET_WATCHDOG,
  BL618DG_RESET_FATAL,
  BL618DG_RESET_SOFTWARE,
};

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef CONFIG_BOARDCTL_RESET_CAUSE

/****************************************************************************
 * Name: bl618dg_reset_reason_initialize
 *
 * Description:
 *   Determine and save the reset reason before WDT0 is configured.
 *
 ****************************************************************************/

void bl618dg_reset_reason_initialize(void);

/****************************************************************************
 * Name: bl618dg_reset_reason_set
 *
 * Description:
 *   Record the reset reason for the next boot.
 *
 * Input Parameters:
 *   reason - Reset reason to record
 *
 ****************************************************************************/

void bl618dg_reset_reason_set(enum bl618dg_reset_reason_e reason);

/****************************************************************************
 * Name: bl618dg_reset_reason_get
 *
 * Description:
 *   Return the reset reason determined at boot by
 *   bl618dg_reset_reason_initialize().
 *
 ****************************************************************************/

enum bl618dg_reset_reason_e bl618dg_reset_reason_get(void);

#endif

#endif /* __VENDOR_BOUFFALOLAB_CHIPS_BL618DG_BL618DG_SYSTEMRESET_H */
