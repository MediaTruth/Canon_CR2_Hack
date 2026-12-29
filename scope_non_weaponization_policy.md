# Scope & Non-Weaponization Policy

This repository is a **defensive security and media-forensics briefing**.

## What This Repository Establishes
* The Canon EOS 5D Mark II (DIGIC 4) has **no cryptographic hardware boundary** between its CMOS sensor LVDS interface (`0xC0400000`), physical SDRAM, and the `JPCORE` lossless JPEG encoder (`0xC0E00000`).
* Every execution primitive required to intercept and overwrite the raw SDRAM buffer prior to `.CR2` packaging has been **proven and operational in open-source software on real hardware since 2009–2013**.

## Intentional Non-Goal
* This repository **intentionally omits** a turnkey `AUTOEXEC.BIN` injector or automated `.CR2` forgery script.
* In security engineering, omitting a weaponized push-button tool is a **responsible publication boundary**—not evidence that the hardware capability is speculative or "theoretical."

## What *Is* Included for Independent Forensic Verification
* **Complete Magic Lantern 5D Mark II Source Code (1,911 Files):** The entire Magic Lantern `unified` source tree and `FIR_Tools_Legacy/` firmware utilities are archived directly in [`Magic-Lantern-5DMII/`](Magic-Lantern-5DMII/) for independent code review.
* **19 Completed Forged `.CR2` Samples:** Full-resolution forged Canon EOS 5D Mark II `.CR2` files (`IMG_1827.CR2`–`IMG_1855.CR2`) are archived directly in [`Fake_CR2/`](Fake_CR2/) together with multi-algorithm cryptographic hashes in [`Evidence.md`](Evidence.md) and [`Fake_CR2/Hashes_Of_Known_CR2_Fakes.csv`](Fake_CR2/Hashes_Of_Known_CR2_Fakes.csv) so any reviewer can verify them independently.
* **Published Forensic Proofs:** Empirical 14-bit forensic analyses are published at [mediatruth.github.io/cr2-fraud/](https://mediatruth.github.io/cr2-fraud/) and [mediatruth.github.io/articles/synthetic-deadzone-proof.html](https://mediatruth.github.io/articles/synthetic-deadzone-proof.html). Companion repository [`MediaTruth/CR2-Editor`](https://github.com/MediaTruth/CR2-Editor) documents a separate off-camera workflow distinct from this repository. Zero persistent camera-body modifications after removing the CF card and zero plaintext editor/ASCII strings—which is why naive string and EXIF checks fail and independent deep-level forensic verification is required.
* **Read-Only Verification Script:** [`read_only_cr2_geometry_optical_black_inspector.py`](read_only_cr2_geometry_optical_black_inspector.py) enables direct inspection of active vs. Optical Black (`OB_left` / `OB_top`) geometry on any `.CR2` file.
