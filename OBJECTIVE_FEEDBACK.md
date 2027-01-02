# Objective Feedback & Technical Review Standard

| Field | Specification |
| :--- | :--- |
| **Document ID** | `MT-STD-OF-001` |
| **Purpose** | Define objective, reproducible submission criteria for peer review, technical errata, or formal refutation of findings in `Canon_CR2_Hack` (`MT-ADV-CR2-001`) |
| **Open-Review Policy** | Substantive, verifiable technical feedback is welcomed and logged transparently when it meets the evidentiary standards below. |
| **Standing Rule** | Without objective, specific, and reproducible technical refutation, documented findings stand as published. |

---

## 1. Documented Findings Scope (`F-01` – `F-05`)

Any technical review or challenge must identify which specific finding below is contested:

| Finding ID | Documented Finding | Archived Reference & Custody Anchor | Primary Citations |
| :--- | :--- | :--- | :--- |
| **F-01** | **Unsigned Cold-Boot Execution (`AUTOEXEC.BIN`)** | [`Magic-Lantern-5DMII/`](Magic-Lantern-5DMII/) (`1,911` archived files, all official Canon EOS 5D Mark II firmware versions `1.0.6`–`2.1.2`, including primary hacked firmware `1.1.0` through `2.1.2`) | Official upstream [Magic Lantern repository](https://foss.heptapod.net/magic-lantern/magic-lantern) ([`src/boot-hack.c`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/boot-hack.c), [`stubs-5d2.110.S`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/stubs-5d2.110.S), [`dissect_fw.c`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/dissect_fw.c), [`decrypt-block.c`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/decrypt-block.c), [`pack-fir.c`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/pack-fir.c), [`fir_tool.py`](https://groups.google.com/g/ml-devel/c/efCBcqAh-uM); Trammell Hudson / Magic Lantern developers) |
| **F-02** | **Runtime Hooking Without Flash Modification** | [`Magic-Lantern-5DMII/`](Magic-Lantern-5DMII/) (`unified` source baseline) | Official upstream Magic Lantern [`src/cache_hacks.h`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/cache_hacks.h), [`stubs-5d2.110.S`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/default/stubs-5d2.110.S) & [`platform/5D2.212/consts.h`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/platform/5D2.212/consts.h) |
| **F-03** | **Raw Buffer Access Prior to Native `.CR2` Encoding** | [`Magic-Lantern-5DMII/`](Magic-Lantern-5DMII/); [`edmac_hook_reference.c`](edmac_hook_reference.c); [`.github/workflows/build.yml`](.github/workflows/build.yml) | CI-verified reference build ([`Evidence.md`](Evidence.md)); official upstream Magic Lantern [`src/edmac.c`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/edmac.c), [`src/raw.c`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/src/raw.c), [`dual_iso.c`](https://foss.heptapod.net/magic-lantern/magic-lantern/-/blob/branch/unified/modules/dual_iso/dual_iso.c) |
| **F-04** | **Archived Forged `.CR2` Dataset & Immutable External Chain of Custody** | [`Fake_CR2/`](Fake_CR2/) (`19` `.CR2` files, [`Fake_CR2/SHA256SUMS`](Fake_CR2/SHA256SUMS)); source archive `RAWS aerial skies japan.zip` (`438,296,984` bytes, `2023-12-08T13:17:48Z`, SHA-256 `988128c8c4546506bfa618035c20afa3863042d3ae6034cf3c9e58a95eacb179`) | [`Evidence.md`](Evidence.md#5-cryptographic-hashes-of-known-fake-cr2-files); multi-domain convergence ([`MT-ADV-CR2-001`](Readme.md#findings-to-conclusion-map-hierarchical-order-of-evidentiary-weight)); supporting public studies ([Multi-Domain Analysis](https://medium.com/@Fastlane90/forensic-analysis-multiple-scientific-proofs-of-insertion-fraud-in-jonas-images-ae7d6a068173), [cr2-fraud](https://mediatruth.github.io/cr2-fraud/), [synthetic-deadzone-proof](https://mediatruth.github.io/articles/synthetic-deadzone-proof.html)) |
| **F-05** | **Absence of Hardware Chain of Custody & Counter-Forensic Threat Model** | [`Readme.md`](Readme.md); [`COUNTER_FORENSICS_AND_DISINFORMATION.md`](COUNTER_FORENSICS_AND_DISINFORMATION.md); [`scope_non_weaponization_policy.md`](scope_non_weaponization_policy.md) | [`MT-ADV-CR2-001`](Readme.md); [`MT-ADV-CF-001`](COUNTER_FORENSICS_AND_DISINFORMATION.md) |

---

## 2. Requirements for Qualifying Objective Feedback

To contest, refine, or request revision of any finding (`F-01`–`F-05`), the submitting party must supply **all six** elements below:

1. **Exact Finding Contested:** Name the specific Finding ID (`F-01`–`F-05`) and exact target scope (repository file or exact `.CR2` filename paired with its **SHA-256 digest** from [`Fake_CR2/SHA256SUMS`](Fake_CR2/SHA256SUMS)).
2. **Authenticating Authority:**
   * **Hardware & firmware claims (`F-01`–`F-03`, `F-05`):** Formal technical authentication from **Canon Inc. engineering / product security**, or an independently reproducible demonstration on stock Canon EOS 5D Mark II hardware by a credentialed embedded-security or imaging laboratory—explicitly specifying *which* documented finding is invalid and why.
   * **Archived `.CR2` sample claims (`F-04`):** Accredited digital forensics laboratory, peer-reviewed imaging-forensics researcher, or institutional auditor testing the exact SHA-256-matched files against an independently authenticated stock Canon EOS 5D Mark II baseline.
3. **How the Proof Was Found (Reproducible Method):** Complete deterministic reproduction steps, including exact software tools and version numbers, exact commands, unmodified raw outputs, and verifiable provenance of any stock-camera control set.
4. **Exact Technical Values:** Concrete technical values supplied by the reviewer to prove the claimed discrepancy—including any relevant firmware version, hardware specification, register/address reference, software output, or numerical raw-file measurements.
5. **Primary Citations:** Verifiable primary sources (official Canon documentation, upstream firmware/source commits, peer-reviewed literature, or reproducible laboratory datasets). Circular social-media links and automated chatbot summaries do not qualify.
6. **Compliance with Verification Protocol (`VP-01`–`VP-04`):** Confirmed SHA-256 parity with `Fake_CR2/SHA256SUMS`, independent physical custody of any baseline control set, and separation of raw measurements from external narratives ([`COUNTER_FORENSICS_AND_DISINFORMATION.md`](COUNTER_FORENSICS_AND_DISINFORMATION.md)).

---

## 3. Objective Feedback Submission Template

| Field | Required Entry (Supplied by Reviewer) |
| :--- | :--- |
| **Finding ID Contested** | `F-01` / `F-02` / `F-03` / `F-04` / `F-05` |
| **Authenticating Authority** | Canon Inc. engineering / Accredited forensic laboratory / Credentialed researcher |
| **Target File & Exact SHA-256** | Exact filename + SHA-256 matching `Fake_CR2/SHA256SUMS` (or exact repo file + commit SHA) |
| **Software & Version Numbers** | Exact tools and version numbers used to obtain the proof |
| **How the Proof Was Found** | Deterministic steps, commands, and control-set custody |
| **Exact Technical Values** | Specific measured values, firmware/hardware specifications, or technical references proving the discrepancy |
| **Primary Citations** | Official manufacturer documentation, upstream source references, or peer-reviewed publications |

---

## 4. Non-Qualifying Feedback & Resolution Policy

The following do **not** constitute objective technical refutation and will not alter published findings:
* General skepticism or unsupported claims that documented capabilities are "theoretical" without addressing the archived source code (`1,911` files) and CI-verified build.
* Prompt-framed automated chatbot summaries or unsigned commentary executed without primary raw-file verification.
* Analyses performed on files whose SHA-256 digests do not match [`Fake_CR2/SHA256SUMS`](Fake_CR2/SHA256SUMS), or comparisons against unverified/source-supplied control sets.
* Demands for public disclosure of operational payloads or restricted detection harnesses ([`scope_non_weaponization_policy.md`](scope_non_weaponization_policy.md)).

All qualifying objective submissions that establish a verifiable technical error or provide formal Canon Inc. engineering authentication against a specific claim will be independently verified, logged with exact attribution and root cause, and reflected in a versioned update to `MT-ADV-CR2-001`.
