# Magic Lantern (Canon EOS 5D Mark II) — Reference Source & In-Camera `.CR2` Fabrication Pipeline

This directory archives the Magic Lantern `unified` source tree alongside legacy firmware unpacking utilities in [`FIR_Tools_Legacy/`](FIR_Tools_Legacy/). In the context of this repository (see [`../Readme.md`](../Readme.md), [`../capability_proof_matrix.md`](../capability_proof_matrix.md), and [`../edmac_hook_reference.c`](../edmac_hook_reference.c)), these open-source components document the exact on-camera execution primitives that make **in-camera fabricated `.CR2` generation** possible on Canon EOS 5D Mark II (DIGIC 4 / DryOS) hardware.

## How These Primitives Enable In-Camera Fabricated `.CR2` Generation

Magic Lantern runs as an independent ARMv5TE program loaded from the CompactFlash card alongside Canon's official DryOS firmware. While originally created for legitimate photography and cinema enhancements (such as Dual ISO, RAW video, and Silent Pictures), the same four hardware-level primitives remove any cryptographic chain of custody between the CMOS sensor and the written `.CR2` file:

1. **Firmware Unpacking & Unsigned Code Execution (`AUTOEXEC.BIN`)**  
   Legacy `.FIR` reverse-engineering utilities (`dissect_fw.c`, `decrypt-block.c`, `pack-fir.c`, and `fir_tool.py`) enabled unpacking Canon firmware updates and packing valid `.FIR` installers to set the camera's NVRAM `BOOTDISK` flag. Once enabled, [`src/boot-hack.c`](src/boot-hack.c) boots arbitrary unsigned ARMv5TE code (`AUTOEXEC.BIN`) into SDRAM at `0x00800000` on every cold start.

2. **Read-Only ROM Hooking (`CP15` I-Cache Locking)**  
   Using [`src/cache_hacks.h`](src/cache_hacks.h) ([upstream](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/cache_hacks.h)) and per-firmware addresses in [`FIR_Tools_Legacy/stubs-5d2.110.S`](FIR_Tools_Legacy/stubs-5d2.110.S) ([upstream FW `1.1.0`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/stubs-5d2.110.S), plus upstream [`1.0.7`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/stubs-5d2.107.S)/[`2.0.4`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/stubs-5d2.204.S)/[`2.0.8`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/stubs-5d2.208.S) stubs) and [`platform/5D2.212/consts.h`](platform/5D2.212/consts.h) ([upstream FW `2.1.2`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/platform/5D2.212/consts.h)), execution over read-only Flash `ROM0` (`0xFF810000`) can be redirected into volatile SDRAM hooks without modifying persistent firmware ROM.

3. **Raw SDRAM Buffer Interception (`EDMAC`)**  
   [`src/edmac.c`](src/edmac.c) ([upstream](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/edmac.c)) and [`src/raw.c`](src/raw.c) ([upstream](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/raw.c)) provide direct read/write access to the raw capture buffers managed by `RAW_PHOTO_EDMAC` (`0xC0F04008`), allowing code running in DryOS task context to inspect or replace the 14-bit raw Bayer frame stored in physical SDRAM after CMOS LVDS (`0xC0400000`) readout.

4. **Native `JPCORE` Packaging into a Structurally Valid `.CR2`**  
   No hardware boundary or cryptographic signature protects SDRAM between `RAW_PHOTO_EDMAC` completion, `ObInteg` (`0xC0F0A000`), and the `JPCORE` lossless JPEG encoder (`0xC0E00000`). When an external 14-bit Bayer payload is written into the raw SDRAM buffer and flushed via an ARM946E-S CP15 D-Cache clean and write-buffer drain, Canon's own `JPCORE` ASIC and DryOS writer package the fabricated image into a `.CR2` container with authentic camera MakerNotes, SOF3 lossless JPEG compression, and matching embedded previews.

> **Scope Notice:** This directory is provided strictly as a defensive security and media-forensics reference (see [`../scope_non_weaponization_policy.md`](../scope_non_weaponization_policy.md)). No turnkey `.CR2` forgery payload is included.

## References

- **`fir_tool.py` discussion (`ml-devel`):** https://groups.google.com/g/ml-devel/c/efCBcqAh-uM
- **`dissect_fw.c`** ([local copy](FIR_Tools_Legacy/dissect_fw.c)): https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/dissect_fw.c
- **`decrypt-block.c`** ([local copy](FIR_Tools_Legacy/decrypt-block.c)): https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/decrypt-block.c
- **`pack-fir.c`:** https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/pack-fir.c
- **`src/boot-hack.c`** ([local copy](src/boot-hack.c)): https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/boot-hack.c
