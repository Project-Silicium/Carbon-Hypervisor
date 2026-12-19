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
#define PMU_BASE                              0x14060000

//
// PMU Register Offsets
//
#define SWRESET                               0x0400
#define CPU_QCH_CLUSTER1_NONCPU_SYS_PWR_REG   0x1088
#define PS_HOLD_CONTROL                       0x330C

//
// CPU_QCH_CLUSTER1_NONCPU_SYS_PWR_REG Register Bits
//
#define CLUSTER1_NONCPU_SYS_PWR_REG_MASK      (0xFF << 24)
#define CLUSTER1_NONCPU_SYS_PWR_REG_VALUE     (0x8D << 24)

//
// PS_HOLD_CONTROL Register Bits
//
#define PS_HOLD_LOW                           (1 << 8)

#endif /* _PMU_H_ */
