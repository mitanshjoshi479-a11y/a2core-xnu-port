/*
 * A2 Core early platform boundary — design interface, not an XNU drop-in.
 * Hardware fields remain zero/unknown until independently verified.
 */
#ifndef A2CORE_EARLY_PLATFORM_H
#define A2CORE_EARLY_PLATFORM_H

#include <stdint.h>

enum a2core_boot_state {
    A2CORE_BOOT_UNKNOWN = 0,
    A2CORE_BOOT_AARCH32,
    A2CORE_BOOT_AARCH64
};

enum a2core_exception_level {
    A2CORE_EL_UNKNOWN = 0,
    A2CORE_EL1 = 1,
    A2CORE_EL2 = 2,
    A2CORE_EL3 = 3
};

struct a2core_boot_evidence {
    enum a2core_boot_state execution_state;
    enum a2core_exception_level exception_level;
    uint64_t kernel_entry;
    uint64_t fdt_address;
    uint64_t fdt_size;
    uint64_t ram_base;
    uint64_t ram_size;
    uint8_t mmu_state_known;
    uint8_t cache_state_known;
    uint8_t source_is_authoritative;
};

struct a2core_platform_ops {
    int (*console_init)(void);
    int (*timer_init)(uint64_t *frequency_hz);
    int (*interrupt_controller_init)(uint32_t *gic_version);
    int (*memory_map_validate)(uint64_t base, uint64_t size);
};

/* Returns non-zero only when the evidence is sufficient for ARM64 entry. */
static inline int
a2core_arm64_entry_is_eligible(const struct a2core_boot_evidence *e)
{
    if (e == 0) return 0;
    if (e->execution_state != A2CORE_BOOT_AARCH64) return 0;
    if (e->exception_level != A2CORE_EL1 &&
        e->exception_level != A2CORE_EL2) return 0;
    if (e->kernel_entry == 0 || e->ram_size == 0) return 0;
    if (!e->mmu_state_known || !e->cache_state_known) return 0;
    if (!e->source_is_authoritative) return 0;
    return 1;
}

#endif
