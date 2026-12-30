#include "natives.h"
#include "plugin_common.h"
#include <orbis/libkernel.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>

extern "C" {
attr_public const char *g_pluginName = "gta_vehicle_spawner";
attr_public const char *g_pluginDesc = "GTA V Story Mode vehicle spawner for CUSA00411 1.27";
attr_public const char *g_pluginAuth = "SPACEMANE621";
attr_public uint32_t g_pluginVersion = 0x00000101;
}

namespace {
struct VehicleEntry { const char *name; const char *label; };
VehicleEntry vehicles[] = {
    {"adder"}, {"zentorno"}, {"osiris"}, {"turismor"}, {"entityxf"},
    {"cheetah"}, {"infernus"}, {"vacca"}, {"voltic"}, {"bullet"}, {"rapidgt"},
    {"kuruma"}, {"kuruma2"}, {"elegy"}, {"jester"}, {"massacro"}, {"feltzer2"},
    {"comet2"}, {"coquette"}, {"banshee"}, {"buffalo"}, {"dominator"}, {"gauntlet"},
    {"sultan"}, {"schafter2"}, {"stretch"}, {"mesa"}, {"sandking"}, {"bifta"},
    {"blazer"}, {"bati"}, {"akuma"}, {"sanchez"}, {"thrust"}, {"police"},
    {"police2"}, {"fbi"}, {"fbi2"}, {"ambulance"}, {"firetruk"}, {"burrito"},
    {"rumpo"}, {"buzzard"}, {"frogger"}, {"maverick"}, {"dodo"}, {"dinghy"},
    {"submersible"}, {"virgo"}, {"feltzer3"}, {"windsor"}, {"luxor2"}, {"swift2"},

    // Wacky / special vehicles available by the PS4 1.43-era online content.
    {"dune2", "Space Docker"}, {"raptor", "BF Raptor"}, {"tornado5", "Tornado Rat Rod"},
    {"dune4", "Ramp Buggy"}, {"dune5", "Ramp Buggy (alternate)"}, {"phantom2", "Phantom Wedge"}, {"voltic2", "Rocket Voltic"}, {"ruiner2", "Ruiner 2000"},
    {"blazer5", "Blazer Aqua"}, {"technical2", "Technical Aqua"}, {"wastelander", "Wastelander"}, {"boxville5", "Armored Boxville"},

    // Doomsday Heist special vehicles and unusual additions.
    {"deluxo", "Deluxo"}, {"stromberg", "Stromberg"}, {"thruster", "Thruster Jetpack"}, {"rcv", "RCV Riot Van"}, {"chernobog", "Chernobog"},
    {"barrage", "Barrage"}, {"khanjali", "Khanjali Tank"}, {"akula", "Akula"}, {"volatol", "Volatol"}, {"avenger", "Avenger"},
    {"comet4", "Comet Safari"}, {"pariah", "Ocelot Pariah"}, {"raiden", "Coil Raiden"}, {"sc1", "Ubermacht SC1"}, {"riata", "Vapid Riata"}, {"yosemite", "Declasse Yosemite"},
    {"comet5", "Comet SR"}, {"190z", "Karin 190z"}, {"hustler", "Vapid Hustler"}, {"kamacho", "Canis Kamacho"}, {"neon", "Pfister Neon"},
    {"revolter", "Ubermacht Revolter"}, {"gt500", "Grotti GT500"}, {"viseris", "Lampadati Viseris"}, {"savestra", "Annis Savestra"}, {"autarch", "Overflod Autarch"},
    {"hermes", "Albany Hermes"}, {"streiter", "Benefactor Streiter"}
};
const int vehicleCount = sizeof(vehicles) / sizeof(vehicles[0]);
const uint64_t kGameCheckAddress = 0xD8F304ULL;
const uint64_t kGameCheck127 = 0xD089000000A78388ULL;
const uint64_t kScriptHookAddress = 0xFBDD59ULL;
const uint64_t kBridgeAddress = 0x31B61A4ULL;
const size_t kHookLength = 10;
const size_t kBridgeLength = 14;
const uint8_t kExpectedHook[kHookLength] = {
    // GTA V 1.27 already calls the Native Caller payload slot at 0x31B61A4.
    0x48, 0xC7, 0xC1, 0xA4, 0x61, 0x1B, 0x03, 0xFF, 0xD1, 0x90
};
uint8_t originalBridge[kBridgeLength] = {};
uint64_t bridgeAddress = 0;
void *bridgeRegionStart = nullptr;
void *bridgeRegionEnd = nullptr;
int32_t bridgeOriginalProtection = 0;
bool hookInstalled = false;
volatile uint32_t callbacksInFlight = 0;
volatile bool callbackEnabled = false;
bool menuOpen = false;
int selected = 0;
Hash pendingModel = 0;
const char *pendingVehicleName = nullptr;
int lastFrame = -1;

void drawText(const char *value, float x, float y, float scale, int r, int g, int b, int a) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_OUTLINE();
    UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT((char*)"STRING");
    UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME((char*)value);
    UI::END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
}

