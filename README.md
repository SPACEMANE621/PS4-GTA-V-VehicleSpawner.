# PS4 GTA V Vehicle Spawner

**Target:** GTA V PS4 Europe, title ID **CUSA00411**, game update **1.27**.  
**Console environment:** PS4 firmware 13.02, GoldHEN 2.4b19.3.  
**Format:** GoldHEN plugin (SPRX).

## Build

GitHub Actions builds the plugin with the OpenOrbis toolchain and GoldHEN Plugin SDK. A successful build verifies compilation and packaging; it does not prove runtime compatibility on a physical PS4.

## Runtime design

The plugin uses the GTA V 1.27 native addresses from the credited PS4 GTA V Native Caller project. It checks the 1.27 executable signature and installs a relative call at the known script execution hook so game-native calls run on GTA's script thread, once per frame. The original hook bytes are saved and restored when the plugin unloads.

The hook is deliberately rejected if the title, version signature, or relative call range does not match. This avoids silently patching an unknown executable.

## Controls

- Hold R3 and press D-pad Right: open/close menu.
- D-pad Up/Down: browse.
- X: spawn selected vehicle.
- Circle: close.

The current catalogue contains 65 vehicle model names, including the Deluxo. It is not yet the complete GTA Online vehicle catalogue.

## Installation

Copy `gta_vehicle_spawner.sprx` to:

`/data/GoldHEN/plugins/gta_vehicle_spawner.sprx`

Add this to `/data/GoldHEN/plugins.ini`:

```ini
[CUSA00411]
/data/GoldHEN/plugins/gta_vehicle_spawner.sprx
```

Enable GoldHEN plugin loading, then launch the supported game update.

## Credits and licensing

The GTA V 1.27 native address and script-hook reference is based on [2much4u/PS4-GTA-V-Native-Caller](https://github.com/2much4u/PS4-GTA-V-Native-Caller), licensed under MIT. GoldHEN hook/plugin support uses the [GoldHEN Plugin SDK](https://github.com/GoldHEN/GoldHEN_Plugins_SDK).
