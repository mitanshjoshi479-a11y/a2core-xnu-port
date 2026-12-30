#include "a2core_platform_profile.h"
static const struct a2core_platform_profile p = {
 .ram_base=A2CORE_RAM_BASE, .ram_size=A2CORE_RAM_SIZE,
 .framebuffer_base=A2CORE_DISPLAY_FB_BASE,
 .touch_i2c_base=A2CORE_TOUCH_I2C_BASE,
 .display_width=A2CORE_DISPLAY_WIDTH, .display_height=A2CORE_DISPLAY_HEIGHT,
 .touch_i2c_hz=A2CORE_TOUCH_I2C_MAX_HZ,
 .touch_i2c_address=A2CORE_TOUCH_I2C_ADDRESS,
 .touch_max_x=A2CORE_TOUCH_MAX_X, .touch_max_y=A2CORE_TOUCH_MAX_Y
};
const struct a2core_platform_profile *a2core_get_platform_profile(void) { return &p; }