void drawMenu() {
    GRAPHICS::DRAW_RECT(0.17f, 0.24f, 0.29f, 0.36f, 8, 15, 25, 220);
    GRAPHICS::DRAW_RECT(0.17f, 0.075f, 0.29f, 0.055f, 20, 115, 190, 245);
    drawText("PS4 VEHICLE SPAWNER", 0.045f, 0.058f, 0.34f, 255, 255, 255, 255);
    drawText("HOLD R3 + D-PAD RIGHT: MENU   UP/DOWN: SELECT   X: SPAWN   O: CLOSE", 0.045f, 0.105f, 0.19f, 190, 210, 225, 255);
    int first = selected - 5;
    if (first < 0) first = 0;
    if (first > vehicleCount - 10) first = vehicleCount - 10;
    for (int i = 0; i < 10 && first + i < vehicleCount; ++i) {
        int index = first + i;
        float y = 0.145f + (float)i * 0.027f;
        if (index == selected)
            GRAPHICS::DRAW_RECT(0.17f, y + 0.008f, 0.27f, 0.025f, 20, 115, 190, 220);
        drawText(vehicles[index].label ? vehicles[index].label : vehicles[index].name, 0.055f, y, 0.25f,
                 index == selected ? 255 : 220,
                 index == selected ? 255 : 230,
                 index == selected ? 255 : 240, 255);
    }
}

void spawnSelected() {
    if (pendingModel) return;
    Hash model = GAMEPLAY::GET_HASH_KEY((char*)vehicles[selected].name);
    if (!STREAMING::IS_MODEL_IN_CDIMAGE(model) ||
        !STREAMING::IS_MODEL_VALID(model) ||
        !STREAMING::IS_MODEL_A_VEHICLE(model)) {
        Notify(TEX_ICON_SYSTEM, "Vehicle model unavailable: %s", vehicles[selected].name);
        return;
    }
    pendingModel = model;
    pendingVehicleName = vehicles[selected].label ? vehicles[selected].label : vehicles[selected].name;
    STREAMING::REQUEST_MODEL(model);
}

void updatePendingSpawn() {
    if (!pendingModel || !STREAMING::HAS_MODEL_LOADED(pendingModel)) return;
    Ped ped = PLAYER::PLAYER_PED_ID();
    if (!ped || !PLAYER::IS_PLAYER_PLAYING(PLAYER::PLAYER_ID())) return;
    Vector3 pos = ENTITY::GET_ENTITY_COORDS(ped, true);
    Vector3 forward = ENTITY::GET_ENTITY_FORWARD_VECTOR(ped);
    float x = pos.x + forward.x * 5.0f;
    float y = pos.y + forward.y * 5.0f;
    float z = pos.z + 1.0f;
    float heading = ENTITY::GET_ENTITY_HEADING(ped);
    Vehicle vehicle = VEHICLE::CREATE_VEHICLE(pendingModel, x, y, z, heading, false, false);
    if (vehicle) {
        ENTITY::SET_ENTITY_AS_MISSION_ENTITY(vehicle, true, true);
        VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(vehicle);
        Notify(TEX_ICON_SYSTEM, "Spawned: %s", pendingVehicleName ? pendingVehicleName : "vehicle");
    } else {
        NotifyStatic(TEX_ICON_SYSTEM, "Vehicle spawn failed.");
    }
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(pendingModel);
    pendingModel = 0;
    pendingVehicleName = nullptr;
}

