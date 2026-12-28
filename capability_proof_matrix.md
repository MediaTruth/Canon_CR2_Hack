# Capability Proof Matrix: Canon EOS 5D Mark II (DIGIC 4 / Firmware 2.1.2 & Prior versions), Canon EOS 5D Mark III & Related DIGIC Cameras

This matrix separates **proven hardware capabilities** (working in open-source code on real Canon EOS 5D Mark II, III hardware since 2009 from **payload packaging** (which requires no new vulnerability).

| Pipeline Stage | Hardware Status | Public Open-Source Reference | Gap to External `.CR2` Injection |
| :--- | :--- | :--- | :--- |
| **1. Unsigned Code Execution (`AUTOEXEC.BIN`)** | **Proven on Hardware (2009–present)** | Trammell Hudson (`.fir` decryption / `fir_tool.py`); Magic Lantern `src/boot-hack.c` | None. Executes arbitrary ARMv5TE code at `0x00800000` on every cold boot. |
| **2. Read-Only ROM Hooking (CP15 I-Cache Locking)** | **Proven on Hardware (2009–present)** | Magic Lantern `src/cache_hacks.h` / `platform/5D2.212/consts.h` (`ROM0` at `0xFF810000`) | None. Redirects DryOS task execution to volatile SDRAM with zero Flash ROM edits. |
| **3. Raw SDRAM Buffer Access (`EDMAC`)** | **Proven on Hardware (2013–present)** | Magic Lantern `src/edmac.c`, `src/raw.c` (`RAW_PHOTO_EDMAC` at `0xC0F04008`) | None. Magic Lantern already reads and modifies raw buffers in SDRAM (Dual ISO, RAW video, Silent Pictures) before encoding. |
| **4. External Buffer Overwrite & `JPCORE` Packaging** | **Proven Primitive (No Public Turnkey App)** | DIGIC 4 hardware pipeline: `ObInteg` (`0xC0F0A000`) → `JPCORE` (`0xC0E00000`) | Private payload only: task-level sync + exact 14-bit bit-packed `FAKE_RAW.BIN` write + CP15 D-Cache drain. **No new exploit required.** |
