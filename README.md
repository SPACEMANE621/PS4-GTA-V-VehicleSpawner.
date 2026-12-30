# PS4 GTA V Vehicle Spawner

**Target:** GTA V PS4 Europe, title ID **CUSA00411**, game update **1.27**.  
**Console environment:** PS4 firmware 13.02, GoldHEN 2.4b19.3.  
**Format:** GoldHEN plugin (SPRX).

## Build

GitHub Actions builds the plugin with the OpenOrbis toolchain and GoldHEN Plugin SDK. A successful build verifies compilation and packaging; it does not prove runtime compatibility on a physical PS4.

## Runtime design

The plugin follows the GTA V 1.27 Native Caller call site documented by the credited PS4 GTA V Native Caller project. It verifies both the executable version signature and the exact existing call-site bytes. The game already calls the payload slot at `0x31B61A4`; the plugin installs an absolute bridge in that slot rather than rewriting the game's call instruction. It saves the slot's original bytes and VM protection, then restores both when the plugin unloads.

If either signature check fails, installation is refused rather than patching an unknown executable. The bridge and native callback still require testing on the target PS4; a successful CI build is not proof of in-game operation.

## Controls

- Hold R3 and press D-pad Right: open/close menu.
- D-pad Up/Down: browse.
- X: spawn selected vehicle.
- Circle: close.

The catalogue now contains 93 model entries, including wacky and special vehicles intended for the user's PS4 1.27 / GTA Online 1.43-era target: Space Docker, BF Raptor, Rat Rod, Ramp Buggy, Phantom Wedge, Rocket Voltic, Ruiner 2000, Blazer Aqua, Technical Aqua, Wastelander, Armored Boxville, Deluxo, Stromberg, Thruster, and other Doomsday-era vehicles. Model availability is checked at spawn time with the game's vehicle-model natives; entries unavailable in this exact executable are rejected with a notification. A model being present in the menu does not by itself prove it is present in the target game data.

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
