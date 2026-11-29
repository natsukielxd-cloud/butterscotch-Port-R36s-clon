#ifndef BUTTERSCOTCH_LOADER_CONFIG_H
#define BUTTERSCOTCH_LOADER_CONFIG_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "runner.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    LOADER_FS_AUTO = 0,
    LOADER_FS_ON = 1,
    LOADER_FS_OFF = 2
} LoaderFullscreenMode;

typedef enum {
    LOADER_RENDERER_AUTO = 0,
    LOADER_RENDERER_MODERN_GL = 1,
    LOADER_RENDERER_LEGACY_GL = 2,
    LOADER_RENDERER_SOFTWARE = 3
} LoaderRendererMode;

typedef enum {
    LOADER_TEX_32BPP = 0,
    LOADER_TEX_16BPP = 1,
    LOADER_TEX_COMPRESSED = 2
} LoaderTexFormat;

typedef enum {
    LOADER_SURF_AUTO = 0,
    LOADER_SURF_16BPP = 1,
    LOADER_SURF_32BPP = 2
} LoaderSurfFormat;

typedef enum {
    LOADER_LOAD_MEMORY = 0,
    LOADER_LOAD_MMAP = 1,
    LOADER_LOAD_CHUNK = 2
} LoaderLoadType;

typedef enum {
    LOADER_ASPECT_NATIVE = 0,
    LOADER_ASPECT_4_3 = 1,
    LOADER_ASPECT_16_9 = 2,
    LOADER_ASPECT_1_1 = 3
} LoaderAspectMode;

typedef enum {
    LOADER_OS_WINDOWS = 0,
    LOADER_OS_LINUX = 1,
    LOADER_OS_SWITCH = 2,
    LOADER_OS_PSVITA = 3,
    LOADER_OS_ANDROID = 4
} LoaderOsPreset;

typedef enum {
    LOADER_PERF_CUSTOM = 0,
    LOADER_PERF_R36S_MAX = 1,
    LOADER_PERF_BALANCED = 2,
    LOADER_PERF_QUALITY = 3
} LoaderPerfPreset;

typedef enum {
    LOADER_PERF_HUD_OFF = 0,
    LOADER_PERF_HUD_FPS = 1,
    LOADER_PERF_HUD_COMPACT = 2,
    LOADER_PERF_HUD_DETAILED = 3
} LoaderPerfOverlayMode;

typedef enum {
    LOADER_CTRL_NATIVE_GP = 0,
    LOADER_CTRL_HYBRID_PLATFORM = 1,
    LOADER_CTRL_HYBRID_RPG = 2,
    LOADER_CTRL_KB_PLATFORM = 3,
    LOADER_CTRL_PIZZA_TOWER = 4,
    LOADER_CTRL_CUSTOM = 5
} LoaderControlProfile;

typedef enum {
    LOADER_DPAD_ARROWS = 0,
    LOADER_DPAD_WASD = 1,
    LOADER_DPAD_CUSTOM = 2
} LoaderDpadKeyMode;

typedef enum {
    LOADER_EXIT_SELECT_START = 0,
    LOADER_EXIT_HOLD_START = 1,
    LOADER_EXIT_NONE = 2
} LoaderExitHotkey;

// Logical gamepad button indices matching RunnerGamepad slots (0..15)
enum {
    LOADER_BTN_A = 0,
    LOADER_BTN_B = 1,
    LOADER_BTN_X = 2,
    LOADER_BTN_Y = 3,
    LOADER_BTN_L1 = 4,
    LOADER_BTN_R1 = 5,
    LOADER_BTN_L2 = 6,
    LOADER_BTN_R2 = 7,
    LOADER_BTN_SELECT = 8,
    LOADER_BTN_START = 9,
    LOADER_BTN_L3 = 10,
    LOADER_BTN_R3 = 11,
    LOADER_BTN_DPAD_U = 12,
    LOADER_BTN_DPAD_D = 13,
    LOADER_BTN_DPAD_L = 14,
    LOADER_BTN_DPAD_R = 15,
    LOADER_BTN_COUNT = 16
};

typedef struct {
    // General / Video
    LoaderFullscreenMode fullscreenMode;
    LoaderAspectMode aspectMode;
    LoaderOsPreset osPreset;
    int windowPreset; // 0=Auto, 1=640x480, 2=720x720, 3=960x544, 4=1280x720
    char customGamesDir[512];

    // Performance
    LoaderPerfPreset perfPreset;
    LoaderRendererMode rendererMode;
    LoaderTexFormat textureFormat;
    LoaderSurfFormat surfaceFormat;
    bool lazyTextures;
    bool lazyRooms;
    bool lazyAudio;
    LoaderLoadType loadType;
    bool vsync;
    int speedIndex;       // 0=0.5x, 1=0.75x, 2=1.0x, 3=1.25x, 4=1.5x, 5=2.0x
    int fastForwardIndex; // 0=OFF, 1=1.5x, 2=2.0x, 3=3.0x, 4=4.0x
    LoaderPerfOverlayMode perfOverlay;

    // Controls
    LoaderControlProfile controlProfile;
    bool swapABXY;
    bool stickAsDpad;
    LoaderDpadKeyMode dpadKeyMode;
    int deadzonePercent;         // 5..50
    int triggerThresholdPercent; // 10..90
    LoaderExitHotkey exitHotkey;
    bool enablePerfHotkey;  // SELECT + L1
    bool enablePauseHotkey; // SELECT + B
    bool enableTurboHotkey; // SELECT + R1
    int32_t buttonKeyMap[LOADER_BTN_COUNT];

    // Runtime tracking (not saved to INI)
    bool loaded;
    bool launchedFromGuiMenu;
    bool returnToMenuRequested;
} LoaderConfig;

typedef struct {
    bool virtualKeyDown[256];
    bool hotkeyComboUsedWhileSelectHeld;
    uint32_t startHoldFrames;
    bool prevSelectDown;
    bool prevL1Down;
    bool prevR1Down;
    bool prevBDown;
    bool prevStartDown;
} LoaderInputBridgeState;

// Global active config shared across menu, backend, and game loop.
LoaderConfig* LoaderConfig_getActive(void);

void LoaderConfig_setDefaults(LoaderConfig* cfg);
void LoaderConfig_applyPerfPreset(LoaderConfig* cfg, LoaderPerfPreset preset);
void LoaderConfig_applyControlProfile(LoaderConfig* cfg, LoaderControlProfile profile);

bool LoaderConfig_getConfigFilePath(const char* executablePath, char* outPath, size_t capacity);
bool LoaderConfig_load(LoaderConfig* cfg, const char* executablePath);
bool LoaderConfig_save(const LoaderConfig* cfg, const char* executablePath);

// Value lookup helpers
double LoaderConfig_getSpeedMultiplier(int speedIndex);
double LoaderConfig_getFastForwardMultiplier(int ffIndex);
const char* LoaderConfig_getButtonLabel(int buttonIndex);
const char* LoaderConfig_getKeyName(int32_t gmlKeyCode);
int32_t LoaderConfig_cycleKey(int32_t currentKey, int direction);

// In-game gamepad -> keyboard bridge & R36S hotkeys.
void LoaderInputBridge_reset(LoaderInputBridgeState* state);
void LoaderInputBridge_processFrame(
    LoaderInputBridgeState* state,
    const LoaderConfig* cfg,
    Runner* runner,
    bool* outTogglePerf,
    bool* outTogglePause,
    bool* outToggleTurbo,
    bool* outExitGame
);

#ifdef __cplusplus
}
#endif

#endif // BUTTERSCOTCH_LOADER_CONFIG_H
