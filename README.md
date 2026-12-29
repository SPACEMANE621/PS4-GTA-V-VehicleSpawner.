# PS4 GTA V Vehicle Spawner

Target: GTA V PS4 build 1.27, running on PS4 firmware 13.02 with GoldHEN 2.4b19.3.

This repository is being built as a native PS4 payload project. It is **not** a Windows/Linux desktop program and must not be built with the host compiler.

## Build output

GitHub Actions builds `payload/PS4.elf` with the OpenOrbis PS4 toolchain and publishes it as an Actions artifact. The workflow checks that the result is an ELF64 x86-64 file before uploading it.

## Current status

The repository bootstrap and cross-build pipeline are the first step. A successful ELF format check proves the target file format only; it does not prove that the payload's GTA native addresses, runtime behavior, GoldHEN loading, or in-game controls have been tested on a console.

## Planned functionality

- Story Mode vehicle spawner.
- Searchable vehicle catalogue, grouped by vehicle type.
- GTA Online vehicles available in the GTA V 1.27 game data.
- Spawned-vehicle ownership tracking.
- Later: distance-based cleanup and fresh respawn of only vehicles created by this payload.

No unrelated traffic or player-owned vehicles should be removed by the cleanup system.
