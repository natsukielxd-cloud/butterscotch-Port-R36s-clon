#!/bin/bash

if [ -d "/opt/system/Tools/PortMaster/" ]; then
  controlfolder="/opt/system/Tools/PortMaster"
elif [ -d "/opt/tools/PortMaster/" ]; then
  controlfolder="/opt/tools/PortMaster"
elif [ -d "/roms/ports/PortMaster/" ]; then
  controlfolder="/roms/ports/PortMaster"
elif [ -d "/roms2/ports/PortMaster/" ]; then
  controlfolder="/roms2/ports/PortMaster"
else
  controlfolder=""
fi

if [ -n "$controlfolder" ] && [ -f "$controlfolder/control.txt" ]; then
  source "$controlfolder/control.txt"
  if [ -n "${CFW_NAME:-}" ] && [ -f "${controlfolder}/mod_${CFW_NAME}.txt" ]; then
    source "${controlfolder}/mod_${CFW_NAME}.txt"
  fi
  if command -v get_controls >/dev/null 2>&1; then
    get_controls
  fi
fi

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
if [ -x "$SCRIPT_DIR/build-r36s/butterscotch" ]; then
  GAMEDIR="$SCRIPT_DIR/build-r36s"
elif [ -x "$SCRIPT_DIR/gmlloader/butterscotch" ]; then
  GAMEDIR="$SCRIPT_DIR/gmlloader"
elif [ -x "$SCRIPT_DIR/butterscotch" ]; then
  GAMEDIR="$SCRIPT_DIR"
else
  echo "Error: butterscotch executable not found next to $(basename "$0")" >&2
  exit 1
fi

cd "$GAMEDIR" || exit 1

if [ -n "${sdl_controllerconfig:-}" ]; then
  export SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig"
fi
export BUTTERSCOTCH_MENU_FULLSCREEN=1
export BUTTERSCOTCH_GAMES_DIR="$GAMEDIR/games:$SCRIPT_DIR/games:$SCRIPT_DIR/build/games:$SCRIPT_DIR/roms/gml"

mkdir -p "$GAMEDIR/games"
chmod +x "$GAMEDIR/butterscotch" 2>/dev/null || true

./butterscotch --gui-menu > "$GAMEDIR/log.txt" 2>&1
