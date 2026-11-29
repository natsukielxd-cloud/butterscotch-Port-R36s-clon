#include "loader_config.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__linux__) || defined(__APPLE__)
#include <limits.h>
#include <unistd.h>
#endif

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

static LoaderConfig g_activeConfig;
static bool g_activeConfigInitialized = false;

static const double kSpeedTable[] = {0.5, 0.75, 1.0, 1.25, 1.5, 2.0};
static const double kFastForwardTable[] = {0.0, 1.5, 2.0, 3.0, 4.0};

typedef struct {
    int32_t code;
    const char* name;
} KeyNameEntry;

static const KeyNameEntry kSelectableKeys[] = {
    {0,           "---"},
    {'Z',         "Z"},
    {'X',         "X"},
    {'C',         "C"},
    {'V',         "V"},
    {VK_SPACE,    "SPACE"},
    {VK_ENTER,    "ENTER"},
    {VK_SHIFT,    "SHIFT"},
    {VK_CONTROL,  "CTRL"},
    {VK_ALT,      "ALT"},
    {VK_ESCAPE,   "ESC"},
    {VK_TAB,      "TAB"},
    {VK_BACKSPACE,"BKSP"},
    {VK_UP,       "UP"},
    {VK_DOWN,     "DOWN"},
    {VK_LEFT,     "LEFT"},
    {VK_RIGHT,    "RIGHT"},
    {'W',         "W"},
    {'A',         "A"},
    {'S',         "S"},
    {'D',         "D"},
    {'Q',         "Q"},
    {'E',         "E"},
    {'R',         "R"},
    {'F',         "F"},
    {'1',         "1"},
    {'2',         "2"},
    {'3',         "3"},
    {'4',         "4"},
};

static const char* kButtonLabels[LOADER_BTN_COUNT] = {
    "A", "B", "X", "Y",
    "L1", "R1", "L2", "R2",
    "SELECT", "START", "L3", "R3",
    "DPAD ARRIBA", "DPAD ABAJO", "DPAD IZQ", "DPAD DER"
};

LoaderConfig* LoaderConfig_getActive(void) {
    if (!g_activeConfigInitialized) {
        LoaderConfig_setDefaults(&g_activeConfig);
        g_activeConfigInitialized = true;
    }
    return &g_activeConfig;
}

void LoaderConfig_applyPerfPreset(LoaderConfig* cfg, LoaderPerfPreset preset) {
    if (cfg == NULL) return;
    cfg->perfPreset = preset;
    switch (preset) {
        case LOADER_PERF_R36S_MAX:
            cfg->rendererMode = LOADER_RENDERER_MODERN_GL;
            cfg->textureFormat = LOADER_TEX_16BPP;
            cfg->surfaceFormat = LOADER_SURF_16BPP;
            cfg->lazyTextures = true;
            cfg->lazyRooms = true;
            cfg->lazyAudio = true;
            cfg->loadType = LOADER_LOAD_MMAP;
            cfg->vsync = false;
            cfg->perfOverlay = LOADER_PERF_HUD_FPS;
            break;
        case LOADER_PERF_BALANCED:
            cfg->rendererMode = LOADER_RENDERER_MODERN_GL;
            cfg->textureFormat = LOADER_TEX_32BPP;
            cfg->surfaceFormat = LOADER_SURF_16BPP;
            cfg->lazyTextures = true;
            cfg->lazyRooms = true;
            cfg->lazyAudio = true;
            cfg->loadType = LOADER_LOAD_MMAP;
            cfg->vsync = false;
            break;
        case LOADER_PERF_QUALITY:
            cfg->rendererMode = LOADER_RENDERER_MODERN_GL;
            cfg->textureFormat = LOADER_TEX_32BPP;
            cfg->surfaceFormat = LOADER_SURF_32BPP;
            cfg->lazyTextures = false;
            cfg->lazyRooms = false;
            cfg->lazyAudio = false;
            cfg->loadType = LOADER_LOAD_MEMORY;
            cfg->vsync = true;
            break;
        case LOADER_PERF_CUSTOM:
        default:
            break;
    }
}

