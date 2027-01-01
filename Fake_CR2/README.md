# Fake_CR2 — Known Forged Canon `.CR2` Forensic Reference Dataset

This directory contains 19 known forged Canon EOS 5D Mark II `.CR2` RAW reference samples (`IMG_1827.CR2`–`IMG_1834.CR2`, `IMG_1837.CR2`, `IMG_1839.CR2`, `IMG_1840.CR2`–`IMG_1845.CR2`, `IMG_1853.CR2`–`IMG_1855.CR2`) archived for defensive digital media forensics and reproducibility testing.

## Documented Provenance

The 19 `.CR2` files in this directory (`IMG_1827.CR2`–`IMG_1855.CR2`) are documented non-authentic Canon EOS 5D Mark II `.CR2` reference samples preserved with immutable multi-algorithm cryptographic hashes for independent forensic verification. Zero persistent camera-body modifications after removing the CF card and zero plaintext editor/ASCII strings—which is why naive string and EXIF checks fail and independent deep-level forensic verification is required.

**Public attribution boundary (controlled disclosure):** Per-file creation-path attribution (in-camera DIGIC 4 / EDMAC injection vs. off-camera `.CR2` container manipulation) is **intentionally withheld from public disclosure** as part of the restricted forensic dossiers—**not** because the two paths are forensically indistinguishable, but to prevent adversaries from using per-file attribution to map or patch active detection criteria. On-camera hardware primitives are documented in this repository; off-camera container manipulation is documented separately in [`MediaTruth/CR2-Editor`](https://github.com/MediaTruth/CR2-Editor). Full per-file attribution and supporting raw measurements are reserved for vetted forensic laboratories, investigative journalists, and law enforcement.

## Original External Distribution Reference (Chain of Custody)

* **Canonical URL:** https://drive.google.com/file/d/1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb/view
* **Drive File ID:** `1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb`
* **HTTP `Content-Disposition` Filename:** `RAWS aerial skies japan.zip`
* **Content Type:** `application/octet-stream` (compressed `.zip` archive; `Accept-Ranges: bytes`)
* **Exact Byte Length (`Content-Length`):** `438,296,984` bytes
* **Drive Server `Last-Modified` (UTC):** `Fri, 08 Dec 2023 13:17:48 GMT` (`2023-12-08T13:17:48Z`)
* **Live Verification Timestamp (UTC):** `2026-12-29T18:42:46Z` (live HTTP `Range: bytes=438292888-438296983` verified bit-for-bit identical to local archive ZIP Central Directory tail)

**Full Archive Cryptographic Hashes (`438,296,984` bytes):**
* **MD5:** `157aa728b67c64d2617805d6bd3fa41f`
* **SHA-1:** `4b1f13a1d864bb73dda0d4c8ee60f96095c5bc02`
* **SHA-256:** `988128c8c4546506bfa618035c20afa3863042d3ae6034cf3c9e58a95eacb179`
* **SHA-512:** `13b535c3e8257551b455fbb6b0a6bd550240716cd00ceaca83197b45b0b2b624ef2d675228a0179d45fde32ea80af8a5043c065503dad553082c5d25e1b31e36`
* **SHA3-256:** `570c21acc419dfdcf8c2db8be97047de97b08466c169e90f7bf2f4e4c55ee6ec`
* **BLAKE2b:** `33a7aa2621a8510fd3c3d0528eafb4c67a717c971be055a0d210f01c040b0b3db940be5fb78c53af2e1a9c641d6a918df9055ef51240b8bc13acd2fc057b0c7b`
* **CRC32:** `456b6898`
* **Live ZIP Central Directory Tail SHA-256 (last `4,096` bytes):** `99492b30c74db7880e41e2f9a9efcaddf564b1eb03f0d191f470ce1b503a6ea7`

**Internal ZIP Central Directory Summary:**
* **Entry Count:** `19` flat `.CR2` entries at archive root (`IMG_1827.CR2`–`IMG_1834.CR2`, `IMG_1837.CR2`, `IMG_1839.CR2`, `IMG_1840.CR2`–`IMG_1845.CR2`, `IMG_1853.CR2`–`IMG_1855.CR2`); every filename, exact uncompressed byte length, and CRC32 matches `Fake_CR2/` `19/19`.
* **Container Attributes:** No enclosing folder, no `__MACOSX` directory, empty ZIP comment (`b''`), `DEFLATE` (`method=8`), `create_system=0` (`MS-DOS/Windows`), ZIP version `20/20`, `extra_len=0`.
* **Internal DOS Entry Timestamps:** `2012-01-25 07:49:00` through `2012-01-25 09:03:14` (2-second DOS granularity).

### Why Preserving This Chain of Custody Matters (Post-Hoc Alteration Risks)

Once disputed RAW files face forensic scrutiny, externally controlled cloud links cannot be treated as immutable evidence. Without locking the exact archive byte length, server `Last-Modified` timestamp, ZIP Central Directory structure, and multi-algorithm hashes alongside archived binary copies, an adversary or file owner can alter the evidentiary record after the fact through five well-known paths:

1. **Silent In-Place Drive Version Swap ("Manage Versions"):** Cloud storage platforms allow a file owner to upload a modified `RAWS aerial skies japan.zip` as a new version under the **exact same URL and File ID** (`1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb`), keeping the filename identical while replacing, scrubbing, or removing specific `.CR2` files inside. Any such replacement immediately breaks the server `Last-Modified` timestamp (`2023-12-08T13:17:48Z`), exact `438,296,984`-byte length, 4 KB ZIP tail SHA-256 (`99492b30...`), and full archive SHA-256 (`988128c8...`).
2. **Re-Zipping with Backdated Timestamps:** An actor can modify one or more `.CR2` files, backdate local file timestamps to `2012-01-25`, and re-zip them to visually mimic the original archive. Even a single altered bit changes the internal entry CRC32, compressed stream size, total archive byte length, ZIP Central Directory tail hash, archive SHA-256, and Google Drive's non-forgeable server `Last-Modified` header.
3. **Selective Omission, Unsharing, or Replacement Link:** The owner can revoke public sharing, delete `1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb`, or circulate a new link containing a smaller subset (dropping the most anomalous frames) or substituted files. Preserving all `19` binaries in `Fake_CR2/` with the original File ID, `19`-entry inventory, and `Fake_CR2/SHA256SUMS` prevents silent erasure of the original set.
4. **Post-Hoc Anti-Forensic Re-Generation / Scrubbing:** If disputed files are re-processed or re-generated to patch detected anomalies and re-released as the "original captures," their SHA-256 digests will fail to match both the `2023-12-08` archive hash and `Fake_CR2/SHA256SUMS`—exposing post-hoc alteration immediately.
5. **Attribution Reversal ("Altered After Download"):** Without a locked external archive baseline, promoters can claim researchers modified the `.CR2` files after downloading them. Recording the live Drive archive SHA-256 (`988128c8...`), `438,296,984`-byte size, and `2023-12-08T13:17:48Z` `Last-Modified` timestamp allows any independent auditor to download `1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb` directly from Google Drive and confirm bit-for-bit identity against `Fake_CR2/SHA256SUMS`.

Verify all `19` archived `.CR2` files in one command:

```bash
cd Fake_CR2 && sha256sum -c SHA256SUMS
```

## Files in This Directory

- **Cryptographic Hash Ledgers:**
  - [`SHA256SUMS`](SHA256SUMS) — Standard `sha256sum -c` verification manifest for all 19 `.CR2` files.
  - [`Hashes_of_Known_CR2_Fakes.csv`](Hashes_of_Known_CR2_Fakes.csv) — Machine-readable CSV containing multi-algorithm hashes (MD5, SHA-1, SHA-224, SHA-256, SHA-384, SHA-512, SHA3-224/256/384/512, BLAKE2b, BLAKE2s, CRC32), byte sizes, and UTC timestamps.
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
