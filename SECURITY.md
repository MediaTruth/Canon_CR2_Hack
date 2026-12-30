# Security Policy & Coordinated Disclosure (`MT-ADV-CR2-001`)

## Scope & Classification
This repository documents a hardware and firmware chain-of-custody vulnerability class affecting Canon EOS 5D Mark II (DIGIC 4 / DryOS, all official firmware versions `1.0.6`–`2.1.2`, including primary hacked firmware `1.1.0` through `2.1.2`) and related DIGIC pipelines:

- **MITRE CWE:** [`CWE-347`](https://cwe.mitre.org/data/definitions/347.html) (Improper Verification of Cryptographic Signature), [`CWE-1326`](https://cwe.mitre.org/data/definitions/1326.html) (Missing Immutable Root of Trust in Hardware), [`CWE-353`](https://cwe.mitre.org/data/definitions/353.html) (Missing Support for Integrity Check)
- **CVSS v3.1 Base Vector:** `CVSS:3.1/AV:P/AC:L/PR:N/UI:N/S:C/C:N/I:H/A:N` (**5.3 Medium**)
- **Primary Advisory:** [`Readme.md`](Readme.md) (`MT-ADV-CR2-001`)
- **Review Standard:** [`OBJECTIVE_FEEDBACK.md`](OBJECTIVE_FEEDBACK.md) (`MT-STD-OF-001`)

## Responsible Disclosure & Non-Weaponization
- Operational `AUTOEXEC.BIN` forgery binaries, active forensic detection signatures, internal offsets, and per-file forensic dossiers are withheld from public release ([`scope_non_weaponization_policy.md`](scope_non_weaponization_policy.md)).
- Publicly archived artifacts are limited to historical upstream open-source code (`Magic-Lantern-5DMII/`), a non-weaponized ARM946E-S reference build (`edmac_hook_reference.c`), read-only inspection utilities, and immutable SHA-256 chain-of-custody records (`Fake_CR2/SHA256SUMS`).

## Vendor Authentication, Peer Review & Controlled Verification
- **Manufacturer Authentication (Canon Inc. PSIRT / Engineering):** Formal engineering statements contesting any specific documented finding (`F-01`–`F-05`) are reviewed and logged transparently under [`OBJECTIVE_FEEDBACK.md`](OBJECTIVE_FEEDBACK.md).
- **Independent Forensic Laboratories, Journalists & Institutional Auditors:** Controlled verification requests and qualifying objective feedback submissions must conform to the criteria in [`OBJECTIVE_FEEDBACK.md`](OBJECTIVE_FEEDBACK.md) and [`COUNTER_FORENSICS_AND_DISINFORMATION.md`](COUNTER_FORENSICS_AND_DISINFORMATION.md).
