# PS4 GTA V Vehicle Spawner

**Intended game target:** Grand Theft Auto V, European PS4 title ID **CUSA00411**, game version **1.27**.  
**Intended console environment:** PS4 firmware 13.02 with GoldHEN 2.4b19.3.  
**Payload format:** raw flat binary **PS4.bin** for a payload loader that accepts raw BIN payloads.

## Build output
GitHub Actions uses the OpenOrbis PS4 toolchain. The linker creates an internal PS4 ELF, then `llvm-objcopy -O binary` converts its loadable sections into a flat raw `PS4.bin`. The ELF is an intermediate build file only; the published artifact is the BIN.

A successful build and flat-binary check prove the file format and compilation only. They do **not** prove Payload Guest loader compatibility, the native addresses against the European CUSA00411 executable, GoldHEN runtime compatibility, or in-game behavior. Those still require verification on the exact console/game build.

## Current functionality
- Story Mode vehicle spawner prototype.
- Current catalogue contains 65 vehicle model names.
- Menu toggle: hold R1 and press L1.
- D-pad Up/Down: browse; X: spawn; Circle: close.

## Planned work
- Complete catalogue of vehicles available by GTA Online update 1.43.
- Searchable, categorized catalogue.
- Track only vehicles spawned by this payload.
- Later: distance-based cleanup and fresh respawn of only those spawned vehicles.

No unrelated traffic or player-owned vehicles should be removed.
