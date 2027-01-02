/*
 * edmac_hook_reference.c
 *
 * Non-weaponized architectural reference illustrating the existing Magic Lantern
 * execution primitives on the Canon EOS 5D Mark II (DIGIC 4, all firmware
 * versions 1.0.6-2.1.2, including primary hacked firmware 1.1.0 through 2.1.2).
 *
 * Purpose:
 *   Demonstrates the documented ROM0/CP15 cache-locking pattern, the
 *   RAW_PHOTO_EDMAC (0xC0F04008) buffer address register layout, and the
 *   ARM946E-S D-Cache clean/drain sequence required before JPCORE (0xC0E00000)
 *   reads physical SDRAM.
 *
 *
 * Hardware vs. Firmware Scope Note:
 *   The DIGIC 4 physical memory map and MMIO register addresses below
 *   (BootROM, ROM0 base, SDRAM load base, LVDS, EDMAC, ObInteg, JPCORE)
 *   are fixed silicon hardware addresses shared across Canon EOS 5D Mark II
 *   firmware versions (1.0.6-2.1.2, including primary hacked firmware 1.1.0
 *   and final firmware 2.1.2). Firmware-specific DryOS ROM function addresses
 *   vary by release and are documented in the archived per-version stub and
 *   constant files below.
 *
 * Official upstream Magic Lantern repository:
 *   https://foss.heptapod.net/magic-lantern/magic-lantern
 *   (branch/default for legacy 1.0.7/1.1.0/2.0.4/2.0.8 stubs & FIR tools;
 *    branch/unified for boot-hack.c, cache_hacks.h, edmac.c, 5D2.212)
 *
 * Archived mirror in Magic-Lantern-5DMII/ (2009-2013):
 *   - FIR_Tools_Legacy/stubs-5d2.107.S (Firmware 1.0.7 ROM stubs)
 *   - FIR_Tools_Legacy/stubs-5d2.110.S (Firmware 1.1.0 ROM stubs — primary hacked FW)
 *   - FIR_Tools_Legacy/stubs-5d2.204.S (Firmware 2.0.4 ROM stubs)
 *   - FIR_Tools_Legacy/stubs-5d2.208.S (Firmware 2.0.8 ROM stubs)
 *   - FIR_Tools_Legacy/bootflags.c, reboot.c, pack-fir.c (Legacy 1.1.0 boot/FIR tools)
 *   - src/boot-hack.c                  (AUTOEXEC.BIN load at 0x00800000 & DryOS hook)
 *   - src/cache_hacks.h                (CP15 I-Cache locking over read-only ROM0)
 *   - src/edmac.c                      (EDMAC channel register read/write helpers)
 *   - platform/5D2.212/consts.h        (Firmware 2.1.2 constants & addresses)
 */

#include <stdint.h>

/* --------------------------------------------------------------------------
 * Canon EOS 5D Mark II (All Firmware Versions 1.0.6-2.1.2, incl. 1.1.0 & 2.1.2)
 * Physical Memory & MMIO Constants
 * -------------------------------------------------------------------------- */
#define BOOTROM_BASE        0xFFFF0000UL  /* Immutable FROMUTIL bootloader */
#define ROM0_BASE           0xFF810000UL  /* Read-only DryOS Flash ROM */
#define SDRAM_PAYLOAD_BASE  0x00800000UL  /* AUTOEXEC.BIN load address */

#define LVDS_SENSOR_BASE    0xC0400000UL  /* 14-bit CMOS LVDS receiver */
#define EDMAC_BASE          0xC0F04000UL  /* EDMAC channel register bank */
#define RAW_PHOTO_EDMAC     0xC0F04008UL  /* Raw photo DMA channel */
#define OB_INTEG_BASE       0xC0F0A000UL  /* Optical Black integrator */
#define JPCORE_BASE         0xC0E00000UL  /* Lossless JPEG (SOF3 / LJ92) */

/* Offset inside an EDMAC channel holding the physical SDRAM destination pointer */
#define EDMAC_REG_ADDR_OFF  0x08UL
#define EDMAC_REG_SIZE_OFF  0x10UL

/* Uncropped 5D Mark II sensor readout geometry (includes OB_left / OB_top) */
#define SENSOR_FULL_WIDTH   5792U
#define SENSOR_FULL_HEIGHT  3804U
#define SENSOR_ACTIVE_W     5616U
#define SENSOR_ACTIVE_H     3744U

/* --------------------------------------------------------------------------
 * 1. Read-Only Register Inspection Helper
 *    Matches Magic Lantern's direct MMIO register reads for EDMAC channels.
 * -------------------------------------------------------------------------- */
static inline uint32_t mmio_read32(uintptr_t addr) {
    return *(volatile uint32_t *)addr;
}

typedef struct {
    uint32_t sdram_buffer_addr;
    uint32_t transfer_size_reg;
} edmac_state_t;

void inspect_raw_photo_edmac(edmac_state_t *out) {
    if (!out) {
        return;
    }
    /* Read the physical SDRAM destination address populated by DryOS
     * before RAW_PHOTO_EDMAC streams 14-bit sensor data from LVDS. */
    out->sdram_buffer_addr = mmio_read32(RAW_PHOTO_EDMAC + EDMAC_REG_ADDR_OFF);
    out->transfer_size_reg = mmio_read32(RAW_PHOTO_EDMAC + EDMAC_REG_SIZE_OFF);
}

/* --------------------------------------------------------------------------
 * 2. ARMv5TE (ARM946E-S) D-Cache Clean & Write-Buffer Drain Stub
 *    Required for cache coherency whenever the CPU writes to SDRAM before
 *    a hardware DMA engine (such as JPCORE at 0xC0E00000) reads it.
 * -------------------------------------------------------------------------- */
static inline void arm946_dcache_clean_and_drain(void) {
#if defined(__arm__)
    /* Clean entire D-cache (test/clean loop) and drain write buffer via CP15 */
    __asm__ __volatile__(
        "1: mrc p15, 0, r15, c7, c10, 3\n" /* Test and clean D-cache line */
        "   bne 1b\n"
        "   mov r0, #0\n"
        "   mcr p15, 0, r0, c7, c10, 4\n"  /* Drain write buffer */
        :
        :
        : "r0", "cc", "memory"
    );
#endif
}

/* --------------------------------------------------------------------------
 * 3. Architectural Boundary Note (No Injection Implemented)
 *    In Canon's DIGIC 4 pipeline:
 *      CMOS -> LVDS (0xC0400000) -> RAW_PHOTO_EDMAC (0xC0F04008) -> SDRAM
 *           -> ObInteg (0xC0F0A000) -> JPCORE (0xC0E00000) -> .CR2 on CF
 *
 *    No cryptographic signature or hardware boundary protects SDRAM between
 *    RAW_PHOTO_EDMAC completion and JPCORE read. Calling
 *    arm946_dcache_clean_and_drain() after a task-context SDRAM write ensures
 *    JPCORE encodes the modified physical memory into a structurally valid .CR2.
 * -------------------------------------------------------------------------- */
