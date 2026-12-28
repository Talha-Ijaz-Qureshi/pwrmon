/*
 * pwrmon
 * Copyright (c) 2026 - Talha "tal" Ijaz
 * Licensed under the GNU General Public License v3.0. See LICENSE file in the project root.
 * https://github.com/Talha-Ijaz-Qureshi/pwrmon
 */

#ifndef PWRMON_SYSFS_H
#define PWRMON_SYSFS_H
#include <stdbool.h>
#include <stddef.h>

bool readText(const char *path, char *out, size_t sz);
/* for fall back purposes */
void readTextOr(const char *path, char *out, size_t sz, const char *fallback);
bool readInt(const char *path, long long *out);
void readLinkName(const char *linkPath, char *out, size_t sz, const char *fallback);

#endif
