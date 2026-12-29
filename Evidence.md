# Empirical Evidence & Verification Anchors (Canon EOS 5D Mark II)

This file provides concrete, reproducible anchors tying the hardware chain-of-custody break documented in `Readme.md` directly to shipped, open-source ARMv5TE code and compiled machine instructions.

## Why Forensics Is Needed—and Why Downplaying Forged RAW Images Is Harmful

Image manipulation and anti-forensic activity are far higher today than the public realizes, directly eroding the evidentiary ground society still trusts. Canon `.CR2` RAW files have long been treated as uneditable digital negatives. When **forged `.CR2` images** are downplayed or dismissed instead of examined forensically, the harm falls directly on real people, institutions, and public trust.

### The Human Cost: When a Forged RAW Is Not Challenged

Imagine someone violently assaults a victim. Next, the perpetrator turns to someone who produces **forged `.CR2` RAW files**—placing the suspect in a different location with a matching date, timestamp, and structurally valid camera container—and submits those forged RAWs to a court as an alibi.

When reviewers, platforms, or automated systems downplay the reality of forged RAWs and accept the container at face value, the burden falls on the harmed person to disprove a file everyone assumes is untouched. A single forged RAW that goes unchallenged can walk a guilty perpetrator free and deny a victim justice.

### Why Catching Forged Images Matters Across Society

The exact same harm repeats wherever society depends on visual proof:

* **Violent Crime & Framing:** Forged RAWs can manufacture false alibis for guilty offenders—or be planted as "original camera evidence" to frame innocent people.
* **Political & Civic Deception:** Forged "unmodified RAW" photographs, often paired with real-world background stories, can mislead voters, smear public figures, or trigger public crises before verification catches up.
* **Harassment, Blackmail & Defamation:** Forged "original camera RAWs" can be weaponized to fabricate compromising scenes, extort private citizens, destroy careers and families, or silence journalists and whistleblowers.
* **Public Safety, Regulatory & Insurance Fraud:** Falsified accident scenes, safety inspections, crisis documentation, and legal claims exploit every institution that still treats a `.CR2` container as optical truth.

### The Harm of Downplaying Forgeries

Downplaying **forged images**—or meeting forensic warnings with reflexive doubt while trusting well-packaged containers—does not stay neutral. It gives manipulators cover to run elaborate deceptions at scale while dismantling society's shared standard of truth. Independent forensic work that detects and proves forged media is essential to public safety and social trust, and must be given the seriousness and value it deserves.

---

## 1. Upstream Magic Lantern Source Anchors (2009–2013)

Every primitive required for post-sensor SDRAM interception already exists in public Magic Lantern code for the Canon EOS 5D Mark II (`5D2.212`, `ROM0` base `0xFF810000`):

| Pipeline Primitive | Upstream Source File | Demonstrated Capability on Real Hardware | 
| ----- | ----- | ----- | 
| **Cold-boot unsigned execution** | `Magic-Lantern-5DMII/src/boot-hack.c` (`RELOCADDR`, `RESTARTSTART`, `ml_reserved_mem`, line 815) | Loads and relocates `AUTOEXEC.BIN` from CF root into reserved SDRAM (`0x00800000`) via `FROMUTIL` (`0xFFFF0000`) and NVRAM `BOOTDISK` flag | 
| **ROM0 I-Cache locking hooks** | `Magic-Lantern-5DMII/src/cache_hacks.h` (`icache_lock()`, `dcache_lock()`, `dcache_unlock()`, lines 314–459) | Locks patched ARMv5TE branch lines in CP15 I-Cache over read-only Flash ROM (`0xFF810000`) | 
| **Raw EDMAC register access** | `src/edmac.c` | Reads/writes DIGIC 4 EDMAC channel registers (`0xC0F04000`–`0xC0F04F00`, including `RAW_PHOTO_EDMAC` at `0xC0F04008`) | 
| **Direct raw buffer modification** | `src/raw.c` & `modules/dual_iso/dual_iso.c` | Modifies 14-bit raw sensor buffers in SDRAM prior to file output | 
| **Firmware 2.1.2 address map** | `platform/5D2.212/consts.h` | Standardized hardware register and task offsets for Canon FW `2.1.2` (`5D200212.FIR`) | 

## 2. Compiled ARM946E-S Object Verification

Running `make && make disasm` with `arm-none-eabi-gcc -mcpu=arm946e-s -msoft-float -O2 -c` produces the following CP15 cache-coherency instructions inside `arm946_dcache_clean_and_drain`:

```
00000000 <arm946_dcache_clean_and_drain>:
   0:   ee17f07a    mrc     15, 0, pc, cr7, cr10, {3}   ; Test and clean D-cache line
   4:   1afffffd    bne     0 <arm946_dcache_clean_and_drain>
   8:   e3a00000    mov     r0, #0
   c:   ee070f9a    mcr     15, 0, r0, cr7, cr10, {4}   ; Drain write buffer
  10:   e12fff1e    bx      lr

```

These instructions ensure physical SDRAM holds the CPU-written buffer bytes before `JPCORE` (`0xC0E00000`) reads them via DMA.

## 3. Target Firmware Baseline

* **Official Firmware Package:** `5D200212.FIR` (Canon EOS 5D Mark II v2.1.2, released Feb 29, 2012 and prior versions)

* **ROM0 Load Base:** `0xFF810000` (unmodified on disk; all hooks execute in volatile SDRAM)

* **SDRAM Payload Base:** `0x00800000` (`AUTOEXEC.BIN`)

* **CF Boot Sector Offsets:** `0x40` (`EOS_DEVELOP`), `0x44` (`BOOTDISK`)

## 4. Container vs. Pixel-Physics Verification Parity

| Verification Layer | Tool / Check | Genuine 5D Mark II `.CR2` | Hardware-Packaged Overwritten `.CR2` | 
| ----- | ----- | ----- | ----- | 
| **Container & Huffman** | `ExifTool` / `SOF3` | Valid LJ92 lossless JPEG tables | **Passes** — encoded by real `JPCORE` (`0xC0E00000`) | 
| **MakerNotes & Thermistor** | `ExifTool` | Real serial, shutter count, CMOS temp | **Passes** — populated by real DryOS firmware | 
| **Embedded JPEG Preview** | `ExifTool` | Matches raw frame | **Passes** — rendered from SDRAM buffer by DIGIC 4 | 
| **Optical Black Borders** | `RawDigger` (`OB_left`/`OB_top`) | \~1024 ADU floor + row/col FPN | **Passes** when donor OB borders are preserved | 

## 5. Cryptographic Hashes of Known Fake `.CR2` Files

* **Total Files:** `19` unique `.CR2` files archived in `Fake_CR2/` (`IMG_1827.CR2` – `IMG_1855.CR2`)

* **Generated (UTC):** `2026-12-24T18:24:35Z`

* **Companion Dataset:** `Hashes_Of_Known_CR2_Fakes.csv` (full multi-algorithm table)