void LoaderConfig_applyControlProfile(LoaderConfig* cfg, LoaderControlProfile profile) {
    if (cfg == NULL) return;
    cfg->controlProfile = profile;
    for (int i = 0; i < LOADER_BTN_COUNT; i++) {
        cfg->buttonKeyMap[i] = 0;
    }
    switch (profile) {
        case LOADER_CTRL_NATIVE_GP:
            cfg->dpadKeyMode = LOADER_DPAD_CUSTOM;
            break;
        case LOADER_CTRL_HYBRID_PLATFORM:
        case LOADER_CTRL_KB_PLATFORM:
            cfg->dpadKeyMode = LOADER_DPAD_ARROWS;
            cfg->buttonKeyMap[LOADER_BTN_A] = 'Z';
            cfg->buttonKeyMap[LOADER_BTN_B] = 'X';
            cfg->buttonKeyMap[LOADER_BTN_X] = 'C';
            cfg->buttonKeyMap[LOADER_BTN_Y] = VK_SHIFT;
            cfg->buttonKeyMap[LOADER_BTN_L1] = 'Q';
            cfg->buttonKeyMap[LOADER_BTN_R1] = 'E';
            cfg->buttonKeyMap[LOADER_BTN_L2] = VK_CONTROL;
            cfg->buttonKeyMap[LOADER_BTN_R2] = VK_SPACE;
            cfg->buttonKeyMap[LOADER_BTN_SELECT] = VK_ESCAPE;
            cfg->buttonKeyMap[LOADER_BTN_START] = VK_ENTER;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_U] = VK_UP;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_D] = VK_DOWN;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_L] = VK_LEFT;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_R] = VK_RIGHT;
            break;
        case LOADER_CTRL_HYBRID_RPG:
            cfg->dpadKeyMode = LOADER_DPAD_ARROWS;
            cfg->buttonKeyMap[LOADER_BTN_A] = 'Z';
            cfg->buttonKeyMap[LOADER_BTN_B] = 'X';
            cfg->buttonKeyMap[LOADER_BTN_X] = 'C';
            cfg->buttonKeyMap[LOADER_BTN_Y] = VK_SHIFT;
            cfg->buttonKeyMap[LOADER_BTN_SELECT] = VK_ESCAPE;
            cfg->buttonKeyMap[LOADER_BTN_START] = VK_ENTER;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_U] = VK_UP;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_D] = VK_DOWN;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_L] = VK_LEFT;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_R] = VK_RIGHT;
            break;
        case LOADER_CTRL_PIZZA_TOWER:
            cfg->dpadKeyMode = LOADER_DPAD_ARROWS;
            cfg->buttonKeyMap[LOADER_BTN_A] = 'Z';
            cfg->buttonKeyMap[LOADER_BTN_B] = 'X';
            cfg->buttonKeyMap[LOADER_BTN_X] = 'C';
            cfg->buttonKeyMap[LOADER_BTN_Y] = VK_SHIFT;
            cfg->buttonKeyMap[LOADER_BTN_L1] = 'Q';
            cfg->buttonKeyMap[LOADER_BTN_R1] = VK_SHIFT;
            cfg->buttonKeyMap[LOADER_BTN_L2] = VK_CONTROL;
            cfg->buttonKeyMap[LOADER_BTN_R2] = VK_SHIFT;
            cfg->buttonKeyMap[LOADER_BTN_SELECT] = VK_ENTER;
            cfg->buttonKeyMap[LOADER_BTN_START] = VK_ESCAPE;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_U] = VK_UP;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_D] = VK_DOWN;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_L] = VK_LEFT;
            cfg->buttonKeyMap[LOADER_BTN_DPAD_R] = VK_RIGHT;
            break;
        case LOADER_CTRL_CUSTOM:
        default:
            break;
    }
}

