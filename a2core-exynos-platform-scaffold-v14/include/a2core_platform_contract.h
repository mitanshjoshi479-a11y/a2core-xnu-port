/*
 * Standalone A2 Core platform contract scaffold.
 * Not an XNU header and not a hardware driver.
 */
#ifndef A2CORE_PLATFORM_CONTRACT_H
#define A2CORE_PLATFORM_CONTRACT_H
#include <stdint.h>

#define A2CORE_RAM_BASE       UINT64_C(0x40000000)
#define A2CORE_RAM_DT_SIZE    UINT64_C(0x3f200000)
#define A2CORE_FB_BASE        UINT64_C(0x67000000)
#define A2CORE_FB_WIDTH       540u
#define A2CORE_FB_HEIGHT      960u
#define A2CORE_FB_BYTES       (A2CORE_FB_WIDTH * A2CORE_FB_HEIGHT * 4u)
#define A2CORE_I2C6_BASE      UINT64_C(0x13890000)
#define A2CORE_TOUCH_I2C_ADDR 0x4bu
#define A2CORE_TOUCH_MAX_X    539u
#define A2CORE_TOUCH_MAX_Y    959u

#define A2CORE_I2C_IICCON     0x00u
#define A2CORE_I2C_IICSTAT    0x04u
#define A2CORE_I2C_IICADD     0x08u
#define A2CORE_I2C_IICDS      0x0cu
#define A2CORE_I2C_IICLC      0x10u

typedef enum {
    A2CORE_EVIDENCE_UNKNOWN = 0,
    A2CORE_EVIDENCE_SOURCE_DERIVED,
    A2CORE_EVIDENCE_TARGET_VERIFIED
} a2core_evidence_level_t;

typedef struct {
    uint64_t base;
    uint64_t size;
    a2core_evidence_level_t evidence;
} a2core_region_t;

typedef struct {
    a2core_region_t ram, framebuffer, i2c6;
    uint32_t display_width, display_height, touch_i2c_address;
    a2core_evidence_level_t boot_handoff_evidence;
    a2core_evidence_level_t interrupt_map_evidence;
    a2core_evidence_level_t console_evidence;
} a2core_platform_description_t;

/* Validate the real bootloader handoff before consuming any address. */
#endif
