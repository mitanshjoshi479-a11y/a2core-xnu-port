#ifndef A2CORE_PLATFORM_PROFILE_H
#define A2CORE_PLATFORM_PROFILE_H
#include <stdint.h>

/* Source-derived from upstream Linux DTS; not a validated XNU platform port. */
#define A2CORE_RAM_BASE UINT64_C(0x40000000)
#define A2CORE_RAM_SIZE UINT64_C(0x3f200000)
#define A2CORE_DISPLAY_WIDTH 540u
#define A2CORE_DISPLAY_HEIGHT 960u
#define A2CORE_DISPLAY_FB_BASE UINT64_C(0x67000000)
#define A2CORE_TOUCH_I2C_BASE UINT64_C(0x13890000)
#define A2CORE_TOUCH_I2C_ADDRESS 0x4bu
#define A2CORE_TOUCH_I2C_MAX_HZ 400000u
#define A2CORE_TOUCH_IRQ_GPIO_BANK "GPA0"
#define A2CORE_TOUCH_IRQ_GPIO_LINE 6u
#define A2CORE_TOUCH_IRQ_ACTIVE_LOW 1u
#define A2CORE_TOUCH_MAX_X 539u
#define A2CORE_TOUCH_MAX_Y 959u
#define A2CORE_TOUCH_VDD_UV 2800000u

/* Keep unknowns explicit: do not infer these from the Linux DTS. */
#define A2CORE_BOOT_ABI_VERIFIED 0
#define A2CORE_XNU_PLATFORM_VERIFIED 0
#define A2CORE_TOUCH_F12_LAYOUT_VERIFIED 0
#define A2CORE_EINT_GIC_ROUTE_VERIFIED 0
#define A2CORE_DSI_PANEL_INIT_VERIFIED 0

struct a2core_platform_profile {
    uint64_t ram_base, ram_size, framebuffer_base, touch_i2c_base;
    uint32_t display_width, display_height, touch_i2c_hz;
    uint16_t touch_i2c_address, touch_max_x, touch_max_y;
};
const struct a2core_platform_profile *a2core_get_platform_profile(void);
#endif