void LoaderConfig_setDefaults(LoaderConfig* cfg) {
    if (cfg == NULL) return;
    memset(cfg, 0, sizeof(*cfg));

    cfg->fullscreenMode = LOADER_FS_AUTO;
    cfg->aspectMode = LOADER_ASPECT_NATIVE;
    cfg->osPreset = LOADER_OS_WINDOWS;
    cfg->windowPreset = 0;
    cfg->customGamesDir[0] = '\0';

    cfg->perfPreset = LOADER_PERF_BALANCED;
    cfg->rendererMode = LOADER_RENDERER_AUTO;
    cfg->textureFormat = LOADER_TEX_32BPP;
    cfg->surfaceFormat = LOADER_SURF_16BPP;
    cfg->lazyTextures = true;
    cfg->lazyRooms = true;
    cfg->lazyAudio = true;
    cfg->loadType = LOADER_LOAD_MMAP;
    cfg->vsync = false;
    cfg->speedIndex = 2;        // 1.0x
    cfg->fastForwardIndex = 2;  // 2.0x
    cfg->perfOverlay = LOADER_PERF_HUD_FPS;

    cfg->swapABXY = false;
    cfg->stickAsDpad = true;
    cfg->deadzonePercent = 20;
    cfg->triggerThresholdPercent = 45;
    cfg->exitHotkey = LOADER_EXIT_SELECT_START;
    cfg->enablePerfHotkey = true;
    cfg->enablePauseHotkey = true;
    cfg->enableTurboHotkey = true;
    LoaderConfig_applyControlProfile(cfg, LOADER_CTRL_HYBRID_PLATFORM);
}

static bool getExeDir(const char* executablePath, char* outDir, size_t capacity) {
    char exe[PATH_MAX];
#ifdef __linux__
    ssize_t len = readlink("/proc/self/exe", exe, sizeof(exe) - 1);
    if (len >= 0) {
        exe[len] = '\0';
    } else
#endif
    {
#if defined(__linux__) || defined(__APPLE__)
        if (executablePath == NULL || realpath(executablePath, exe) == NULL) {
            snprintf(exe, sizeof(exe), "%s", executablePath != NULL ? executablePath : ".");
        }
#else
        snprintf(exe, sizeof(exe), "%s", executablePath != NULL ? executablePath : ".");
#endif
    }

    char* slash = strrchr(exe, '/');
    char* backslash = strrchr(exe, '\\');
    if (backslash != NULL && (slash == NULL || backslash > slash)) slash = backslash;
    if (slash != NULL) *slash = '\0';
    else snprintf(exe, sizeof(exe), ".");

    if (strlen(exe) + 1 > capacity) return false;
    snprintf(outDir, capacity, "%s", exe);
    return true;
}

bool LoaderConfig_getConfigFilePath(const char* executablePath, char* outPath, size_t capacity) {
    char dir[PATH_MAX];
    if (!getExeDir(executablePath, dir, sizeof(dir))) return false;
    const char* name = "/butterscotch-config.ini";
    if (strlen(dir) + strlen(name) + 1 > capacity) return false;
    snprintf(outPath, capacity, "%s%s", dir, name);
    return true;
}