BOOL vehicleSpawnerScriptHook() {
    __atomic_add_fetch(&callbacksInFlight, 1, __ATOMIC_ACQUIRE);
    if (!callbackEnabled) {
        __atomic_sub_fetch(&callbacksInFlight, 1, __ATOMIC_RELEASE);
        return true;
    }

    const int frame = GAMEPLAY::GET_FRAME_COUNT();
    if (frame != lastFrame) {
        lastFrame = frame;
        updatePendingSpawn();
        const bool r3Held =
            CONTROLS::IS_CONTROL_PRESSED(0, 26) ||
            CONTROLS::IS_CONTROL_PRESSED(0, 79);
        const bool dpadRightPressed =
            CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_RIGHT);
        if (r3Held && dpadRightPressed) menuOpen = !menuOpen;

        if (menuOpen) {
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_UP))
                selected = (selected - 1 + vehicleCount) % vehicleCount;
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_DOWN))
                selected = (selected + 1) % vehicleCount;
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_ACCEPT))
                spawnSelected();
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_CANCEL))
                menuOpen = false;
            if (menuOpen) drawMenu();
        }
    }

    __atomic_sub_fetch(&callbacksInFlight, 1, __ATOMIC_RELEASE);
    return true;
}

bool installScriptHook() {
    if (!gameBase) return false;

    uint64_t signature = 0;
    const uint64_t checkAddress = kGameCheckAddress;
    memcpy(&signature, (const void*)checkAddress, sizeof(signature));
    if (signature != kGameCheck127) return false;

    const uint64_t hookAddress = kScriptHookAddress;
    bridgeAddress = kBridgeAddress;
    if (bridgeAddress == 0 || bridgeAddress > (uint64_t)INT32_MAX) return false;

    // This is the exact Native Caller call site for GTA V 1.27. It already
    // calls 0x31B61A4; only the payload slot needs to be populated.
    uint8_t currentHook[kHookLength] = {};
    memcpy(currentHook, (const void*)hookAddress, kHookLength);
    if (memcmp(currentHook, kExpectedHook, kHookLength) != 0) return false;

    // Query the containing VM region first: sceKernelMprotect requires the
    // mapped region boundaries, and unload must restore the original rights.
    if (sceKernelQueryMemoryProtection((void*)bridgeAddress, &bridgeRegionStart,
                                       &bridgeRegionEnd, &bridgeOriginalProtection) < 0 ||
        !bridgeRegionStart || !bridgeRegionEnd ||
        (uintptr_t)bridgeRegionEnd <= (uintptr_t)bridgeRegionStart)
        return false;

    const size_t bridgeRegionSize =
        (size_t)((uintptr_t)bridgeRegionEnd - (uintptr_t)bridgeRegionStart);
    if (sceKernelMprotect(bridgeRegionStart, bridgeRegionSize,
                          bridgeOriginalProtection | 2) < 0)
        return false;

    // Save the original payload-slot bytes only after write access succeeds.
    memcpy(originalBridge, (const void*)bridgeAddress, kBridgeLength);

    // Absolute indirect jump: FF 25 00 00 00 00 + 64-bit callback address.
    // The game's existing call instruction already targets this payload slot.
    uint8_t bridge[kBridgeLength] = {0xFF, 0x25, 0, 0, 0, 0};
    const uint64_t callbackAddress = (uint64_t)(uintptr_t)&vehicleSpawnerScriptHook;
    memcpy(&bridge[6], &callbackAddress, sizeof(callbackAddress));

    // Write only while the containing region is writable, then immediately
    // restore its original permissions; the game must not keep EBOOT RWX.
    memcpy((void*)bridgeAddress, bridge, sizeof(bridge));
    __builtin___clear_cache((char*)bridgeAddress, (char*)(bridgeAddress + kBridgeLength));
    if (sceKernelMprotect(bridgeRegionStart, bridgeRegionSize,
                          bridgeOriginalProtection) < 0) {
        memcpy((void*)bridgeAddress, originalBridge, kBridgeLength);
        __builtin___clear_cache((char*)bridgeAddress,
                                (char*)(bridgeAddress + kBridgeLength));
        sceKernelMprotect(bridgeRegionStart, bridgeRegionSize,
                          bridgeOriginalProtection);
        return false;
    }
    callbackEnabled = true;
    hookInstalled = true;
    return true;
}