* **Standard Checksum Manifest:** `Fake_CR2/SHA256SUMS` (`cd Fake_CR2 && sha256sum -c SHA256SUMS`)

### Original External Distribution Archive (`RAWS aerial skies japan.zip`) & Chain-of-Custody Lock

* **Canonical URL:** https://drive.google.com/file/d/1JT0KOI1yJEtZVzdQtVBHWzyKujFDlBrb/view <img width="1587" height="877" alt="image" src="https://github.com/user-attachments/assets/8d5ce056-9382-4f00-9993-f8ee9fff6f9a" />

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

### Summary Table (MD5 / SHA-1 / SHA-256 / CRC32)

| \# | Filename | Size (Bytes) | Modified (UTC) | MD5 | SHA-1 | SHA-256 | CRC32 | 
| ----- | ----- | ----- | ----- | ----- | ----- | ----- | ----- | 
| 1 | `IMG_1827.CR2` | 23,924,675 | `2023-12-10T05:50:00Z` | `30cd3903e64d17476e75b6d0d1803be8` | `974d9c1e53da19b671926e95396982b1050f3fb4` | `56e0b77b5992e5c158b3c70c66ac7672139393849b0ecd1028cd30d332f08ac7` | `439930bc` | 
| 2 | `IMG_1828.CR2` | 24,513,230 | `2023-12-10T05:50:02Z` | `8643a894a254d5c446346cf7f47956ed` | `f15920198f8055bf83a77dc3436771734700121c` | `27f242dfcb4d3e394e6c78df42557721b23a264e49cdac2ac34ec82316bd3c1c` | `c952e439` | 
| 3 | `IMG_1829.CR2` | 24,627,179 | `2023-12-10T05:50:02Z` | `67a0363e895f77e8440a2a0b14d5dd57` | `2e5256e27bb3f940a749ba0f4bc72c0704938c9f` | `5a189e2ce8e1ac5a1d347a29bc9c605880210632892883f15de3cd3b51ca705f` | `1a5befb3` | 
| 4 | `IMG_1830.CR2` | 24,060,914 | `2023-12-10T05:50:02Z` | `b93e13336f4ab0b766986388b779b03c` | `20b04e85286bafa184c7fd5c2bc29278653736b9` | `83877d40da0dd4054e9d78a4b53a1e877883b2af33732ea43cbb10c115456592` | `8700fa7f` | 
| 5 | `IMG_1831.CR2` | 24,273,807 | `2023-12-10T05:50:02Z` | `45fd1a864c5941692e1f30cae70b6d45` | `fa948a90c08d1a84f3810213650f4289b90859c4` | `43efde0db8b8cbaa778c5d4d577833bcb947fc69fbe22bbdea4a24b4a6bc8d3d` | `9a1d0125` | 
| 6 | `IMG_1832.CR2` | 24,668,919 | `2023-12-10T05:50:04Z` | `e99b271976305375b5f6d7a3254504b1` | `8a0a5bcc39de52a8f5f491f390b5fd39ca0d48f5` | `b608cd7bb32a65edd3f990d34f3a2134c7e48f64a393b2626e11e4129a46e87c` | `6a0ab5f2` | 
| 7 | `IMG_1833.CR2` | 24,237,332 | `2023-12-10T05:50:04Z` | `356984b2ac4f5510bd593badc9a1bd9e` | `b1179ec2e6bc057e91ae124b71dc614e40e43a56` | `8289f187ea6c84c0d29386967c157f44e3d8131c5d945203f46ab05bcff97a0c` | `65b2a613` | 
| 8 | `IMG_1834.CR2` | 24,513,042 | `2023-12-10T05:50:06Z` | `ce73defc6d009853b9f4fe37e997df8d` | `be7bfae129c195186d089d981743a631f60431c5` | `c03422206b4b9975c28a1b02850047af8f65c1716e799a8b2fd8bd06f7876a84` | `e6ab4063` | 
| 9 | `IMG_1837.CR2` | 22,785,283 | `2023-12-10T05:50:06Z` | `6c2106c090505dae916dbcc9d444b4c1` | `34c7ab35d6c55d953484f758e87fd078f1bd2c9c` | `e405cf16210cbbc2ae45d20b105ffbf9e111c05deb3236a848aa70b0a9964e4e` | `f01f6334` | 
| 10 | `IMG_1839.CR2` | 22,886,536 | `2023-12-10T05:50:06Z` | `e3565dcc7d11d31c20243265d5b58aa7` | `5936d7d2e7a7ea0b143a6e6fa8cf671dc426f291` | `2d398c485946bc71dadfc7ebeb8bba9d8f4dc47f18311806c180deaed447361c` | `070fe7e9` | 
| 11 | `IMG_1840.CR2` | 23,262,670 | `2023-12-10T05:50:06Z` | `9136505a7f2cdf417a97acfe7e4cb80b` | `a9f9d86932bf480267f28c73ad3c78e78c10e078` | `b3e7ac7a3539b0d1b8816e6b32ffae46ea7c604b7ba4510fba1e461c664a56c9` | `48ec1897` | 
| 12 | `IMG_1841.CR2` | 23,293,633 | `2023-12-10T05:50:08Z` | `5523d77e0401bdeb288cc13d89d7f256` | `49344abb198e3abdcabee4009cb52ebea381c727` | `7afa95731eb78fc7622dfa2899de916a76c70723d85a2c30003e09fdc30c63d5` | `c8e22f95` | 
| 13 | `IMG_1842.CR2` | 23,206,650 | `2023-12-10T05:50:08Z` | `d77eb10dd69dbcaa648c97487fdafa2e` | `6a07bd070d0cd9095adf923d6e5a31faa5100bba` | `ee44be32a7a29c56c494e428bc08e110ebbf88b324dcd57becf77410d8a2c2a8` | `0c79544e` | 
| 14 | `IMG_1843.CR2` | 23,094,112 | `2023-12-10T05:50:08Z` | `edbfb50e359839bc64b171e50711db5b` | `0a58715872db78af4179ec6a3d79d9daa56d67fc` | `2e962b47d34cdb9bced22f83fd070212c771f8edd09cea749dd54de7c78c1150` | `f22092f0` | 
| 15 | `IMG_1844.CR2` | 23,237,905 | `2023-12-10T05:50:10Z` | `c022b6fc83dae90c260377b194ddf12d` | `7aea8e05d6121fdd98b92512d37d1955e37ef008` | `dda1b7e11247af8c0db40ffee7f63c9aecfaa850db9f4f42ce99b8d2408b359b` | `d418042a` | 
| 16 | `IMG_1845.CR2` | 23,042,197 | `2023-12-10T05:50:12Z` | `9061fe6d3637a8e5fb3182a3bed3fbb8` | `52ded6ab4bcfd6a56f658fa5c975895d708dc038` | `2edf9f6af03540d41e88264c69dcbd801d322e7923894a2211d048387206c617` | `c50d1623` | 
| 17 | `IMG_1853.CR2` | 23,739,964 | `2023-12-10T05:50:12Z` | `9817e31ce10f600261de4dec4cc5fdcc` | `b98dd6ac5aa010f4303d6ca84adcefe3db12509b` | `589931852056357fa7e7197d313eb6c5d7a174fbf087a952041b874dc92d286f` | `ba03d958` | 
| 18 | `IMG_1854.CR2` | 23,671,898 | `2023-12-10T05:50:14Z` | `548d26ad5e7152706b8a7a56f8de1312` | `2641bf31c90409111d6b2f0c9504e15f1c4052b0` | `008cf02db10f326408bf97474502dc3c0c6ed4fa728021834c54d43e3ed792f4` | `04005353` | 
| 19 | `IMG_1855.CR2` | 23,604,913 | `2023-12-10T05:50:14Z` | `1f9d15884c746fe6edde34d9f74d6731` | `92090728e63006413157af89f4a5924888c89975` | `36d339dfba19b5d9345ab7822e8437a6fc19118594e7fadefe4fa9ca3894eaf7` | `c313c220` | 

