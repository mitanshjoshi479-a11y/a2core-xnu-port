#include "../platform/a2core_platform_profile.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
 const struct a2core_platform_profile *p=a2core_get_platform_profile();
 assert(p && p->ram_base==UINT64_C(0x40000000));
 assert(p->ram_size==UINT64_C(0x3f200000));
 assert(p->display_width==540 && p->display_height==960);
 assert(p->framebuffer_base==UINT64_C(0x67000000));
 assert(p->touch_i2c_base==UINT64_C(0x13890000));
 assert(p->touch_i2c_address==0x4b && p->touch_i2c_hz==400000);
 assert(p->touch_max_x==539 && p->touch_max_y==959);
 assert(!A2CORE_BOOT_ABI_VERIFIED && !A2CORE_XNU_PLATFORM_VERIFIED);
 assert(!A2CORE_TOUCH_F12_LAYOUT_VERIFIED && !A2CORE_EINT_GIC_ROUTE_VERIFIED);
 assert(!A2CORE_DSI_PANEL_INIT_VERIFIED);
 puts("A2 Core platform profile tests: PASS");
 return 0;
}
