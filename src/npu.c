/*
 * pwrmon
 * Copyright (C) 2026 - Talha "tal" Ijaz
 * Licensed under the GNU General Public License v3.0.
 */

#define _POSIX_C_SOURCE 200809L

#include "npu.h"
#include "sysfs.h"
#include <glob.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static double monotonicSeconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1000000000.0;
}

static bool readNpuText(const NpuState *npu, const char *name, char *out, size_t size, const char *fallback) {
    char path[512];
    snprintf(path, sizeof(path), "%s/%s", npu->devDir, name);

    if (readText(path, out, size) && out[0] != '\0') {
        return true;
    }

    if (fallback) {
        snprintf(out, size, "%s", fallback);
        return false;
    }

    out[0] = '\0';
    return false;
}

static bool readNpuCounter(const NpuState *npu, uint64_t *out) {
    char path[512];
    long long value;

    snprintf(path, sizeof(path), "%s/npu_busy_time_us", npu->devDir);
    if (!readInt(path, &value) || value < 0) {
        return false;
    }

    *out = (uint64_t)value;
    return true;
}

static void updateNpuUtil(NpuState *npu) {
    double now = monotonicSeconds();
    if (npu->haveSample && now - npu->prevSampleSeconds < 1.0) return;

    uint64_t busy;
    if (!readNpuCounter(npu, &busy)) {
        npu->hasUtil = false;
        npu->haveSample = false;
        return;
    }

    if (npu->haveSample && now > npu->prevSampleSeconds && busy >= npu->prevBusyUs) {
        double elapsedUs = (now - npu->prevSampleSeconds) * 1000000.0;
        double util = 100.0 * (double)(busy - npu->prevBusyUs) / elapsedUs;
        npu->util = util > 100.0 ? 100.0 : util;
        npu->hasUtil = true;
    } else {
        npu->util = 0.0;
        npu->hasUtil = false;
    }

    npu->prevBusyUs = busy;
    npu->prevSampleSeconds = now;
    npu->haveSample = true;
}

void npuInit(NpuState *npu) {
    memset(npu, 0, sizeof(*npu));
    glob_t matches = {0};
    if (glob("/sys/class/accel/accel*/device", 0, NULL, &matches) != 0)
        return;

    for (size_t i = 0; i < matches.gl_pathc; i++) {
        const char *dir = matches.gl_pathv[i];
        char driverPath[512];
        char driver[64];

        snprintf(driverPath, sizeof(driverPath), "%s/driver", dir);
        readLinkName(driverPath, driver, sizeof(driver), "unknown");

        if (strcmp(driver, "intel_vpu") == 0) {
            npu->found = true;
            snprintf(npu->devDir, sizeof(npu->devDir), "%s", dir);
            snprintf(npu->driver, sizeof(npu->driver), "%s", driver);
            break;
        }
    }

    globfree(&matches);

    if (!npu->found) return;

    readNpuText(npu, "freq/hw_min_freq", npu->min, sizeof(npu->min), "?");
    readNpuText(npu, "freq/hw_max_freq", npu->max, sizeof(npu->max), "?");
    readNpuText(npu, "freq/hw_efficient_freq", npu->efficient, sizeof(npu->efficient), "?");

    snprintf(npu->cur, sizeof(npu->cur), "?");

    if (readNpuCounter(npu, &npu->prevBusyUs)) {
        npu->prevSampleSeconds = monotonicSeconds();
        npu->haveSample = true;
    }

}

void npuRead(NpuState *npu) {
    if (!npu->found) return;

    bool current = readNpuText(npu, "freq/current_freq", npu->cur, sizeof(npu->cur), NULL);
    if (!current) {
        current = readNpuText(npu, "npu_current_frequency_mhz", npu->cur, sizeof(npu->cur), NULL);
    }

    npu->hasFreq = current;
    if (!current) {
        snprintf(npu->cur, sizeof(npu->cur), "?");
    }

    updateNpuUtil(npu);
}