### Full Multi-Algorithm Hashes (`Hashes_Of_Known_CR2_Fakes.csv`)

#### \[1/19\] `IMG_1827.CR2`

* **Size (Bytes):** `23924675`

* **Modified (UTC):** `2023-12-10T05:50:00Z`

* **MD5:** `30cd3903e64d17476e75b6d0d1803be8`

* **SHA-1:** `974d9c1e53da19b671926e95396982b1050f3fb4`

* **SHA-224:** `243cda2eeb1d0d48c8c54b6f67b81b1cabc3e3fa6322883940b68212`

* **SHA-256:** `56e0b77b5992e5c158b3c70c66ac7672139393849b0ecd1028cd30d332f08ac7`

* **SHA-384:** `ba29f3eeaaafaf0c28727cb1a7a9a630edcbb546c385a3da1e1e9366ede0c70b1fadc4a0eadeadf711844b0a2f018ad5`

* **SHA-512:** `081a0ab74c7030817722d779efc935ccdd57753d3ce615c41aeb62c7efd835cf315c707d871d53075c8190cd564955772e82297a1a92b60c47e9a069a8c3c14f`

* **SHA3-224:** `01aeda81df757ec941bd6d8e918bda969378809966af800c186403b7`

* **SHA3-256:** `1d6512eded3e3e1732dbb7946467fc24cfebf3661d24a9a9a61b5d8f82f2e2f7`

* **SHA3-384:** `bfa1f9591e7c0841f597c6141f38ab0d1ee40d666b99a3fc503920020d86074a96da9bf8b80a5a92d9b7788e0529a112`

* **SHA3-512:** `5c71c710a236d2558bc5f5e6ce0825aa7e682b4e0b520390e3a64bfcb649cee4963d40b71c223b2a9fba77b06baadb0799e65b186fc25503577ab1b531f0d2c6`

* **BLAKE2b:** `3973f73e0a6eea76c46fd5ab148617fa93d5e9c587a2006a5ce77c26138620dd895cf936e83cf0e2d69013ac331d4573423fea80e0f46a4ebe3f8dfac8f43ec5`

* **BLAKE2s:** `ad4d9b1ad58f85f25f89b5abfe74e6829565f30d16e5b1485fdffa102dd192af`

* **CRC32:** `439930bc`

#### \[2/19\] `IMG_1828.CR2`

* **Size (Bytes):** `24513230`

* **Modified (UTC):** `2023-12-10T05:50:02Z`

* **MD5:** `8643a894a254d5c446346cf7f47956ed`

* **SHA-1:** `f15920198f8055bf83a77dc3436771734700121c`

* **SHA-224:** `8352b12808b3f27fb8d7574d521fe364d890a282af1cfeaf86dbc32e`

* **SHA-256:** `27f242dfcb4d3e394e6c78df42557721b23a264e49cdac2ac34ec82316bd3c1c`

* **SHA-384:** `bfe549e7550163b4e6f551aff6d98eba00d6d5da2f00665e981d38da30a2dc59db555b5a1137af2ab68b7185abc7c170`

* **SHA-512:** `42835fb07493ef9e0f29b7573e2ab9818138d39864e46823e33d9e82f79ad1f239436798972ef910ec875b7fb91622276ad47daa3ac7d26ef066244004be0749`

* **SHA3-224:** `fe11be5ce6fc8c0cc9fcbbda5f49cbbe8563ceefa45a51f2f829e089`

* **SHA3-256:** `3a907c7cf6a3926d26590d228d2e415381d05e13364541233fb351fa76612ae9`

* **SHA3-384:** `b93384e08effee4a62653615e5d76c68bfd4e7e187411a64bf34b7fc89b4290cbfa47d7b9de5839248bccd8e40464f3a`

* **SHA3-512:** `8e27d342f6892ee5bb027cb90e3fedb3e91dc32d1c4e0ff9646ec7125070a1ff39c729f7d7be158acbd6bc1ab4f21ae1541379f3c00fdfacb53a057e0f731547`

* **BLAKE2b:** `12ae8fcef50ad36e12479032ae03c4e6467eb8b8c05570935258049deaea2926bf2c16487d6c012449935f6d39a1900fda667351cb697de4dcb20b38aa525ec3`

* **BLAKE2s:** `b28bdeac35f17e19915b8f50689fa199801fc04b11dd0a08c137d58bdc126913`

* **CRC32:** `c952e439`

#### \[3/19\] `IMG_1829.CR2`

* **Size (Bytes):** `24627179`

* **Modified (UTC):** `2023-12-10T05:50:02Z`

* **MD5:** `67a0363e895f77e8440a2a0b14d5dd57`

* **SHA-1:** `2e5256e27bb3f940a749ba0f4bc72c0704938c9f`

* **SHA-224:** `4a8ab842ca481424da31e49ee0b5a5811e3e2802505d45db180f9c61`

* **SHA-256:** `5a189e2ce8e1ac5a1d347a29bc9c605880210632892883f15de3cd3b51ca705f`

* **SHA-384:** `f0a18ccb63478d543295fc9f0cb1a85ecc2be0711d350238f22986122e55327f07fa19175723fceeb825d85ca1bbb7d9`

* **SHA-512:** `dc1ace9f162c020f95f259cf0fb078f062aabe6109f9b57d50a052a7859a89b98ccbc1b2b1dc9d473ef610546242b2988bc65ec861ad819a586153f9d2b44101`

* **SHA3-224:** `51f927425cc7e68a46ad3ca1eb988ac5cded279ea29c3f79c29ff0c2`

* **SHA3-256:** `763a808627c9ad5028a6077bd67ad5aa87e7017fe9eb2d9156ad8f8f956e087e`

* **SHA3-384:** `1fd06348bb96b5d246af0b5d7728978345a21cfa516f287267a59b519630f608d4a1aa9f73fd20f8e1329ef0309ec8ad`

