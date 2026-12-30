/*
 * pwrmon
 * Copyright (C) 2026 - Talha "tal" Ijaz
 * Licensed under the GNU General Public License v3.0.
 */

#ifndef PWRMON_NPU_H
#define PWRMON_NPU_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool found;
    bool hasFreq;
    bool hasUtil;
    bool haveSample;
    char devDir[256];
    char driver[64];
    char cur[16];
    char min[16];
    char max[16];
    char efficient[16];
    double util;
    uint64_t prevBusyUs;
    double prevSampleSeconds;
} NpuState;

void npuInit(NpuState *npu);
void npuRead(NpuState *npu);

#endif
