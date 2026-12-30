# Technical Advisory: Counter-Forensic & Disinformation Threat Model

| Field | Specification |
| :--- | :--- |
| **Document ID** | `MT-ADV-CF-001` |
| **Scope** | Adversarial counter-forensics and information-space interference targeting RAW image authentication |
| **Target Artifact Class** | Canon `.CR2` RAW containers and associated verification datasets |
| **Hash-Pinned Reference** | [`Fake_CR2/SHA256SUMS`](Fake_CR2/SHA256SUMS) (`19` samples; archive `RAWS aerial skies japan.zip`, `438,296,984` bytes, SHA-256 `988128c8c4546506bfa618035c20afa3863042d3ae6034cf3c9e58a95eacb179`) |

## 1. Threat Classification Matrix (`CF-01` – `CF-05`)

Adversarial efforts to defend forged RAW imagery typically combine file-level anti-forensics with coordinated information-space interference. Five operational categories are cataloged below:

| ID | Category | Operational Techniques | Verification Control |
| :--- | :--- | :--- | :--- |
| **CF-01** | **Automated Framing & Retrieval Bias** | Pre-loading automated tools with skeptical premises prior to file inspection; presenting unverified generated summaries as expert forensic reviews; flooding search indexes with repetitive counter-narratives; asserting untested benign explanations as fact. | Weight only reproducible measurements executed on hash-verified primary binaries; exclude ungrounded generated commentary from evidentiary review. |
| **CF-02** | **Technical Anti-Forensics & Marker Poisoning** | Monitoring public forensic write-ups to patch artifacts out of subsequent fabrications; re-saving or stripping containers to erase traces; injecting known anomaly patterns into genuine photographs to degrade indicator specificity. | Maintain active detection harnesses and internal offsets under controlled access; anchor all assessments to immutable archive hashes (`Fake_CR2/SHA256SUMS`). |
| **CF-03** | **Dataset & Control-Set Contamination** | Uploading fabricated files labeled as genuine captures into public corpora; circulating altered copies under identical filenames (`IMG_XXXX.CR2`) to obscure canonical provenance. | Require independent physical camera custody for control sets; bind all sample references to cryptographic SHA-256 digests rather than filenames. |
| **CF-04** | **Circular & Adversarial Refutation** | Publishing counter-analyses executed on substituted files or modified parameters; cross-citing coordinated posts to simulate consensus; attacking peripheral details while omitting primary measurements; portraying non-disclosure of restricted harnesses as lack of evidence. | Audit claimed refutations for exact SHA-256 parity with `Fake_CR2/SHA256SUMS` and direct evaluation of primary architectural and empirical claims. |
| **CF-05** | **Platform & Procedural Suppression** | Applying stigma labels ("UFO", "conspiracy") to technical forensics; coordinated downvoting, mass reporting, and moderation campaigns; sock-puppet consensus; context-stripped screenshots; abusive copyright or policy takedowns. | Isolate physical and cryptographic verification from social-platform engagement metrics, moderation status, and reputational labels. |

## 2. Independent Verification Protocol (`VP-01` – `VP-04`)

| Step | Verification Requirement | Reference Anchor |
| :--- | :--- | :--- |
| **VP-01** | Confirm exact cryptographic identity of any sample under examination. | [`Fake_CR2/SHA256SUMS`](Fake_CR2/SHA256SUMS); `RAWS aerial skies japan.zip` (`438,296,984` bytes, `2023-12-08T13:17:48Z`) |
| **VP-02** | Validate any camera baseline or PRNU reference set through independent physical custody. | Exclude unauthenticated public uploads or source-supplied reference sets. |
| **VP-03** | Evaluate raw sensor and container measurements independently of external narratives or automated summaries. | [`Evidence.md`](Evidence.md), [`read_only_cr2_geometry_optical_black_inspector.py`](read_only_cr2_geometry_optical_black_inspector.py) |
| **VP-04** | Treat withheld detection internals as anti-evasion security controls; engage controlled verification where institutional audit is required. | [`scope_non_weaponization_policy.md`](scope_non_weaponization_policy.md) |

## 3. Standing of Findings & Formal Revision Criteria

Documented architectural vulnerabilities and archived forensic findings in this repository stand as published unless formally invalidated by objective, specific, and independently reproducible technical evidence:

1. **Manufacturer Authentication (Hardware & Firmware Claims):** Revising or invalidating the documented DIGIC 4 / DryOS hardware pipeline findings requires formal technical authentication from **Canon Inc. engineering** (or an independently reproducible hardware demonstration on stock Canon EOS 5D Mark II silicon) specifying *precisely which* documented register, execution primitive, or architectural claim is invalid and demonstrating the hardware boundary that prevents it.
2. **Hash-Pinned Forensic Refutation (Archived Samples):** Contesting findings on archived `.CR2` samples requires reproducible laboratory measurements performed strictly on the exact SHA-256-matched binaries in [`Fake_CR2/SHA256SUMS`](Fake_CR2/SHA256SUMS), specifying which individual finding is contested against independently authenticated stock-camera baselines.
3. **Non-Qualifying Objections:** General skepticism, unsigned commentary, prompt-framed automated summaries, social-platform consensus, or tests run on substituted/unverified files do not satisfy technical refutation criteria. Without objective, specific refutation, the findings stand.