* **SHA3-512:** `00cb11fc750a953c9a3f0f0795efca5323c85d8fd6bd8cdca65431487321d34af88520e505982a77318de956ce2b895c5e97d5d999e3609b5eff57ff2dc009e4`

* **BLAKE2b:** `430285d258a6ae679b999cf13fee6a58a68ce67ccc1c6bfe28cc51e124dc92644e11c6c603ec991fa19b97327b75f8f83ef8d2821c9fa104acd2880e4bae3f18`

* **BLAKE2s:** `ebf549572d1bf387eddc376f4a4eb16a7d37d292f479e4276b7a0981f0c8cfff`

* **CRC32:** `1a5befb3`

#### \[4/19\] `IMG_1830.CR2`

* **Size (Bytes):** `24060914`

* **Modified (UTC):** `2023-12-10T05:50:02Z`

* **MD5:** `b93e13336f4ab0b766986388b779b03c`

* **SHA-1:** `20b04e85286bafa184c7fd5c2bc29278653736b9`

* **SHA-224:** `3cce62974a2352011bc6f86ddc9f8cab48025105943d0fa142701063`

* **SHA-256:** `83877d40da0dd4054e9d78a4b53a1e877883b2af33732ea43cbb10c115456592`

* **SHA-384:** `80cd7420a7ff9b3c0a4ba1e45bf2bac951593f6164c7e0649aaf4af8f1025474922b2030fe922aaa40eeda3c056185af`

* **SHA-512:** `abb46648202a3fed66c5fad0e38fb96d3987f7853c9e6c5cf2b638b4afd2dd4505328082b2c349c5081f958436accf1d6902e46c94b2c5cc4191bc629608c5e1`

* **SHA3-224:** `9eb510e385ccb8b3d117f429939c3f4edc70a3a3fbee03b75d59fcbb`

* **SHA3-256:** `194585a2aa429be7fbcffd4ef46cc73b8c1f30a3b5bc58a35bd70a025740c83f`

* **SHA3-384:** `7163c297f20b4d773173c232408c63dd9c2ff5efefc271f84a559da8249779cea6bddbd5798014296d8071b1a9f3e3c5`

* **SHA3-512:** `35512f06aad1fa03ff4809acf543af0ba6ba47b3bc8a5577d338fc0f4af49dc8ad2ebc306721c85aa9ff630079268d59fcef5c74d0726816cbeeefa270b5c2b8`

* **BLAKE2b:** `d8fb002f4c1b0a7a18766efca90f16c533df541754be972fa6f8248eae0957e5152357f543d079ab3814c021df60cdade67ae470c646acae9b658269cfa10fa6`

* **BLAKE2s:** `ed049a5a2ed3dd48f2bee483b1df0ccb148b8db3d3d05675a2e8e40b482833d4`

* **CRC32:** `8700fa7f`

#### \[5/19\] `IMG_1831.CR2`

* **Size (Bytes):** `24273807`

* **Modified (UTC):** `2023-12-10T05:50:02Z`

* **MD5:** `45fd1a864c5941692e1f30cae70b6d45`

* **SHA-1:** `fa948a90c08d1a84f3810213650f4289b90859c4`

* **SHA-224:** `d1d7b214509fbd9bd9f163b05bc00c84e0cb32eb8e34bf3f5f451bde`

* **SHA-256:** `43efde0db8b8cbaa778c5d4d577833bcb947fc69fbe22bbdea4a24b4a6bc8d3d`

* **SHA-384:** `42634a2ab3fa23fc587a76c2ec5888594e184c79f099969e2c05746463c10e76846bde2a82b560ba2a48bfca0803bc45`

* **SHA-512:** `56d3b6aa38c7d4cd2a4e86c2c875133ab78215bc1bc64ac47bd89bf3988a5b81490734863efd250291ad8e36078b82a1a3d61b21de1045e785c2bbacd5367914`

* **SHA3-224:** `bd8da6161d6a2da95c3a5f26652779782495b9d252d80d834dcf6e4f`

* **SHA3-256:** `a2e08b593e25a8048004661ef71abf12ee7fcab6260ce348060e5868d6915218`

* **SHA3-384:** `aca50d70b9c43c3b6b8fbeea83e0aca7889b7a249b883c206cdf61bcc6f6e5e4ba0312c6d274ff85bddd1dd204159513`

* **SHA3-512:** `51d2c8f1d284691ab97ff67362af25c569455511dac10e687dc625578b4401b8be261c73155f4d2f3048d53a75e940bc22233cec9904b641a8b69fb1bff35acf`

* **BLAKE2b:** `aef877442f65907858bc987c4eace20e507f6ca4bc2f4bcad042b907a6308c04fe32bb99cd3a856c555c4713033b1b50930f00be533439309254757ebfc911cd`

* **BLAKE2s:** `7498770c85a06b48c0d835083a987d3c7fc499a82ff6fc7d1904f35ec021c46d`

* **CRC32:** `9a1d0125`

#### \[6/19\] `IMG_1832.CR2`

* **Size (Bytes):** `24668919`

* **Modified (UTC):** `2023-12-10T05:50:04Z`

* **MD5:** `e99b271976305375b5f6d7a3254504b1`

* **SHA-1:** `8a0a5bcc39de52a8f5f491f390b5fd39ca0d48f5`

* **SHA-224:** `0757d64a58c5e646dfd423cc0f23297d21593f01826b2c6d06140798`

* **SHA-256:** `b608cd7bb32a65edd3f990d34f3a2134c7e48f64a393b2626e11e4129a46e87c`

* **SHA-384:** `573286a345b536506aeca7e1e08bfbf5dd4857410e41cac155545bc2ecaf6987299b7568f6e94a3473e19bc2c8b79d4a`

* **SHA-512:** `9dcb0b165b04dd0b1e565bbf1dfd49a012e3ee4ef41ae8ec15d6c17e5b0b2907a74d0a322e7acc1366f85e318bf873f096e7f90462bf9ad492db6cb4602fdd03`

* **SHA3-224:** `1548f11021a0c2a7ce9f7ff84ef78d263dc6a423219370791ebb3c4c`

* **SHA3-256:** `5fdc4689a9ef9434c7ca6a8d174b34e95c7a792f7fcef1b90dd1a9be03c9cfc1`

* **SHA3-384:** `76d88596495498e177bae4c736c5735454c8c575978cbf713424907993d52badcb9ab84bda57efbb9bb48079471c0d0d`

* **SHA3-512:** `ea112592086e77a49ce619ec2c1d21e8a9541bab6e6a58361ee5bdb058ea18be8c9534894da665e6738fc8aecf7e2439f27362ea1ba81254fd2e56505e9b44a6`

* **BLAKE2b:** `0ac972e80d3c61c12de9b831cc25052552960fd9018da6fbfd98580f99424e55085811c9c3724a66efbd8b911456ac6fc235d2e55466e4dc0b696460b7ed2822`

