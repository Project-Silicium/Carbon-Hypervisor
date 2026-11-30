#ifndef _PSCI_TRAMPOLINE_H_
#define _PSCI_TRAMPOLINE_H_

#include <stdint.h>
#include <stdbool.h>

#define PSCI_TRAMPOLINE_SIZE 128

//
// AARCH64 Instruction Bases
//
#define MOVZ_BASE   0xD2800000
#define MOVK_BASE   0xF2800000
#define BR_BASE     0xD61F0000
#define LDR_W_BASE  0xB9400000
#define STR_W_BASE  0xB9000000
#define TBZ_BASE    0x36000000
#define DSB_SY      0xD5033F9F

//
// AARCH64 Instruction Macros
//
#define MOVZ(rd, imm16, hw)  (MOVZ_BASE | ((uint32_t)(hw) << 21) | ((uint32_t)(imm16) << 5) | (uint32_t)(rd))
#define MOVK(rd, imm16, hw)  (MOVK_BASE | ((uint32_t)(hw) << 21) | ((uint32_t)(imm16) << 5) | (uint32_t)(rd))
#define BR(rn)               (BR_BASE   | ((uint32_t)(rn) << 5))

#define LDR_W(rt, rn)        (LDR_W_BASE | (((uint32_t)(rn) & 0x1F) << 5) | ((uint32_t)(rt) & 0x1F))
#define STR_W(rt, rn)        (STR_W_BASE | (((uint32_t)(rn) & 0x1F) << 5) | ((uint32_t)(rt) & 0x1F))

#define TBZ(rt, bit, offset) (TBZ_BASE | (((uint32_t)(bit) & 0x20) << 26) | (((uint32_t)(bit) & 0x1F) << 19) | \
                             (((uint32_t)(offset) & 0x3FFF) << 5) | ((uint32_t)(rt) & 0x1F))
//
// Functions
//
bool
generate_trampoline (
  uint64_t *location,
  uint64_t  entry_point,
  uint64_t  context_id
  );

#endif /* _PSCI_TRAMPOLINE_H_ */
