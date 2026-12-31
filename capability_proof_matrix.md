# Capability Proof Matrix: Canon EOS 5D Mark II (DIGIC 4 / All Firmware Versions 1.0.6–2.1.2, Including Primary Hacked 1.1.0 & 2.1.2), Canon EOS 5D Mark III & Related DIGIC Cameras

This matrix separates **proven hardware capabilities** (working in open-source code on real Canon EOS 5D Mark II, III hardware since 2009 from **payload packaging** (which requires no new vulnerability).

| Pipeline Stage | Hardware Status | Public Open-Source Reference | Gap to External `.CR2` Injection |
| :--- | :--- | :--- | :--- |
| **1. Unsigned Code Execution (`AUTOEXEC.BIN`)** | **Proven on Hardware (2009–present)** | Trammell Hudson (`.fir` decryption / `fir_tool.py`); Magic Lantern `src/boot-hack.c` | None. Executes arbitrary ARMv5TE code at `0x00800000` on every cold boot. |
| **2. Read-Only ROM Hooking (CP15 I-Cache Locking)** | **Proven on Hardware (2009–present)** | Magic Lantern `src/cache_hacks.h` / `platform/5D2.212/consts.h` (`ROM0` at `0xFF810000`) | None. Redirects DryOS task execution to volatile SDRAM with zero Flash ROM edits. |
| **3. Raw SDRAM Buffer Access (`EDMAC`)** | **Proven on Hardware (2013–present)** | Magic Lantern `src/edmac.c`, `src/raw.c` (`RAW_PHOTO_EDMAC` at `0xC0F04008`) | None. Magic Lantern already reads and modifies raw buffers in SDRAM (Dual ISO, RAW video, Silent Pictures) before encoding. |
| **4. External Buffer Overwrite & `JPCORE` Packaging** | **Proven Primitive (No Public Turnkey App)** | DIGIC 4 hardware pipeline: `ObInteg` (`0xC0F0A000`) → `JPCORE` (`0xC0E00000`) | Private payload only: task-level sync + exact 14-bit bit-packed `FAKE_RAW.BIN` write + CP15 D-Cache drain. **No new exploit required.** |

## Empirical Forged `.CR2` Artifacts & Companion Validation

Omitting a push-button on-camera `AUTOEXEC.BIN` forgery binary does **not** mean `.CR2` forgery is unverified or purely theoretical:

| Verification Artifact | Location | What It Independently Demonstrates |
| :--- | :--- | :--- |
| **Complete Magic Lantern Source Tree (1,911 Files)** | [`Magic-Lantern-5DMII/`](Magic-Lantern-5DMII/) (`unified` branch + `FIR_Tools_Legacy/`) | Complete, inspectable C/ARM assembly source code for every on-camera execution primitive (`boot-hack.c`, `cache_hacks.h`, `edmac.c`, `raw.c`, `dual_iso.c`, `platform/5D2.212/consts.h`, `dissect_fw.c`, `decrypt-block.c`) archived directly in this repository. |
| **19 Archived Forged `.CR2` Samples** | [`Fake_CR2/`](Fake_CR2/) (`IMG_1827.CR2`–`IMG_1855.CR2`) + [`Evidence.md`](Evidence.md) hashes | Actual full-resolution forged Canon EOS 5D Mark II `.CR2` files available for direct download and independent verification via `ExifTool`, `RawDigger`, `dcraw`, and [`read_only_cr2_geometry_optical_black_inspector.py`](read_only_cr2_geometry_optical_black_inspector.py). |
| **Separate Off-Camera Container Research** | [`MediaTruth/CR2-Editor`](https://github.com/MediaTruth/CR2-Editor) | Distinct off-camera `.CR2` container workflow documented separately; per-file creation mechanisms for the 19 archived `Fake_CR2/` samples are not publicly attributed. |
| **Multi-Domain Non-Authenticity & Supporting Case Studies** | [`Readme.md`](Readme.md#findings-to-conclusion-map-hierarchical-order-of-evidentiary-weight), [Multi-Domain Analysis (Medium)](https://medium.com/@Fastlane90/forensic-analysis-multiple-scientific-proofs-of-insertion-fraud-in-jonas-images-ae7d6a068173), [`cr2-fraud`](https://mediatruth.github.io/cr2-fraud/), [`synthetic-deadzone-proof`](https://mediatruth.github.io/articles/synthetic-deadzone-proof.html) | Converging anomalies across raw sensor data, 14-bit histograms (incl. bright `EV ~15` large dead zones as secondary context), RGB channels, Optical Black, internal EXIF/metadata, and scene physics; primary byte-level dossiers reserved for vetted audit. |
| **Out-of-Camera `.CR2` Creation (Working Proofs)** | [`CR2Editor.web.app`](https://cr2editor.web.app) ([`MediaTruth/CR2-Editor`](https://github.com/MediaTruth/CR2-Editor)) & **Magic Lantern QEMU Emulator** ([`contrib/qemu/`](Magic-Lantern-5DMII/contrib/qemu/), [upstream](https://foss.heptapod.net/magic-lantern/magic-lantern/-/tree/branch/qemu/contrib/qemu)) | Live working off-camera `.CR2` payload editor and Canon DIGIC/DryOS firmware emulator—kept strictly separate from on-camera hardware primitives. |
