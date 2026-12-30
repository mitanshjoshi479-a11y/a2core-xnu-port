/*
 * A2 Core / Exynos 7870 platform contract — DESIGN ONLY.
 *
 * This is intentionally standalone and is NOT an XNU header or a drop-in
 * platform implementation. Values must be populated from verified evidence.
 */
#ifndef A2CORE_PLATFORM_CONTRACT_H
#define A2CORE_PLATFORM_CONTRACT_H

#include <stdint.h>

#define A2CORE_PLATFORM_CONTRACT_VERSION 15u

enum a2core_evidence_state {
    A2CORE_UNKNOWN = 0,
    A2CORE_SOURCE_EVIDENCE = 1,
    A2CORE_DEVICE_VERIFIED = 2
};

struct a2core_memory_region {
    uint64_t base;
    uint64_t size;
    uint32_t evidence;
};

struct a2core_boot_contract {
    uint64_t kernel_entry;
    uint64_t device_tree_address;
    uint64_t device_tree_size;
    uint32_t cpu_exception_level;
    uint32_t mmu_enabled;
    uint32_t cache_state_known;
    uint32_t evidence;
};

struct a2core_early_services {
    uint64_t uart_register_base;   /* zero until verified */
    uint64_t timer_frequency_hz;   /* zero until verified */
    uint32_t gic_version;          /* zero until verified */
    uint32_t uart_evidence;
    uint32_t timer_evidence;
    uint32_t gic_evidence;
};

#endif
