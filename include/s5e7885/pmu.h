/**
  Copyright (c) 2015 Samsung Electronics Co., Ltd.

  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License version 2 as
  published by the Free Software Foundation.
**/

#ifndef _PMU_H_
#define _PMU_H_

//
// PMU Base
//
#define PMU_BASE                        0x11C80000

//
// PMU Register Offsets
//
#define SWRESET                         0x0400
#define PS_HOLD_CONTROL                 0x330C

// Physical CPU power banks
#define CPU0_STATUS                     0x2004
#define CPU0_OPTION                     0x2008
#define CPU_BANK_STRIDE                 0x0080
#define CPU_STATUS_POWER_MASK           0x000F
#define ENABLE_AUTO_WAKEUP_INT_REQ      (1 << 8)

//
// PS_HOLD_CONTROL Register Bits
//
#define PS_HOLD_LOW                    (1 << 8)

#endif /* _PMU_H_ */
