#pragma once
#include <stdint.h>

enum { K_READ, K_SET_MHZ, K_RESTORE };
typedef struct {
    uint32_t op, mhz, core, ok;
    uint64_t stock, before, after, cofvid;
} __attribute__((aligned(64))) KReq;

int kernel_probe(uint64_t old_stock, uint64_t old_written, uint64_t *stock_raw);
int kernel_apply_frequency(uint32_t target_mhz);
int kernel_restore(void);
unsigned kernel_mask(void);
int kernel_hw_mhz(void);
int msr_mhz(uint64_t v);