static int clampInt(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

bool LoaderConfig_load(LoaderConfig* cfg, const char* executablePath) {
    if (cfg == NULL) return false;
    LoaderConfig_setDefaults(cfg);

    char path[PATH_MAX];
    if (!LoaderConfig_getConfigFilePath(executablePath, path, sizeof(path))) return false;

    FILE* f = fopen(path, "r");
    if (f == NULL) return false;

    char line[1024];
    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0' || line[0] == '#' || line[0] == ';' || line[0] == '[') continue;
        char* eq = strchr(line, '=');
        if (eq == NULL) continue;
        *eq++ = '\0';

        // Trim trailing whitespace on key and leading whitespace on val
        char* key = line;
        while (*key == ' ' || *key == '\t') key++;
        char* keyEnd = key + strlen(key);
        while (keyEnd > key && (keyEnd[-1] == ' ' || keyEnd[-1] == '\t')) *--keyEnd = '\0';

        char* val = eq;
        while (*val == ' ' || *val == '\t') val++;

        int iv = atoi(val);
        if (strcmp(key, "fullscreen_mode") == 0) cfg->fullscreenMode = (LoaderFullscreenMode) clampInt(iv, 0, 2);
        else if (strcmp(key, "aspect_mode") == 0) cfg->aspectMode = (LoaderAspectMode) clampInt(iv, 0, 3);
        else if (strcmp(key, "os_preset") == 0) cfg->osPreset = (LoaderOsPreset) clampInt(iv, 0, 4);
        else if (strcmp(key, "window_preset") == 0) cfg->windowPreset = clampInt(iv, 0, 4);
        else if (strcmp(key, "custom_games_dir") == 0) snprintf(cfg->customGamesDir, sizeof(cfg->customGamesDir), "%s", val);
        else if (strcmp(key, "perf_preset") == 0) cfg->perfPreset = (LoaderPerfPreset) clampInt(iv, 0, 3);
        else if (strcmp(key, "renderer_mode") == 0) cfg->rendererMode = (LoaderRendererMode) clampInt(iv, 0, 3);
        else if (strcmp(key, "texture_format") == 0) cfg->textureFormat = (LoaderTexFormat) clampInt(iv, 0, 2);
        else if (strcmp(key, "surface_format") == 0) cfg->surfaceFormat = (LoaderSurfFormat) clampInt(iv, 0, 2);
        else if (strcmp(key, "lazy_textures") == 0) cfg->lazyTextures = (iv != 0);
        else if (strcmp(key, "lazy_rooms") == 0) cfg->lazyRooms = (iv != 0);
        else if (strcmp(key, "lazy_audio") == 0) cfg->lazyAudio = (iv != 0);
        else if (strcmp(key, "load_type") == 0) cfg->loadType = (LoaderLoadType) clampInt(iv, 0, 2);
        else if (strcmp(key, "vsync") == 0) cfg->vsync = (iv != 0);
        else if (strcmp(key, "speed_index") == 0) cfg->speedIndex = clampInt(iv, 0, 5);
        else if (strcmp(key, "fast_forward_index") == 0) cfg->fastForwardIndex = clampInt(iv, 0, 4);
        else if (strcmp(key, "perf_overlay") == 0) cfg->perfOverlay = (LoaderPerfOverlayMode) clampInt(iv, 0, 3);
        else if (strcmp(key, "control_profile") == 0) cfg->controlProfile = (LoaderControlProfile) clampInt(iv, 0, 5);
        else if (strcmp(key, "swap_abxy") == 0) cfg->swapABXY = (iv != 0);
        else if (strcmp(key, "stick_as_dpad") == 0) cfg->stickAsDpad = (iv != 0);
        else if (strcmp(key, "dpad_key_mode") == 0) cfg->dpadKeyMode = (LoaderDpadKeyMode) clampInt(iv, 0, 2);
        else if (strcmp(key, "deadzone_percent") == 0) cfg->deadzonePercent = clampInt(iv, 5, 50);
        else if (strcmp(key, "trigger_threshold_percent") == 0) cfg->triggerThresholdPercent = clampInt(iv, 10, 90);
        else if (strcmp(key, "exit_hotkey") == 0) cfg->exitHotkey = (LoaderExitHotkey) clampInt(iv, 0, 2);
        else if (strcmp(key, "enable_perf_hotkey") == 0) cfg->enablePerfHotkey = (iv != 0);
        else if (strcmp(key, "enable_pause_hotkey") == 0) cfg->enablePauseHotkey = (iv != 0);
        else if (strcmp(key, "enable_turbo_hotkey") == 0) cfg->enableTurboHotkey = (iv != 0);
        else if (strncmp(key, "btn_key_", 8) == 0) {
            int btn = atoi(key + 8);
            if (btn >= 0 && btn < LOADER_BTN_COUNT) {
                cfg->buttonKeyMap[btn] = clampInt(iv, 0, 255);
            }
        }
    }

    fclose(f);
    cfg->loaded = true;
    return true;
}