void removeScriptHook() {
    callbackEnabled = false;
    // The game call site remains untouched. Stop new callback work, then
    // wait for any invocation already inside the payload bridge to finish.
    while (__atomic_load_n(&callbacksInFlight, __ATOMIC_ACQUIRE) != 0) {}
    if (hookInstalled && bridgeRegionStart && bridgeRegionEnd) {
        const size_t bridgeRegionSize =
            (size_t)((uintptr_t)bridgeRegionEnd - (uintptr_t)bridgeRegionStart);
        if (sceKernelMprotect(bridgeRegionStart, bridgeRegionSize,
                              bridgeOriginalProtection | 2) >= 0) {
            memcpy((void*)bridgeAddress, originalBridge, kBridgeLength);
            __builtin___clear_cache((char*)bridgeAddress,
                                    (char*)(bridgeAddress + kBridgeLength));
            sceKernelMprotect(bridgeRegionStart, bridgeRegionSize,
                              bridgeOriginalProtection);
        }
    }
    hookInstalled = false;
    bridgeRegionStart = nullptr;
    bridgeRegionEnd = nullptr;
    bridgeOriginalProtection = 0;
}
}

extern "C" int32_t attr_public plugin_load(int32_t argc, const char* argv[]) {
    (void)argc; (void)argv;

    // Always report entry into the GoldHEN plugin lifecycle. This separates
    // loader/export problems from GTA process detection and hook failures.
    NotifyStatic(TEX_ICON_SYSTEM, "GTA V Vehicle Spawner: plugin loaded.");

    struct proc_info info;
    memset(&info, 0, sizeof(info));
    if (sys_sdk_proc_info(&info) != 0 || !info.base_address) {
        NotifyStatic(TEX_ICON_SYSTEM, "Vehicle Spawner: no active game process.");
        return 0; // Keep the plugin resident; do not make GoldHEN unload it.
    }

    // Do not reject on titleid alone: some GoldHEN builds expose title metadata
    // differently. The exact GTA 1.27 memory signature below remains mandatory.
    gameBase = info.base_address;
    if (!installScriptHook()) {
        NotifyStatic(TEX_ICON_SYSTEM, "Vehicle Spawner: GTA 1.27 hook check failed.");
        return 0; // Keep resident so Plugin Manager can show it as loaded.
    }

    menuOpen = false;
    selected = 0;
    pendingModel = 0;
    lastFrame = -1;
    NotifyStatic(TEX_ICON_SYSTEM, "GTA V Vehicle Spawner: hook installed.");
    return 0;
}

extern "C" int32_t attr_public plugin_unload(int32_t argc, const char* argv[]) {
    (void)argc; (void)argv;
    removeScriptHook();
    menuOpen = false;
    pendingModel = 0;
    return 0;
}

extern "C" int32_t attr_module_hidden module_start(int64_t argc, const void *args) {
    (void)argc; (void)args;
    return 0;
}

extern "C" int32_t attr_module_hidden module_stop(int64_t argc, const void *args) {
    (void)argc; (void)args;
    return 0;
}
