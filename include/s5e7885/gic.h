#ifndef _S5E7885_GIC_H_
#define _S5E7885_GIC_H_

// GICv2 registers
#define GICD_BASE           0x12301000
#define GICC_BASE           0x12302000
#define GICD_ISACTIVER0     (GICD_BASE + 0x0300)
#define GICD_ITARGETSR0     (GICD_BASE + 0x0800)
#define GICD_CPENDSGIR1     (GICD_BASE + 0x0F14)
#define GICC_EOIR           (GICC_BASE + 0x0010)

#endif /* _S5E7885_GIC_H_ */
