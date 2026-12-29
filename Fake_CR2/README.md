# Fake_CR2 — Known Forged Canon `.CR2` Forensic Reference Dataset

This directory contains 19 known forged Canon EOS 5D Mark II `.CR2` RAW reference samples (`IMG_1827.CR2`–`IMG_1834.CR2`, `IMG_1837.CR2`, `IMG_1839.CR2`, `IMG_1840.CR2`–`IMG_1845.CR2`, `IMG_1853.CR2`–`IMG_1855.CR2`) archived for defensive digital media forensics and reproducibility testing.

## Documented Provenance

The 19 `.CR2` files in this directory (`IMG_1827.CR2`–`IMG_1855.CR2`) are documented non-authentic Canon EOS 5D Mark II `.CR2` reference samples preserved with immutable multi-algorithm cryptographic hashes for independent forensic verification. Zero persistent camera-body modifications after removing the CF card and zero plaintext editor/ASCII strings—which is why naive string and EXIF checks fail and independent deep-level forensic verification is required.

**Public attribution boundary:** This repository does **not** publicly assign a single creation mechanism (in-camera DIGIC 4 / EDMAC injection vs. off-camera `.CR2` container manipulation) to each individual file. On-camera hardware primitives are documented in this repository, while off-camera container manipulation is documented separately in [`MediaTruth/CR2-Editor`](https://github.com/MediaTruth/CR2-Editor). Per-file forensic dossiers are reserved for controlled verification by vetted forensic laboratories, investigative journalists, and institutional auditors.

## Original External Distribution Reference (Chain of Custody)

* **Original Share Link:** https://drive.google.com/file/d/1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb/view
* **Drive File ID:** `1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb`
* **Archive Filename:** `RAWS aerial skies japan.zip`
* **File Type / Reported Size:** Compressed archive (`.zip`), `418 MB`
* **Drive Created / Last Modified:** `Dec 8, 2023` (metadata observed unchanged on `Dec 29, 2026`)

Because externally hosted cloud files can be silently swapped via version history or removed, the `19` `.CR2` files archived here and their cryptographic manifests lock the exact byte state as originally distributed. Verify all `19` files in one command:

```bash
cd Fake_CR2 && sha256sum -c SHA256SUMS
```

## Files in This Directory

- **Cryptographic Hash Ledgers:**
  - [`SHA256SUMS`](SHA256SUMS) — Standard `sha256sum -c` verification manifest for all 19 `.CR2` files.
  - [`Hashes_Of_Known_CR2_Fakes.csv`](Hashes_Of_Known_CR2_Fakes.csv) — Machine-readable CSV containing multi-algorithm hashes (MD5, SHA-1, SHA-224, SHA-256, SHA-384, SHA-512, SHA3-224/256/384/512, BLAKE2b, BLAKE2s, CRC32), byte sizes, and UTC timestamps.
  - [`Hashes_of_Known_CR2_Fakes.txt`](Hashes_of_Known_CR2_Fakes.txt) — Plain-text multi-algorithm hash ledger.
- **Forensic `.CR2` Samples (19 files):**
  - `IMG_1827.CR2`, `IMG_1828.CR2`, `IMG_1829.CR2`, `IMG_1830.CR2`, `IMG_1831.CR2`, `IMG_1832.CR2`, `IMG_1833.CR2`, `IMG_1834.CR2`
  - `IMG_1837.CR2`, `IMG_1839.CR2`
  - `IMG_1840.CR2`, `IMG_1841.CR2`, `IMG_1842.CR2`, `IMG_1843.CR2`, `IMG_1844.CR2`, `IMG_1845.CR2`
  - `IMG_1853.CR2`, `IMG_1854.CR2`, `IMG_1855.CR2`

## Related Documentation & Tools

- [Full Technical Briefing (`../Readme.md`)](../Readme.md)
- [Empirical Evidence & Hash Verification (`../Evidence.md`)](../Evidence.md)
- [Read-Only CR2 Geometry & Optical Black Inspector (`../read_only_cr2_geometry_optical_black_inspector.py`)](../read_only_cr2_geometry_optical_black_inspector.py)
- [Scope & Non-Weaponization Policy (`../scope_non_weaponization_policy.md`)](../scope_non_weaponization_policy.md)
