/*
 * pwrmon
 * Copyright (c) 2026 - Talha "tal" Ijaz
 * Licensed under the GNU General Public License v3.0. See LICENSE file in the project root.
 * https://github.com/Talha-Ijaz-Qureshi/pwrmon
 */

#ifndef PWRMON_UI_H
#define PWRMON_UI_H

#include <stdbool.h>
#include "battery.h"
#include "cpu.h"
#include "gpu.h"
#include "npu.h"
#include "rapl.h"

void uiEnter(void);
void uiExit(void);
void renderer(const RaplState *rapl, double dt, const GpuInfo *gpu, const BatteryInfo *bat, const CpuState *cpu, const NpuState *npu, bool tui);

#endif
