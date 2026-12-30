#include "../include/a2core_early_platform.h"
int main(void) { struct a2core_boot_evidence e = {0}; return a2core_arm64_entry_is_eligible(&e); }
