#pragma once
typedef unsigned short u_short;
typedef unsigned int u_int;
#include "git_ver.h"
#include <Common.h>
#include <GoldHEN.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

#define GOLDHEN_PATH "/data/GoldHEN"
#define TEX_ICON_SYSTEM "cxml://psnotification/tex_icon_system"
#define attr_module_hidden __attribute__((weak)) __attribute__((visibility("hidden")))
#define attr_public __attribute__((visibility("default")))
#define final_printf(a, ...) klog("[VehicleSpawner] " a, ##__VA_ARGS__)

#ifdef __cplusplus
extern "C" {
#endif
void NotifyStatic(const char* IconUri, const char *text);
void Notify(const char* IconUri, const char *FMT, ...);
#ifdef __cplusplus
}
#endif
