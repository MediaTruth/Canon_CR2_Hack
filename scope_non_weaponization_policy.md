# Scope & Non-Weaponization Policy

This repository is a **defensive security and media-forensics briefing**.

## What This Repository Establishes
* The Canon EOS 5D Mark II (DIGIC 4) has **no cryptographic hardware boundary** between its CMOS sensor LVDS interface (`0xC0400000`), physical SDRAM, and the `JPCORE` lossless JPEG encoder (`0xC0E00000`).
* Every execution primitive required to intercept and overwrite the raw SDRAM buffer prior to `.CR2` packaging has been **proven and operational in open-source software on real hardware since 2009–2013**.

## Intentional Non-Goal
* This repository **intentionally omits** a turnkey `AUTOEXEC.BIN` injector or automated `.CR2` forgery script.
* In security engineering, omitting a weaponized push-button tool is a **responsible publication boundary**—not evidence that the hardware capability is speculative or "theoretical."