* **BLAKE2s:** `90b5347d7e406736bf9f6c39408f2210835e7a8f5c490817da3a6ae7e7e275b0`

* **CRC32:** `6a0ab5f2`

#### \[7/19\] `IMG_1833.CR2`

* **Size (Bytes):** `24237332`

* **Modified (UTC):** `2023-12-10T05:50:04Z`

* **MD5:** `356984b2ac4f5510bd593badc9a1bd9e`

* **SHA-1:** `b1179ec2e6bc057e91ae124b71dc614e40e43a56`

* **SHA-224:** `f39c26a7c370fae96861d18858917edec16fbfbce6a4ce135bf7368a`

* **SHA-256:** `8289f187ea6c84c0d29386967c157f44e3d8131c5d945203f46ab05bcff97a0c`

* **SHA-384:** `751617e5c872f927c92d0ac79f0f5f88db0ab663b2abf1dba130db2d61fbd2201791eccde4a95efe32a82b565ed7e483`

* **SHA-512:** `56d25af6f74808bbd45554821245603fa533955112c630cf558e831f4f8a1e6ec040f7ede82388fccd9ba597365fe3fb38177dbbb76a098821214dac7379b5b8`

* **SHA3-224:** `be41ecff753604b314884cfb6cabf2808cd934632640ed0a68e99776`

* **SHA3-256:** `062a998b6f67da251d57b80c67fe15d4f2ed4fd5573171267bb40a34e0f00156`

* **SHA3-384:** `fc2d49854e1b53cf326257023b3ba244d148e22dec095e814550be8c9a46376a6f9144375d701e2a5b1ba4aa549a5492`

* **SHA3-512:** `90bbdcf9cb2536ee542a468c32bd91431b6657fe595bd846cb62c8e645be3a8cba9d091c8cc0e8ce3186767a0c1d915fe03bc0d4f95a1d2cfe9d4a114f794fb6`

* **BLAKE2b:** `2896e6a703dc55264372d17cc1a3fcf73bc90bc301ff654bec460541c6df4ed2b41a4f1be75bf33336f86a80cb2849b4eb4d3a06facfce09661239f2a1f8910d`

* **BLAKE2s:** `d42b7563af4643b13346399053ffbbda2b1c30a6183d549aa704c9ccb87d6b07`

* **CRC32:** `65b2a613`

#### \[8/19\] `IMG_1834.CR2`

* **Size (Bytes):** `24513042`

* **Modified (UTC):** `2023-12-10T05:50:06Z`

* **MD5:** `ce73defc6d009853b9f4fe37e997df8d`

* **SHA-1:** `be7bfae129c195186d089d981743a631f60431c5`

* **SHA-224:** `4089c086439a9b55694b71e5ac7c08372a854042b52f0af9c39742a2`

* **SHA-256:** `c03422206b4b9975c28a1b02850047af8f65c1716e799a8b2fd8bd06f7876a84`

* **SHA-384:** `1a312795b9f0c945db03b4477db5a4d54703fbae04e081a9fe93bad28fb0e691bda0109a2c672365f5a8560cbc306a6b`

* **SHA-512:** `6bfd2891379721aa91c562070f66e398a04335194fe800a388e9e5bd35a091ab06924afc884bd6abeaf06df869035c13cb3b2afb5d72e8fa9f1ebde91319dec2`

* **SHA3-224:** `10400d34dd7c4596872e596fd303b3307904157f38b5e94db3a7a268`

* **SHA3-256:** `3f990e2010583dc91f53e16943b89786b88e42b3e77b7c51073218921f2e7059`

* **SHA3-384:** `47403792ae02b72fb240b153984984bc72a4386ee9225d4383d93dcbe11ed2ca14132edd7308be8fcbf209de40d55506`

* **SHA3-512:** `7cc6879bcb0a60702760508f5c2eb7bad127a49213474ecbab296d2738f8604c9b7f03263faf0361b42b9af5a293bc44e59dae98e95b670d1556950b275636a2`

* **BLAKE2b:** `24aa07792e2b05262fe983767507a4ce8adba4a15f0af49cde55e32e09c26d777393b0f8472c7606aae536d7a0a82830d219377f08608b70f03357b98fd83157`

* **BLAKE2s:** `c2faecd6b06b37c988d3cf4251e59566aa82fb46fd2af2b224611c4dab8196e4`

* **CRC32:** `e6ab4063`

#### \[9/19\] `IMG_1837.CR2`

* **Size (Bytes):** `22785283`

* **Modified (UTC):** `2023-12-10T05:50:06Z`

* **MD5:** `6c2106c090505dae916dbcc9d444b4c1`

* **SHA-1:** `34c7ab35d6c55d953484f758e87fd078f1bd2c9c`

* **SHA-224:** `e46f795182a675aa2bf4efaab9fb6dd90230e7c931273a1872f0a4b3`

* **SHA-256:** `e405cf16210cbbc2ae45d20b105ffbf9e111c05deb3236a848aa70b0a9964e4e`

* **SHA-384:** `54f4c01f3f0b39babf3e57fd23cfaba1e2f6111d440245b56a8ddfe4c440fd983ee64138ac14db4ad19b5fbdef3fcf69`

* **SHA-512:** `b6b55910d4a2d2ab3c0e491e0cc9e9ba4cc781748d478d6be6a631365159fd75d0dd50ebe0129520a659b3ac3fbd7623f7a0b935439c4b0b7f7587d43a77c436`

* **SHA3-224:** `442ea7c04b17110d6af92a052c52afeeaf4d47fe77cbacfbd0770e9f`

* **SHA3-256:** `430b69a8aac11a5afbd60eadddc81e23b476e4ff402a66b43fca05182b7f1566`

* **SHA3-384:** `cd882b2329a5295fd0ff511cc3c44c60671bc51dea5b830175898bd6b7b0f5e957a5f018c27b631abc35267b5dcaa2cb`

* **SHA3-512:** `23f648091d64509f56f6ad82de9ce06a1ba0d359e2e910391a58b7d8e7ed71be0707468670dc5b448d309ac366247b189251a1df0b952706c1f58e318e37fe2f`

* **BLAKE2b:** `61b2876d08dbb4fd236dfee71dcada9a0b512654aa824c6fbe0af8c08a259e52b873338ff216d675583951a2bd1a01684b70c39053eeb3c93147686049c99a42`

* **BLAKE2s:** `69f0f870ff678cd1fb9eecfb1987853a8e3e0096676b1bca5112023495395fca`

* **CRC32:** `f01f6334`

#### \[10/19\] `IMG_1839.CR2`

* **Size (Bytes):** `22886536`

* **Modified (UTC):** `2023-12-10T05:50:06Z`

* **MD5:** `e3565dcc7d11d31c20243265d5b58aa7`

* **SHA-1:** `5936d7d2e7a7ea0b143a6e6fa8cf671dc426f291`

* **SHA-224:** `c9cb00c0a6f503bae83e8a7acdcf32760e7a672779389c0687f09384`

