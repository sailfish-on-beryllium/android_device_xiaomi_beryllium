/*
 * Copyright (C) 2026 Jan Jasper de Kroon
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * Shim for the vendor qcrild.
 *
 * utils::convertCallV13ToV12 in libril-qc-hal-qmi.so copies
 * CallInfo.historyInfo with hidl_string::setToExternal(src, dst.size()),
 * and libhidl then aborts qcrild on CHECK(data[size] == '\0') when an IMS
 * call is diverted. This interposes setToExternal and passes the real
 * length only in that case; every other call goes through unchanged.
 */

#define _GNU_SOURCE
#include <dlfcn.h>
#include <stddef.h>
#include <string.h>

#include <android/log.h>

#define SET_TO_EXTERNAL "_ZN7android8hardware11hidl_string13setToExternalEPKcm"

typedef void (*set_to_external_fn)(void *self, const char *data, size_t size);

static set_to_external_fn real_set_to_external;

void shim_set_to_external(void *self, const char *data, size_t size)
        __asm__(SET_TO_EXTERNAL);

__attribute__((visibility("default")))
void shim_set_to_external(void *self, const char *data, size_t size)
{
    if (!real_set_to_external)
        real_set_to_external = (set_to_external_fn) dlsym(RTLD_NEXT, SET_TO_EXTERNAL);

    if (data && data[size] != '\0') {
        size_t len = strlen(data);
        __android_log_print(ANDROID_LOG_WARN, "hidlshim",
                "setToExternal: size %zu not NUL-terminated, using strlen %zu",
                size, len);
        size = len;
    }

    real_set_to_external(self, data, size);
}
