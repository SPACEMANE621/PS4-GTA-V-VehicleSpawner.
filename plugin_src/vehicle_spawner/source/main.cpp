#include "plugin_common.h"
#include <stdint.h>

extern "C" {
attr_public const char *g_pluginName = "gta_vehicle_spawner";
attr_public const char *g_pluginDesc = "GTA V Vehicle Spawner - Phase 1 loader test";
attr_public const char *g_pluginAuth = "SPACEMANE621";
attr_public uint32_t g_pluginVersion = 0x00000200;
}

// Phase 1 deliberately does not touch GTA memory, start worker threads,
// invoke game natives, or install hooks. It only proves GoldHEN's plugin
// lifecycle and notification path.
extern "C" int32_t attr_public plugin_load(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

    NotifyStatic(
        TEX_ICON_SYSTEM,
        "Vehicle Spawner: plugin_load reached."
    );

    NotifyStatic(
        TEX_ICON_SYSTEM,
        "Vehicle Spawner: Phase 1 loaded safely."
    );

    return 0;
}

extern "C" int32_t attr_public plugin_unload(int32_t argc, const char *argv[])
{
    (void)argc;
    (void)argv;

    NotifyStatic(
        TEX_ICON_SYSTEM,
        "Vehicle Spawner: plugin unloaded."
    );

    return 0;
}

extern "C" int32_t attr_module_hidden module_start(int64_t argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}

extern "C" int32_t attr_module_hidden module_stop(int64_t argc, const void *args)
{
    (void)argc;
    (void)args;
    return 0;
}