* **SHA-256:** `2d398c485946bc71dadfc7ebeb8bba9d8f4dc47f18311806c180deaed447361c`

* **SHA-384:** `3f2389945e698f79ac730a6d2abfdd15fdc66922befcedec9103fb874bcbbac001036b11ad3474a258ca0edb92cdf9a7`

* **SHA-512:** `6fefdaaae019522a92cf150619714d40e4da18ca77dc76272ee3b10a5a35704a82a2414964e14f5e70034aed9551f93349dfce9d414a2e195903cf1ddd59981c`

* **SHA3-224:** `958d0eef6042fdfa03b0a6d23b7b29007cd2e950f2628cd9d7a4d3fe`

* **SHA3-256:** `c20a62d2a79f70613d3db8f82ec8ca4d445ee90db914ac22c31362bc1ee77ccb`

* **SHA3-384:** `d37cb05ddc3090c6a97f03de71f90241ba10aa2e208ac633d97ee3a3d713296fdfa2e6194d6d8de1b31aa7418d8cca1c`

* **SHA3-512:** `8685dcda3355747a86f497ab6a0e6b238c4e53722a51a5f2b6ce97f879a187f28877f948bc92633c807f18222c38237802285f746d93d5c9285c6569e3190fd4`

* **BLAKE2b:** `f924fed9dee68e1117fd05b5db7f076c115d1b0aff574ef721a4ca5850c10741058cdc696225665e3a2a910ad7b3891dea0f4f82be44eacbf847c0e60f31e1e2`

* **BLAKE2s:** `ef6953a57cca29e73f98732d2e7c693f09df54fd73ba13885bee01dd7f2bea74`

* **CRC32:** `070fe7e9`

#### \[11/19\] `IMG_1840.CR2`

* **Size (Bytes):** `23262670`

* **Modified (UTC):** `2023-12-10T05:50:06Z`

* **MD5:** `9136505a7f2cdf417a97acfe7e4cb80b`

* **SHA-1:** `a9f9d86932bf480267f28c73ad3c78e78c10e078`

* **SHA-224:** `ef2e39117d863eac843241076bbac476018fd5d576cae0341b948693`

* **SHA-256:** `b3e7ac7a3539b0d1b8816e6b32ffae46ea7c604b7ba4510fba1e461c664a56c9`

* **SHA-384:** `a15bab8334142af0bbb896b1615e1b40bc59a918a180a94b47a2e979ea5ef5b31cd6578eb56fba40e8fa3aeacde50f53`

* **SHA-512:** `24d3e60d5c80c3be140e520ec62f004cae6386252bad2897d85c18f24c7e142f72592f5c69002da1051a0249bc80973d9bab972e84ca20059dd58559f58fa7ac`

* **SHA3-224:** `263e23a637e201dd2d4a22a844df8a174e4e60675e08d4c5f475695c`

* **SHA3-256:** `583563dd2f410757d1add5d2597f892b865ae50aa5db52c9cc86cc4c8a20d80e`

* **SHA3-384:** `3a8f09a1e0f82c52ecb9ce648b87374ad2471764fa44851cf567d59ae88696a9a547de60072e36915e69dc39390bd834`

* **SHA3-512:** `7c9ba282161f7b03bbac9e67a36b94c4ae13a4e0b2f7e5b973c9e5c6ee5576bfb9df98e1e8a6a7ec526e07025fe2ee42d81b627250ca79858136050f6c0e5bf5`

* **BLAKE2b:** `4ba785da143c16b2deff35212d6d8e012bcf2f6b6ff2ee44614c0d0ee6b44ac440c512b4cc6a026c0273d16ee7901ed9be4395fdc156d28eb4f06cd7283c9a99`

* **BLAKE2s:** `28edc8f4ecf674b97771093901525c0f580a7de639cf72ec407d63b71b3eacf4`

* **CRC32:** `48ec1897`

#### \[12/19\] `IMG_1841.CR2`

* **Size (Bytes):** `23293633`

* **Modified (UTC):** `2023-12-10T05:50:08Z`

* **MD5:** `5523d77e0401bdeb288cc13d89d7f256`

* **SHA-1:** `49344abb198e3abdcabee4009cb52ebea381c727`

* **SHA-224:** `77fbf1518169b8d86ee9c404856815425870d1f21b453760d662536d`

* **SHA-256:** `7afa95731eb78fc7622dfa2899de916a76c70723d85a2c30003e09fdc30c63d5`

* **SHA-384:** `31d22a3c81b6c58067fbde4fb93d04efc2e5d8f6d4084cb35b1743724765697416622e74a1b4e896baed5f2bd4a863af`

* **SHA-512:** `1a42e71b6092c72d4e059a8a3d9ca423190c1e499442b2dab18f05ad1ba956813c29139875241a9d1de8747b2a5855a8e0103e11fd84b22a5bcef1a8c9e4cc1c`

* **SHA3-224:** `4b7f3c6ed4d26a9ac91b5679a7a7c5ba16d46eb15e25e9a9ddb4ae82`

* **SHA3-256:** `08570bd2cdff9c4646cbe9d710e804c2d2053b8c2d258f4b0f2952e7421a980d`

* **SHA3-384:** `63e339dca6068dcdfb72f948bf2e307a4b5cb7f5e0d2da562fc58f0eeaf80b24314b50f5e7cecb238af45fecd57ff5cf`

* **SHA3-512:** `32b8e694eb82f505ec662ced77481074880f7813d4245f640782092d015fbf8585a9a2e1cc85b36a2c28ada150bf42753df4601104c9f0f16d9ff32717a1a949`

* **BLAKE2b:** `1409f5f3648af67171ac895a519758f8a10f883d17adfe72f4f08861bac576d3faa76e59eb912bd290203e313af3c9c7fa1e04e58f4dc8c2615691be55a1e67f`

* **BLAKE2s:** `8951c8a25963d2098c5ed14b257e4f29cc7f408aab1684164925e261fd0c0a75`

* **CRC32:** `c8e22f95`

#### \[13/19\] `IMG_1842.CR2`

* **Size (Bytes):** `23206650`

* **Modified (UTC):** `2023-12-10T05:50:08Z`

* **MD5:** `d77eb10dd69dbcaa648c97487fdafa2e`

* **SHA-1:** `6a07bd070d0cd9095adf923d6e5a31faa5100bba`

* **SHA-224:** `cfaa42b6cdfc340d7cbaa5f9ff76683df0e350785f2ed5b72bd8cc83`

* **SHA-256:** `ee44be32a7a29c56c494e428bc08e110ebbf88b324dcd57becf77410d8a2c2a8`

* **SHA-384:** `a32948d7ce7b66de5cd9f88392b3c1f000946b27061791b9000506457c57c2cbb94ced9a41b692f860e9c85f881e29f1`

* **SHA-512:** `88e428ceb93558bc87236b782a1984287bc8ef9acb7004cbd64cd904b81c2a9178b83a1be0b8752463e656ff1dc519f86df342dea47897b9bcc2655789a934f1`

