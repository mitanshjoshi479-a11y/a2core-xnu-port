#ifndef A2CORE_PLATFORM_SERVICES_H
#define A2CORE_PLATFORM_SERVICES_H

#include <stdint.h>

struct a2core_phys_range {
    uint64_t base;
    uint64_t size;
    uint32_t usable;
};

struct a2core_console_ops {
    int (*init)(void);
    int (*putc)(char value);
};

struct a2core_timer_ops {
    int (*read_counter)(uint64_t *value);
    int (*get_frequency)(uint64_t *frequency);
};

struct a2core_irq_ops {
    int (*init)(void);
    int (*enable)(uint32_t irq);
    int (*acknowledge)(uint32_t *irq);
    int (*end)(uint32_t irq);
};

#endif
