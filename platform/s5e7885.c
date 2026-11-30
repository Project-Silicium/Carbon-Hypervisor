/**
  Copyright (c) 2015 Samsung Electronics Co., Ltd.

  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License version 2 as
  published by the Free Software Foundation.
**/

#include <stdint.h>

#include <memory.h>
#include <pmu.h>
#include <gic.h>
#include <psci_trampoline.h>

//
// Core MPIDRs
//
static uint64_t platform_core_mpidr[] = {
  0x100, 0x101, 0x102, 0x103, 0x200, 0x201, // Cluster 0
  0x000, 0x001                              // Cluster 1
};

void
platform_get_mpidr (
  uint64_t **core_mpidr,
  uint8_t   *core_count)
{
  // Pass Core MPIDR Array
  *core_mpidr = platform_core_mpidr;
  *core_count = sizeof (platform_core_mpidr) / sizeof ((platform_core_mpidr)[0]);
}

void
platform_power_off (void)
{
  uint32_t ps_hold = 0;

  // Set PS_HOLD Low
  ps_hold  = readl (PMU_BASE + PS_HOLD_CONTROL);
  ps_hold &= ~PS_HOLD_LOW;
  writel (ps_hold, PMU_BASE + PS_HOLD_CONTROL);
}

void
platform_reboot (void)
{
  // Do S/W Reset
  writel (0x1, PMU_BASE + SWRESET);
}

int
platform_secondary_handoff (uint32_t *code)
{
  uint32_t mask = readl (GICD_ITARGETSR0) & 0xFF; // Caller's GIC target bit.
  uint32_t sender;
  volatile uint32_t *instructions = code;

  if (mask == 0 || (mask & (mask - 1)) != 0) {
    return -1;
  }
  sender = (uint32_t)__builtin_ctz (mask);

  instructions[0]  = MOVZ (16, GICD_ISACTIVER0 & 0xFFFF, 0);
  instructions[1]  = MOVK (16, GICD_ISACTIVER0 >> 16, 1);
  instructions[2]  = LDR_W (17, 16);
  instructions[3]  = TBZ (17, 6, 5);
  instructions[4]  = MOVZ (16, GICC_EOIR & 0xFFFF, 0);
  instructions[5]  = MOVK (16, GICC_EOIR >> 16, 1);
  instructions[6]  = MOVZ (17, (sender << 10) | 6, 0);
  instructions[7]  = STR_W (17, 16);
  instructions[8]  = MOVZ (16, GICD_CPENDSGIR1 & 0xFFFF, 0);
  instructions[9]  = MOVK (16, GICD_CPENDSGIR1 >> 16, 1); // SGI6 is byte2.
  instructions[10] = MOVZ (17, 1 << sender, 1);           // Only CPU_ON caller's source.
  instructions[11] = STR_W (17, 16);                      // Preserve other SGIs and senders.
  instructions[12] = DSB_SY;                              // Wait for memory to commit.

  return 13;
}

void
platform_main (void)
{
  for (uint32_t bank = 0; bank < 8; bank++) {
    uintptr_t status = PMU_BASE + CPU0_STATUS + bank * CPU_BANK_STRIDE;
    uintptr_t option = PMU_BASE + CPU0_OPTION + bank * CPU_BANK_STRIDE;

    if ((readl (status) & CPU_STATUS_POWER_MASK) == 0) {
      uint32_t value = readl (option);

      if ((value & ENABLE_AUTO_WAKEUP_INT_REQ) != 0) {
        writel (value & ~ENABLE_AUTO_WAKEUP_INT_REQ, option);
      }
    }
  }

  __asm__ volatile ("dsb sy" ::: "memory");
}