* **SHA3-224:** `d4ff8d8a3bf231fd7da2e259e80c7600210e145ea798648fe2070f02`

* **SHA3-256:** `6fbe2a86d6c2cffd41389066f07c691bdc5d3c1b91f417f46781e7d32f8145c9`

* **SHA3-384:** `29a3a95fb064f718cf39babeb4c337a532de1454653f4a07e1223b40004f59c5e3afe62434f9fcefe740067d247e3f3e`

* **SHA3-512:** `61e2206d59272707df20e6912078988a4d5fae42333ee86216f09c7edffd238995a707822705b5df8d37b1abf37040d53ba1d7feb0c0c24ec78a3adb31a2865b`

* **BLAKE2b:** `9ba849719e0040457cda5e5a52e162196fda903db65c08e6d613686172bc61d19db39deb56f2507504b71223116cff5e6a58e1d5afccb36b349c86730791f78c`

* **BLAKE2s:** `ab2d39152c79048b1d7c3e6c23a438e91ee8aa973921249a4fe2c54760c62f43`

* **CRC32:** `0c79544e`

#### \[14/19\] `IMG_1843.CR2`

* **Size (Bytes):** `23094112`

* **Modified (UTC):** `2023-12-10T05:50:08Z`

* **MD5:** `edbfb50e359839bc64b171e50711db5b`

* **SHA-1:** `0a58715872db78af4179ec6a3d79d9daa56d67fc`

* **SHA-224:** `3ae72dda9a3524630a6f8eae13d39fd10b4c966c49a00c22fde64ba0`

* **SHA-256:** `2e962b47d34cdb9bced22f83fd070212c771f8edd09cea749dd54de7c78c1150`

* **SHA-384:** `1ac892a2a7963e1e5a62e37b5d51ddda027ee8dadee29722879499b39726ba24f6bb7a7692c036e6c29a6d717d0282ba`

* **SHA-512:** `b66a253a4c81e90db14e166f8c18b1243ca28323940ae29fa538cdcccc5ba74a9cde794c2a8f230bbeb3b1bdebd9382212bf2c07a3d3af64dcf53252461d1423`

* **SHA3-224:** `9d0a31e1e0b56f62fa629a26d112c90d1d9dfc96abe53db6dd8e148b`

* **SHA3-256:** `c59f898421be9cdd9f7554efa8420048ef740aeae5ff20f8c2f9b9858c70daa0`

* **SHA3-384:** `abc578aa79a5ad16902efacd9e92a70e4c9dcf5c14b5a56d3d06de95197e8aa99c3e777177d46e9338a73af956dff88f`

* **SHA3-512:** `cdcdd25e19d2ede8e4623be3f8d517728de6b9176f0dfd7497bf73b7ece0df5d994ac0eb41766d6b61e63f8087736ef01c2568ead7c9896984d01a9f33654f61`

* **BLAKE2b:** `9679d74a9ec6f09ef4715964222c1b262f86d3bea5864ca6e94462be16790c333d9c446c14644203c64fc2b0a6335cccf0e7bfa9758d8511e66d62f62ea174d0`

* **BLAKE2s:** `179752530c438c722fb6acd4f3c30e9c36ac84b2432d652771fd60f60ffd45a0`

* **CRC32:** `f22092f0`

#### \[15/19\] `IMG_1844.CR2`

* **Size (Bytes):** `23237905`

* **Modified (UTC):** `2023-12-10T05:50:10Z`

* **MD5:** `c022b6fc83dae90c260377b194ddf12d`

* **SHA-1:** `7aea8e05d6121fdd98b92512d37d1955e37ef008`

* **SHA-224:** `deab97064f8dd33f026007b89fa98a6ea6b44814670776305b77a982`

* **SHA-256:** `dda1b7e11247af8c0db40ffee7f63c9aecfaa850db9f4f42ce99b8d2408b359b`

* **SHA-384:** `c02ea29e9444252ae5363a11001da5f26406c8246d80a7c5ca96fc6623d0e2a6f28844bcc01212a3071811fc5da22606`

* **SHA-512:** `2603ccbeaed85124a2eb3746a8f5ad0841d0644e47a72162b8b5b93ac9f0cdd4523cf80b4a6cd04e6ec4d5ae37016f3e7864c5b4bd444d417cc9625bee691560`

* **SHA3-224:** `89e3d319df6dea829111b03f717fc7b796ed0a144637482c4ba3cc10`

* **SHA3-256:** `e57c0a9682f1c6bb3649fca012ea97e510f4522f6a18ca23a9ba1417f880a3dd`

* **SHA3-384:** `de279b322e480abe53381b7ae2af22015846c719a945f0acb84caf1f8c80559dc916c01f901797d6b11815435bc0e688`

* **SHA3-512:** `62543e27814334166827ab09e20e38a1748dc44f1237813ba5cde64fa97da6c352327bd40017e4a1d13c00af269a5e11f1b9f36be5841e4bc17878da86e16848`

* **BLAKE2b:** `b10e5bdf170061b3b5e6a15eedadbf2acbffdf2cd16daa68926591597babfbf3c8917158ca4d1859db556dc1a2f21caa493b6888bc9f3b2ebe08888d928f38f6`

* **BLAKE2s:** `6df7a33f22ecf6f1a660ea75515296789c2f2eed7703eb2b79c6ac43bc50c500`

* **CRC32:** `d418042a`

#### \[16/19\] `IMG_1845.CR2`

* **Size (Bytes):** `23042197`

* **Modified (UTC):** `2023-12-10T05:50:12Z`

* **MD5:** `9061fe6d3637a8e5fb3182a3bed3fbb8`

* **SHA-1:** `52ded6ab4bcfd6a56f658fa5c975895d708dc038`

* **SHA-224:** `20d28bb391c146780e95012d53075f1d90ffc8d8feacb01f3f172ef0`

* **SHA-256:** `2edf9f6af03540d41e88264c69dcbd801d322e7923894a2211d048387206c617`

* **SHA-384:** `3dd55e69ea064a1a573025fe30fc80351a2210898c1ab016f7d00ffd9946e2806203d229974856a529a39db9b90a1a92`

* **SHA-512:** `9c99c45d47023e33f121407f66afb214911820bc6e285ac7ab9274fb2859a88d361cd8e9149d22a4c45503d19923ff29376eac1f30b9c436d9422136a49b2a5b`

* **SHA3-224:** `3934fcdd8571d84a5c959338cf833f0a1c5743fa31dcbaa2c5082f93`

* **SHA3-256:** `3b41ca75e55b5d6a4fb4c6cfd214c37bbe40ea73620b8e9dde288540c0e7f4a7`

* **SHA3-384:** `bd35e3efbd28645c09eefe2cc23fe2d08061a4d27fe0cbfa3746291d8307ab147047da9e48b6af577323d88b34154b27`

