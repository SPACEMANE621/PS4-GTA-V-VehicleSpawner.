#include "lib.h"
#include "natives.h"

namespace {
    struct VehicleEntry { char* name; };
    VehicleEntry vehicles[] = {
        {(char*)"adder"}, {(char*)"zentorno"}, {(char*)"t20"}, {(char*)"osiris"},
        {(char*)"turismor"}, {(char*)"entityxf"}, {(char*)"cheetah"}, {(char*)"infernus"},
        {(char*)"vacca"}, {(char*)"voltic"}, {(char*)"bullet"}, {(char*)"rapidgt"},
        {(char*)"kuruma"}, {(char*)"kuruma2"}, {(char*)"elegy"}, {(char*)"jester"},
        {(char*)"massacro"}, {(char*)"feltzer2"}, {(char*)"comet2"}, {(char*)"coquette"},
        {(char*)"banshee"}, {(char*)"buffalo"}, {(char*)"dominator"}, {(char*)"gauntlet"},
        {(char*)"sultan"}, {(char*)"schafter2"}, {(char*)"cognoscenti"}, {(char*)"stretch"},
        {(char*)"mesa"}, {(char*)"sandking"}, {(char*)"bifta"}, {(char*)"blazer"},
        {(char*)"bati"}, {(char*)"akuma"}, {(char*)"sanchez"}, {(char*)"thrust"},
        {(char*)"police"}, {(char*)"police2"}, {(char*)"fbi"}, {(char*)"fbi2"},
        {(char*)"ambulance"}, {(char*)"firetruk"}, {(char*)"burrito"}, {(char*)"rumpo"},
        {(char*)"buzzard"}, {(char*)"frogger"}, {(char*)"maverick"}, {(char*)"dodo"},
        {(char*)"dinghy"}, {(char*)"submersible"}
    };
    const int vehicleCount = sizeof(vehicles) / sizeof(vehicles[0]);
    bool menuOpen = false;
    int selected = 0;
    int lastFrame = -1;
    Hash pendingModel = 0;

    void drawText(char* value, float x, float y, float scale, int r, int g, int b, int a) {
        UI::SET_TEXT_FONT(0);
        UI::SET_TEXT_SCALE(scale, scale);
        UI::SET_TEXT_COLOUR(r, g, b, a);
        UI::SET_TEXT_OUTLINE();
        UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT((char*)"STRING");
        UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(value);
        UI::END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
    }

    void drawMenu() {
        GRAPHICS::DRAW_RECT(0.17f, 0.24f, 0.29f, 0.36f, 8, 15, 25, 220);
        GRAPHICS::DRAW_RECT(0.17f, 0.075f, 0.29f, 0.055f, 20, 115, 190, 245);
        drawText((char*)"PS4 VEHICLE SPAWNER", 0.045f, 0.058f, 0.34f, 255, 255, 255, 255);
        drawText((char*)"D-PAD UP/DOWN: SELECT   X: SPAWN   O: CLOSE", 0.045f, 0.105f, 0.22f, 190, 210, 225, 255);
        int first = selected - 5;
        if (first < 0) first = 0;
        if (first > vehicleCount - 10) first = vehicleCount - 10;
        for (int i = 0; i < 10 && first + i < vehicleCount; ++i) {
            int index = first + i;
            float y = 0.145f + (float)i * 0.027f;
            if (index == selected)
                GRAPHICS::DRAW_RECT(0.17f, y + 0.008f, 0.27f, 0.025f, 20, 115, 190, 220);
            drawText(vehicles[index].name, 0.055f, y, 0.25f,
                     index == selected ? 255 : 220,
                     index == selected ? 255 : 230,
                     index == selected ? 255 : 240, 255);
        }
    }

    void spawnSelected() {
        Hash model = GAMEPLAY::GET_HASH_KEY(vehicles[selected].name);
        if (!STREAMING::IS_MODEL_IN_CDIMAGE(model) ||
            !STREAMING::IS_MODEL_VALID(model) ||
            !STREAMING::IS_MODEL_A_VEHICLE(model)) return;
        pendingModel = model;
        STREAMING::REQUEST_MODEL(model);
    }

    void updatePendingSpawn() {
        if (!pendingModel || !STREAMING::HAS_MODEL_LOADED(pendingModel)) return;
        Ped ped = PLAYER::PLAYER_PED_ID();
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
        }
        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(pendingModel);
        pendingModel = 0;
    }ude "lib.h"
#include "natives.h"