bool LoaderConfig_save(const LoaderConfig* cfg, const char* executablePath) {
    if (cfg == NULL) return false;
    char path[PATH_MAX];
    if (!LoaderConfig_getConfigFilePath(executablePath, path, sizeof(path))) return false;

    FILE* f = fopen(path, "w");
    if (f == NULL) return false;

    fprintf(f, "# Butterscotch GML Loader Config\n");
    fprintf(f, "[general]\n");
    fprintf(f, "fullscreen_mode=%d\n", (int) cfg->fullscreenMode);
    fprintf(f, "aspect_mode=%d\n", (int) cfg->aspectMode);
    fprintf(f, "os_preset=%d\n", (int) cfg->osPreset);
    fprintf(f, "window_preset=%d\n", cfg->windowPreset);
    fprintf(f, "custom_games_dir=%s\n", cfg->customGamesDir);

    fprintf(f, "\n[performance]\n");
    fprintf(f, "perf_preset=%d\n", (int) cfg->perfPreset);
    fprintf(f, "renderer_mode=%d\n", (int) cfg->rendererMode);
    fprintf(f, "texture_format=%d\n", (int) cfg->textureFormat);
    fprintf(f, "surface_format=%d\n", (int) cfg->surfaceFormat);
    fprintf(f, "lazy_textures=%d\n", cfg->lazyTextures ? 1 : 0);
    fprintf(f, "lazy_rooms=%d\n", cfg->lazyRooms ? 1 : 0);
    fprintf(f, "lazy_audio=%d\n", cfg->lazyAudio ? 1 : 0);
    fprintf(f, "load_type=%d\n", (int) cfg->loadType);
    fprintf(f, "vsync=%d\n", cfg->vsync ? 1 : 0);
    fprintf(f, "speed_index=%d\n", cfg->speedIndex);
    fprintf(f, "fast_forward_index=%d\n", cfg->fastForwardIndex);
    fprintf(f, "perf_overlay=%d\n", (int) cfg->perfOverlay);

    fprintf(f, "\n[controls]\n");
    fprintf(f, "control_profile=%d\n", (int) cfg->controlProfile);
    fprintf(f, "swap_abxy=%d\n", cfg->swapABXY ? 1 : 0);
    fprintf(f, "stick_as_dpad=%d\n", cfg->stickAsDpad ? 1 : 0);
    fprintf(f, "dpad_key_mode=%d\n", (int) cfg->dpadKeyMode);
    fprintf(f, "deadzone_percent=%d\n", cfg->deadzonePercent);
    fprintf(f, "trigger_threshold_percent=%d\n", cfg->triggerThresholdPercent);
    fprintf(f, "exit_hotkey=%d\n", (int) cfg->exitHotkey);
    fprintf(f, "enable_perf_hotkey=%d\n", cfg->enablePerfHotkey ? 1 : 0);
    fprintf(f, "enable_pause_hotkey=%d\n", cfg->enablePauseHotkey ? 1 : 0);
    fprintf(f, "enable_turbo_hotkey=%d\n", cfg->enableTurboHotkey ? 1 : 0);
    for (int i = 0; i < LOADER_BTN_COUNT; i++) {
        fprintf(f, "btn_key_%d=%d\n", i, (int) cfg->buttonKeyMap[i]);
    }

    bool ok = (fclose(f) == 0);
    return ok;
}

double LoaderConfig_getSpeedMultiplier(int speedIndex) {
    int count = (int) (sizeof(kSpeedTable) / sizeof(kSpeedTable[0]));
    if (speedIndex < 0 || speedIndex >= count) return 1.0;
    return kSpeedTable[speedIndex];
}

double LoaderConfig_getFastForwardMultiplier(int ffIndex) {
    int count = (int) (sizeof(kFastForwardTable) / sizeof(kFastForwardTable[0]));
    if (ffIndex < 0 || ffIndex >= count) return 0.0;
    return kFastForwardTable[ffIndex];
}

const char* LoaderConfig_getButtonLabel(int buttonIndex) {
    if (buttonIndex < 0 || buttonIndex >= LOADER_BTN_COUNT) return "?";
    return kButtonLabels[buttonIndex];
}

const char* LoaderConfig_getKeyName(int32_t gmlKeyCode) {
    int count = (int) (sizeof(kSelectableKeys) / sizeof(kSelectableKeys[0]));
    for (int i = 0; i < count; i++) {
        if (kSelectableKeys[i].code == gmlKeyCode) {
            return kSelectableKeys[i].name;
        }
    }
    static char buf[16];
    if (gmlKeyCode >= 'A' && gmlKeyCode <= 'Z') {
        snprintf(buf, sizeof(buf), "%c", (char) gmlKeyCode);
        return buf;
    }
    if (gmlKeyCode >= '0' && gmlKeyCode <= '9') {
        snprintf(buf, sizeof(buf), "%c", (char) gmlKeyCode);
        return buf;
    }
    snprintf(buf, sizeof(buf), "VK_%d", gmlKeyCode);
    return buf;
}

