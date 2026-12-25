# Empirical Evidence & Verification Anchors (Canon EOS 5D Mark II, FW 2.1.2)

This file provides concrete, reproducible anchors tying the hardware chain-of-custody break documented in `Readme.md` directly to shipped, open-source ARMv5TE code and compiled machine instructions.

## 1. Upstream Magic Lantern Source Anchors (2009–2013)

Every primitive required for post-sensor SDRAM interception already exists in public Magic Lantern code for the Canon EOS 5D Mark II (`5D2.212`, `ROM0` base `0xFF810000`):

| Pipeline Primitive | Upstream Source File | Demonstrated Capability on Real Hardware |
| :--- | :--- | :--- |
| **Cold-boot unsigned execution** | `src/boot-hack.c` | Loads `AUTOEXEC.BIN` from CF root into SDRAM (`0x00800000`) via `FROMUTIL` (`0xFFFF0000`) and NVRAM `BOOTDISK` flag |
| **ROM0 I-Cache locking hooks** | `src/cache_hacks.h` | Locks patched ARMv5TE branch lines in CP15 I-Cache over read-only Flash ROM (`0xFF810000`) |
| **Raw EDMAC register access** | `src/edmac.c` | Reads/writes DIGIC 4 EDMAC channel registers (`0xC0F04000`–`0xC0F04F00`, including `RAW_PHOTO_EDMAC` at `0xC0F04008`) |
| **Direct raw buffer modification** | `src/raw.c` & `modules/dual_iso/dual_iso.c` | Modifies 14-bit raw sensor buffers in SDRAM prior to file output |
| **Firmware 2.1.2 address map** | `platform/5D2.212/consts.h` | Standardized hardware register and task offsets for Canon FW `2.1.2` (`5D200212.FIR`) |

## 2. Compiled ARM946E-S Object Verification

Running `make && make disasm` with `arm-none-eabi-gcc -mcpu=arm946e-s -msoft-float -O2 -c` produces the following CP15 cache-coherency instructions inside `arm946_dcache_clean_and_drain`:

```asm
00000000 <arm946_dcache_clean_and_drain>:
   0:   ee17f07a    mrc     15, 0, pc, cr7, cr10, {3}   ; Test and clean D-cache line
   4:   1afffffd    bne     0 <arm946_dcache_clean_and_drain>
   8:   e3a00000    mov     r0, #0
   c:   ee070f9a    mcr     15, 0, r0, cr7, cr10, {4}   ; Drain write buffer
  10:   e12fff1e    bx      lr
```

These instructions ensure physical SDRAM holds the CPU-written buffer bytes before `JPCORE` (`0xC0E00000`) reads them via DMA.

## 3. Target Firmware Baseline

* **Official Firmware Package:** `5D200212.FIR` (Canon EOS 5D Mark II v2.1.2, released Feb 29, 2012)
* **ROM0 Load Base:** `0xFF810000` (unmodified on disk; all hooks execute in volatile SDRAM)
* **SDRAM Payload Base:** `0x00800000` (`AUTOEXEC.BIN`)
* **CF Boot Sector Offsets:** `0x40` (`EOS_DEVELOP`), `0x44` (`BOOTDISK`)

## 4. Container vs. Pixel-Physics Verification Parity

| Verification Layer | Tool / Check | Genuine 5D Mark II `.CR2` | Hardware-Packaged Overwritten `.CR2` |
| :--- | :--- | :--- | :--- |
| **Container & Huffman** | `ExifTool` / `SOF3` | Valid LJ92 lossless JPEG tables | **Passes** — encoded by real `JPCORE` (`0xC0E00000`) |
| **MakerNotes & Thermistor** | `ExifTool` | Real serial, shutter count, CMOS temp | **Passes** — populated by real DryOS firmware |
| **Embedded JPEG Preview** | `ExifTool` | Matches raw frame | **Passes** — rendered from SDRAM buffer by DIGIC 4 |
| **Optical Black Borders** | `RawDigger` (`OB_left`/`OB_top`) | ~1024 ADU floor + row/col FPN | **Passes** when donor OB borders are preserved |