namespace {
    struct VehicleEntry { char* name; };
    VehicleEntry vehicles[] = {
        {(char*)"adder"}, {(char*)"zentorno"}, {(char*)"t20"}, {(char*)"osiris"},
        {(char*)"turismor"}, {(char*)"entityxf"}, {(char*)"cheetah"}, {(char*)"infernus"},
        {(char*)"vacca"}, {(char*)"voltic"}, {(char*)"bullet"}, {(char*)"rapidgt"},
        {(char*)"kuruma"}, {(char*)"kuruma2"}, {(char*)"elegy"}, {(char*)"jester"},
        {(char*)"massacro"}, {(char*)"feltzer2"}, {(char*)"comet2"}, {(char*)"coquette"},
        {(char*)"banshee"}, {(char*)"buffalo"}, {(char*)"dominator"}, {(char*)"gauntlet"},
        {(char*)"sultan"}, {(char*)"schafter2"}, {(char*)"cognoscenti"}, {(char*)"stretch"},
        {(char*)"mesa"}, {(char*)"sandking"}, {(char*)"bifta"}, {(char*)"blazer"},
        {(char*)"bati"}, {(char*)"akuma"}, {(char*)"sanchez"}, {(char*)"thrust"},
        {(char*)"police"}, {(char*)"police2"}, {(char*)"fbi"}, {(char*)"fbi2"},
        {(char*)"ambulance"}, {(char*)"firetruk"}, {(char*)"burrito"}, {(char*)"rumpo"},
        {(char*)"buzzard"}, {(char*)"frogger"}, {(char*)"maverick"}, {(char*)"dodo"},
        {(char*)"dinghy"}, {(char*)"submersible"}
    };
    const int vehicleCount = sizeof(vehicles) / sizeof(vehicles[0]);
    bool menuOpen = false;
    int selected = 0;
    int lastFrame = -1;
    Hash pendingModel = 0;

    void drawText(char* value, float x, float y, float scale, int r, int g, int b, int a) {
        UI::SET_TEXT_FONT(0);
        UI::SET_TEXT_SCALE(scale, scale);
        UI::SET_TEXT_COLOUR(r, g, b, a);
        UI::SET_TEXT_OUTLINE();
        UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT((char*)"STRING");
        UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(value);
        UI::END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
    }

    void drawMenu() {
        GRAPHICS::DRAW_RECT(0.17f, 0.24f, 0.29f, 0.36f, 8, 15, 25, 220);
        GRAPHICS::DRAW_RECT(0.17f, 0.075f, 0.29f, 0.055f, 20, 115, 190, 245);
        drawText((char*)"PS4 VEHICLE SPAWNER", 0.045f, 0.058f, 0.34f, 255, 255, 255, 255);
        drawText((char*)"D-PAD UP/DOWN: SELECT   X: SPAWN   O: CLOSE", 0.045f, 0.105f, 0.22f, 190, 210, 225, 255);
        int first = selected - 5;
        if (first < 0) first = 0;
        if (first > vehicleCount - 10) first = vehicleCount - 10;
        for (int i = 0; i < 10 && first + i < vehicleCount; ++i) {
            int index = first + i;
            float y = 0.145f + (float)i * 0.027f;
            if (index == selected)
                GRAPHICS::DRAW_RECT(0.17f, y + 0.008f, 0.27f, 0.025f, 20, 115, 190, 220);
            drawText(vehicles[index].name, 0.055f, y, 0.25f,
                     index == selected ? 255 : 220,
                     index == selected ? 255 : 230,
                     index == selected ? 255 : 240, 255);
        }
    }

    void spawnSelected() {
        Hash model = GAMEPLAY::GET_HASH_KEY(vehicles[selected].name);
        if (!STREAMING::IS_MODEL_IN_CDIMAGE(model) ||
            !STREAMING::IS_MODEL_VALID(model) ||
            !STREAMING::IS_MODEL_A_VEHICLE(model)) return;

        STREAMING::REQUEST_MODEL(model);
        int attempts = 0;
        while (!STREAMING::HAS_MODEL_LOADED(model) && attempts < 120) {
            attempts++;
        }
        if (!STREAMING::HAS_MODEL_LOADED(model)) return;

        Ped ped = PLAYER::PLAYER_PED_ID();
        Vector3 pos = ENTITY::GET_ENTITY_COORDS(ped, true);
        Vector3 forward = ENTITY::GET_ENTITY_FORWARD_VECTOR(ped);
        float x = pos.x + forward.x * 5.0f;
        float y = pos.y + forward.y * 5.0f;
        float z = pos.z + 1.0f;
        float heading = ENTITY::GET_ENTITY_HEADING(ped);
        Vehicle vehicle = VEHICLE::CREATE_VEHICLE(model, x, y, z, heading, false, false);
        if (vehicle) {
            ENTITY::SET_ENTITY_AS_MISSION_ENTITY(vehicle, true, true);
            VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(vehicle);
        }
        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
    }
}

extern "C" void _main(void) {
    if (lastFrame < 0) {
        initLibs();
        lastFrame = 0;
    }
    int frame = GAMEPLAY::GET_FRAME_COUNT();
    if (frame == lastFrame) return;
    lastFrame = frame;

    if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_LB) &&
        CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_RB)) {
        menuOpen = !menuOpen;
    }
    if (!menuOpen) return;

    if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_UP)) {
        selected = (selected - 1 + vehicleCount) % vehicleCount;
    }
    if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_DOWN)) {
        selected = (selected + 1) % vehicleCount;
    }
    if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_X)) spawnSelected();
    if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, INPUT_FRONTEND_CANCEL)) menuOpen = false;
    drawMenu();
}