int32_t LoaderConfig_cycleKey(int32_t currentKey, int direction) {
    int count = (int) (sizeof(kSelectableKeys) / sizeof(kSelectableKeys[0]));
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (kSelectableKeys[i].code == currentKey) {
            found = i;
            break;
        }
    }
    int next = (found + direction) % count;
    if (next < 0) next += count;
    return kSelectableKeys[next].code;
}

void LoaderInputBridge_reset(LoaderInputBridgeState* state) {
    if (state == NULL) return;
    memset(state, 0, sizeof(*state));
}

void LoaderInputBridge_processFrame(
    LoaderInputBridgeState* state,
    const LoaderConfig* cfg,
    Runner* runner,
    bool* outTogglePerf,
    bool* outTogglePause,
    bool* outToggleTurbo,
    bool* outExitGame
) {
    if (outTogglePerf) *outTogglePerf = false;
    if (outTogglePause) *outTogglePause = false;
    if (outToggleTurbo) *outToggleTurbo = false;
    if (outExitGame) *outExitGame = false;
    if (state == NULL || cfg == NULL || runner == NULL || runner->gamepads == NULL || runner->keyboard == NULL) return;

    // Combine inputs across connected slots (typically slot 0 on handhelds)
    bool btnDown[LOADER_BTN_COUNT] = {false};
    float axisX = 0.0f;
    float axisY = 0.0f;
    for (int s = 0; s < MAX_GAMEPADS; s++) {
        const GamepadSlot* slot = &runner->gamepads->slots[s];
        if (!slot->connected) continue;
        for (int b = 0; b < LOADER_BTN_COUNT; b++) {
            if (slot->buttonDown[b]) btnDown[b] = true;
        }
        if (slot->axisValue[0] < -0.45f || slot->axisValue[0] > 0.45f) axisX = slot->axisValue[0];
        if (slot->axisValue[1] < -0.45f || slot->axisValue[1] > 0.45f) axisY = slot->axisValue[1];
    }

    if (cfg->stickAsDpad) {
        if (axisY < -0.45f) btnDown[LOADER_BTN_DPAD_U] = true;
        if (axisY >  0.45f) btnDown[LOADER_BTN_DPAD_D] = true;
        if (axisX < -0.45f) btnDown[LOADER_BTN_DPAD_L] = true;
        if (axisX >  0.45f) btnDown[LOADER_BTN_DPAD_R] = true;
    }

    bool selectDown = btnDown[LOADER_BTN_SELECT];
    bool startDown = btnDown[LOADER_BTN_START];
    bool l1Down = btnDown[LOADER_BTN_L1];
    bool r1Down = btnDown[LOADER_BTN_R1];
    bool bDown = btnDown[LOADER_BTN_B];

    bool startPressed = startDown && !state->prevStartDown;
    bool l1Pressed = l1Down && !state->prevL1Down;
    bool r1Pressed = r1Down && !state->prevR1Down;
    bool bPressed = bDown && !state->prevBDown;

    if (!selectDown) {
        state->hotkeyComboUsedWhileSelectHeld = false;
    }

    // R36S / ArkOS Hotkeys
    if (cfg->exitHotkey == LOADER_EXIT_SELECT_START && selectDown && startPressed) {
        if (outExitGame) *outExitGame = true;
        state->hotkeyComboUsedWhileSelectHeld = true;
    } else if (cfg->exitHotkey == LOADER_EXIT_HOLD_START) {
        if (startDown) {
            state->startHoldFrames++;
            if (state->startHoldFrames >= 90) {
                if (outExitGame) *outExitGame = true;
                state->startHoldFrames = 0;
            }
        } else {
            state->startHoldFrames = 0;
        }
    }

    if (cfg->enablePerfHotkey && selectDown && l1Pressed) {
        if (outTogglePerf) *outTogglePerf = true;
        state->hotkeyComboUsedWhileSelectHeld = true;
    }
    if (cfg->enablePauseHotkey && selectDown && bPressed) {
        if (outTogglePause) *outTogglePause = true;
        state->hotkeyComboUsedWhileSelectHeld = true;
    }
    if (cfg->enableTurboHotkey && selectDown && r1Pressed) {
        if (outToggleTurbo) *outToggleTurbo = true;
        state->hotkeyComboUsedWhileSelectHeld = true;
    }

    state->prevSelectDown = selectDown;
    state->prevStartDown = startDown;
    state->prevL1Down = l1Down;
    state->prevR1Down = r1Down;
    state->prevBDown = bDown;

    bool wantKeyDown[GML_KEY_COUNT];
    memset(wantKeyDown, 0, sizeof(wantKeyDown));

    if (cfg->controlProfile != LOADER_CTRL_NATIVE_GP) {
        // Buttons 0..11
        for (int b = 0; b < 12; b++) {
            if (!btnDown[b]) continue;
            // Avoid sending SELECT's mapped key (e.g. ESC) if a SELECT+X hotkey was just invoked
            if (b == LOADER_BTN_SELECT && state->hotkeyComboUsedWhileSelectHeld) continue;
            if (state->hotkeyComboUsedWhileSelectHeld && (b == LOADER_BTN_L1 || b == LOADER_BTN_R1 || b == LOADER_BTN_B || b == LOADER_BTN_START)) continue;
            int32_t k = cfg->buttonKeyMap[b];
            if (k > 0 && k < GML_KEY_COUNT) {
                wantKeyDown[k] = true;
            }
        }

        // D-pad + Left stick directions
        if (cfg->dpadKeyMode == LOADER_DPAD_ARROWS) {
            if (btnDown[LOADER_BTN_DPAD_U]) wantKeyDown[VK_UP] = true;
            if (btnDown[LOADER_BTN_DPAD_D]) wantKeyDown[VK_DOWN] = true;
            if (btnDown[LOADER_BTN_DPAD_L]) wantKeyDown[VK_LEFT] = true;
            if (btnDown[LOADER_BTN_DPAD_R]) wantKeyDown[VK_RIGHT] = true;
        } else if (cfg->dpadKeyMode == LOADER_DPAD_WASD) {
            if (btnDown[LOADER_BTN_DPAD_U]) wantKeyDown['W'] = true;
            if (btnDown[LOADER_BTN_DPAD_D]) wantKeyDown['S'] = true;
            if (btnDown[LOADER_BTN_DPAD_L]) wantKeyDown['A'] = true;
            if (btnDown[LOADER_BTN_DPAD_R]) wantKeyDown['D'] = true;
        } else {
            for (int b = LOADER_BTN_DPAD_U; b <= LOADER_BTN_DPAD_R; b++) {
                if (!btnDown[b]) continue;
                int32_t k = cfg->buttonKeyMap[b];
                if (k > 0 && k < GML_KEY_COUNT) {
                    wantKeyDown[k] = true;
                }
            }
        }
    }

    // Apply virtual keyboard diff cleanly without disturbing real keyboard keys
    for (int k = 1; k < GML_KEY_COUNT; k++) {
        if (wantKeyDown[k] && !state->virtualKeyDown[k]) {
            if (!runner->keyboard->keyDown[k]) {
                RunnerKeyboard_onKeyDown(runner->keyboard, k);
            }
            state->virtualKeyDown[k] = true;
        } else if (!wantKeyDown[k] && state->virtualKeyDown[k]) {
            if (runner->keyboard->keyDown[k]) {
                RunnerKeyboard_onKeyUp(runner->keyboard, k);
            }
            state->virtualKeyDown[k] = false;
        }
    }

    // In Keyboard-Only modes, suppress raw GML gamepad input so games reading both
    // keyboard and gamepad don't double-trigger every button press.
    if (cfg->controlProfile == LOADER_CTRL_KB_PLATFORM || cfg->controlProfile == LOADER_CTRL_PIZZA_TOWER) {
        for (int s = 0; s < MAX_GAMEPADS; s++) {
            GamepadSlot* slot = &runner->gamepads->slots[s];
            memset(slot->buttonDown, 0, sizeof(slot->buttonDown));
            memset(slot->buttonPressed, 0, sizeof(slot->buttonPressed));
            memset(slot->buttonReleased, 0, sizeof(slot->buttonReleased));
            memset(slot->buttonValue, 0, sizeof(slot->buttonValue));
            memset(slot->axisValue, 0, sizeof(slot->axisValue));
        }
    }
}