* **SHA3-512:** `a474f7e4267ebe5b949381bd922bf24bd4bec08fb262989b1f50b7717cafe0f4b2e7f52e3b6f80d922504135097232a08e8bf5a2af3f82ca328e7ed381634ae9`

* **BLAKE2b:** `556adb869609b70af5a436d76e1a77b98bc9e514ade230a1ec5cc9a2f39d8a9278df0230305f2f51c33e819f0e434a113009f6c0598350c92299349f00d2b1fc`

* **BLAKE2s:** `cce02245be4ec17b4b7f8fcda17abe1a52fafd72ea5c53e362f793bc82469c21`

* **CRC32:** `c50d1623`

#### \[17/19\] `IMG_1853.CR2`

* **Size (Bytes):** `23739964`

* **Modified (UTC):** `2023-12-10T05:50:12Z`

* **MD5:** `9817e31ce10f600261de4dec4cc5fdcc`

* **SHA-1:** `b98dd6ac5aa010f4303d6ca84adcefe3db12509b`

* **SHA-224:** `0bfa2b02a98ebc389bb8c923a8242562eed0192c52be3e9649b09d6b`

* **SHA-256:** `589931852056357fa7e7197d313eb6c5d7a174fbf087a952041b874dc92d286f`

* **SHA-384:** `6a29533fc83ca9adfa39ac70d66d3c4fcffbacba80a1259eac552769cb3f493595075f470bdac8837762cd874f664faf`

* **SHA-512:** `77fd6ca9f8fbcb93da72e4c532e1f6c7706a4ed25ab7674f0b877332040d90e73593b3296c74dd09ff9902ee2f6546655480c4da92c2a928574d058595f0006a`

* **SHA3-224:** `3364f72a1aeb9c93f58b9327311a667d4ead00a6df44041b8e8c55ee`

* **SHA3-256:** `7e627b8cfacfa6156d27c5569883ee0a76bfa73692e9b579dd0e9e1064918bc9`

* **SHA3-384:** `dc5a666edb85338c64d22ea8f1899270ce91bba33ee0ddda81f491cb5e535b57a8c64560849dfd2458a889d8e62e8c7c`

* **SHA3-512:** `fc6f5d586524d60b68a9d4b4cfa8c5f781070341230f4172ec9b1e108c582531c0bb4af5d39bd8ccdfc4cbe5b4ae853064fb4bc3a50fc08f8b6b3ff8e4dd5566`

* **BLAKE2b:** `372bc79d02fc5d5c50bb3796d68eea89bc4cb46612b17702d6aa48a5b1fa66072d21f4fb394a15ac178013c6e77c9ecc44e8f73b4281019d47dfa291945e349d`

* **BLAKE2s:** `34e7cfe7879b2faff947034e0fee6b80251d383caaae275209ec436c7897fd44`

* **CRC32:** `ba03d958`

#### \[18/19\] `IMG_1854.CR2`

* **Size (Bytes):** `23671898`

* **Modified (UTC):** `2023-12-10T05:50:14Z`

* **MD5:** `548d26ad5e7152706b8a7a56f8de1312`

* **SHA-1:** `2641bf31c90409111d6b2f0c9504e15f1c4052b0`

* **SHA-224:** `ff5fd4530646b0e6773ac2d522389b344828c8d59191d9ccd0f896b0`

* **SHA-256:** `008cf02db10f326408bf97474502dc3c0c6ed4fa728021834c54d43e3ed792f4`

* **SHA-384:** `b508b73e39f3392f521b30651e93fb9abe8db400170fb4948e4c2e4568b216f456ee7bcbd788384ed5a71ce7c1063941`

* **SHA-512:** `6a08565a32216a3d68498552219361b4cae7c4b1a577e095c1397990b5c620415303600832a443247fd567860202b344c1318b99e078b74d8174aca330279885`

* **SHA3-224:** `9fa279395aeba88d5fc1d78d39cc8fe6df3d67830fd948a90648f5cb`

* **SHA3-256:** `b8375d7c9874866bdb54933540d4af83ef9c0463232e5c759a55d6568a63c365`

* **SHA3-384:** `56f466433ab619261f0dd1aa0f51563ecbe7eba51bf0ee2b86c027eb6f147253a75986f905c86aa0fd5ccd47dbe0ccf5`

* **SHA3-512:** `cd991a939fc2854e0d7f71beb875d3e6abb5496645bc9a86b35147b739418847f2630b631a8256b58a792d7a11aa8763f77796e7cafa01664eaac5b171efa2b4`

* **BLAKE2b:** `4f05f21a058a07cd1276070eb2de7ec0c684ed9f8f62f666e06e32f5dc847391f8e76e9b697c35e8286e54b45dd3398fe3069ae2a182e9671a9f340e11a5c42c`

* **BLAKE2s:** `539e38e53b9b79297fb3722ca15908d1e6377283109c61958bb1c1b2421d8e3b`

* **CRC32:** `04005353`

#### \[19/19\] `IMG_1855.CR2`

* **Size (Bytes):** `23604913`

* **Modified (UTC):** `2023-12-10T05:50:14Z`

* **MD5:** `1f9d15884c746fe6edde34d9f74d6731`

* **SHA-1:** `92090728e63006413157af89f4a5924888c89975`

* **SHA-224:** `d4d706a1f052e4f2f1bba89c4c5ee359c27f8b0de8f9d3d12fc8aabb`

* **SHA-256:** `36d339dfba19b5d9345ab7822e8437a6fc19118594e7fadefe4fa9ca3894eaf7`

* **SHA-384:** `5aa6ebb3dc193b41e30fdf7b36fb21bc837bf8f875f3d77a762e89650ccfc0203b1a984d3250bd34ce0bac5b28c22883`

* **SHA-512:** `3ae757d5eac1863249e3a1589ffbb5ef82ef6835bdcdb15eff49cdd29b4ed09da26966f793a663c80079c7fa4117bd6abdff07dfc302e34e55d1b12b4c707138`

* **SHA3-224:** `547d22d7c8dc85a707979f59b7725468eafd526ad34d686c94648902`

* **SHA3-256:** `9332d77a253dae4ad7914a5fb217780074a200196af521bb6c3e6352c5ab0d03`

* **SHA3-384:** `02c0e458a68057331552bc61be946d5c92534a35d4e89fe2aa57ebbc4fdb7310425350070687de6c21c4cb227980d783`

* **SHA3-512:** `c7008e67e12c44f24bec72cc826bee54a0f7b25d2d34edfb96df3e861e76f82b7b60867b454746ef4676b33d522fb24136d0a8079ef97a3c9b62a068b1af5e32`

* **BLAKE2b:** `f231dc4ec93620ee47e0fa8d50392929bcba63767c20a50f9f4fb8013c8df12eb629f2a93a1f2e58d553211dddf513b64f5030ff7f9c4573bc632d4e58672b6f`

* **BLAKE2s:** `a5ddce7281e6f87640e8318b04ab5c47826e7db1ccd9c36461fa7391a7737361`

* **CRC32:** `c313c220`
