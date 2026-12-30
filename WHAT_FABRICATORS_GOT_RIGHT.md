# What Fabricators Got Right — And Why Surface Conformity Does Not Prove Authenticity

| Field | Specification |
| :--- | :--- |
| **Document ID** | `MT-ADV-CA-001` |
| **Scope** | Analysis of `.CR2` structural, metadata, noise, PRNU, and visual layers replicated in sophisticated RAW fabrications |
| **Parent Advisory** | [`MT-ADV-CR2-001`](Readme.md) (`Canon_CR2_Hack`) |
| **Related Standards** | [`MT-ADV-CF-001`](COUNTER_FORENSICS_AND_DISINFORMATION.md) (Counter-Forensic Threat Model); [`MT-STD-OF-001`](OBJECTIVE_FEEDBACK.md) (Objective Review Standard) |

**Scope:** Technical reference documenting each surface layer sophisticated `.CR2` fabrications replicate, the standard workflows and tools that produce those results, the technical gaps that remain, and why passing surface checks does not establish authentic optical capture.

> **Core Rule:** Replicating the container, IFDs, Bayer mosaic, compositing seams, noise masking, surface EXIF, static defects, plausible backstories, and inter-file PRNU establishes only **disciplined packaging and anti-forensic preparation**—never that real light from the claimed scene passed through the camera lens.

---

## 1. Layers Replicated by Fabricators — Mechanisms, Tools & Remaining Gaps

| Layer That Passes Surface Checks | How & Why It Passes | Tools / Methods That Enable It | Why Passing Does Not Prove Authenticity (and Remaining Gaps) |
| :--- | :--- | :--- | :--- |
| **1. Valid `.CR2` Container, Lossless RAW Encoding & Native Tool Compatibility** | Packaging a prepared raw buffer through a physical camera (or a compliant TIFF/`.CR2` wrapper) using native lossless-JPEG RAW encoding produces valid headers that open cleanly in **Canon DPP**, **Adobe Lightroom / ACR**, **RawDigger**, **`dcraw`**, and **`LibRaw`**. | **Magic Lantern** (in-camera packaging on a real Canon body), **Laurent Clévy's (`lclevy`) `libcraw2` / `.CR2` specification**, lossless-JPEG / `.CR2` encoders. | Parser compatibility verifies container syntax, not physical scene capture—and does not resolve underlying raw bit-depth or dynamic-range anomalies. |
| **2. Image Fitted Cleanly Across All IFDs (Matching Previews & Thumbnails)** | Canon `.CR2` files embed multiple images (full-resolution JPEG preview, thumbnail, small RGB preview, and RAW data). Feeding the prepared buffer into the camera pipeline—or regenerating every preview from the same master—makes every IFD align visually with the RAW payload. | **Magic Lantern** (native in-camera preview generation), **Canon DPP / raw converters**, **ExifTool**. | Visual agreement between preview and RAW only confirms that the preview was rendered from the same manipulated pixel data. |
| **3. Full Native Sensor Resolution (High-Resolution Output)** | Exporting genuine full-resolution uncompressed **16-bit TIFF** plates directly via **Canon DPP** (or rendering 3D elements and upscaling/compositing source plates to exact native camera pixel dimensions) produces a full-resolution master matching the target camera's exact sensor dimensions. | **Canon DPP** (full-resolution 16-bit TIFF RAW export & sizing), **Photoshop**, **Blender** (native-resolution renders). | Matching native sensor pixel count only confirms the master canvas was exported or sized to the camera's dimensions—not that the scene was optically captured at that resolution. |
| **4. Full-Resolution Bayer CFA Mosaic & No Composite Seam Marks** | Building and blending the composite globally in an image editor, exporting to an **uncompressed format (such as TIFF)** so no final blocky JPEG grid is baked in, and **reverse-Bayerizing** onto the camera's `2 × 2` color-filter layout eliminates obvious cutout halos, rectangular splice edges, clone stamps, and aligned JPEG grids before lossless `.CR2` encoding. | **Photoshop** (compositing, global tone/color blending, uncompressed **TIFF** export), **Python / NumPy / C reverse-Bayerization scripts**, **LibRaw / dcraw**. | A valid mosaic inside a 14-bit `.CR2` container confirms layout, not optical exposure. **Remaining anomalies:** upper-bit-depth / dynamic-range behavior and subtle color-channel (**Red/Green/Blue**) anomalies remain present. |
| **5. Luminosity-Correlated Noise Added to Mask Processing Traces** | Adding a full-frame, brightness-proportional noise layer on top of the reverse-Bayerized composite hides faint compositing, grading, and resampling traces while matching tested brightness-to-variance curves. | **Photoshop** (luminosity masks, `Blend If`, `Multiply` donor-grain layers), **calibrated raw-noise simulators (e.g., SNIC)**, custom raw-noise scripts, or optical re-capture. | Statistical similarity on tested noise properties rules out crude uniform noise—not calibrated noise synthesis or re-capture—and does not erase underlying color-channel, dynamic-range, or Optical Black anomalies. |
| **6. Standard EXIF, Populated MakerNote Blocks & Zero Editor Strings** | Letting the camera write native metadata during in-camera packaging—or cloning and scrubbing genuine donor headers—produces standard EXIF and populated MakerNote blocks with zero `"Adobe"`, `"Photoshop"`, `"Lightroom"`, or `"ExifTool"` strings. | **Magic Lantern** (native in-camera metadata writing), **ExifTool** (cloning and stripping metadata). | Metadata is unauthenticated binary data; absence of an editor string only indicates a non-tagging workflow was used. **Remaining anomalies:** internal metadata inconsistencies remain present beneath clean surface EXIF. |
| **7. Hot Pixels & Sensor Dust Spots** | Fixed sensor defects (hot pixels) and dust spots sit at fixed `(x, y)` coordinates on a donor camera body. Hot-pixel maps can be extracted from donor dark frames, and sensor dust `(x, y, size)` coordinates are documented in Canon's Dust Delete Data structure and can be imported onto any composite before packaging. | **Donor dark/flat frames**, **Photoshop / Python overlays**, **Laurent Clévy (`lclevy` / `libcraw2`)** Canon `.CR2` Dust Delete Data documentation, **ExifTool**. | Static donor hot pixels and dust coordinates are importable overlays—not proof of live scene capture. |
| **8. Plausible Filenames, Timestamps & Matching Backstories** | Filenames (`IMG_XXXX.CR2`) and camera clocks are freely configurable. Accompanying dates, locations, weather, or eyewitness narratives can be paired from real-world events with fabricated imagery. | Standard camera/OS clock & file naming controls, public event/weather sourcing. | Narrative plausibility, timestamps, and file naming are decoupled from physical camera capture (and sequence/session gaps can still contradict claimed continuous shooting). |
| **9. Realistic Cloud Rendering & Photobashed Visual Blending** | Using **Blender** (volumetric cloud rendering from any arbitrary shape or outline) and **Photoshop** (turning sculpted/rendered clouds into layered cloud overlays placed on top of photobashed sky and landscape plates—a standard workflow that many photobashing and cloud-making artists routinely use to recreate clouds and scenery for VFX, movies, concept art, and matte painting), virtually any outline can be rendered into visually convincing clouds with seamless atmospheric blending. | **Blender** (shape/outline-to-volumetric cloud rendering), **Photoshop** (cloud layers, photobashing, global color grading & atmospheric haze blending). | Convincing individual clouds do not prove a real 3D physical scene—and the images fail on scene physics and parallax. **Supporting visual / scene-geometry anomalies (unverified-distance kinematic estimates, separate from primary technical findings):** across `IMG_1837`–`IMG_1841` (`174.17 s`), Mount Fuji turns **`18.8°`** (`±1°`, vs. `14.2°` at `850 km/h` cruise), which at the fitted coastline range (`166 → 154 km`) requires **`~1,110–1,140 km/h`** (`1,108–1,137 km/h`) groundspeed; background cloud parallax behind Fuji requires **`~3,000–3,350 km/h`** (`2,984–3,354 km/h`) if `20–30 km` behind Fuji, or **`~1,190–1,350 km/h`** (`1,185–1,348 km/h`) at blue-light haze midpoint distances (`59–79 km`), alongside visual concerns over surrounding base-mound alignment between `IMG_1840` and `IMG_1841`. *(Because true flight telemetry and cloud distances are unverified, scene kinematics are cited only as supporting visual anomalies rather than standalone proof.)* |

> **Optical Black Status (Did Not Pass):** Even where basic masked margins and nominal black-level pedestals appear present on a cursory check, **Optical Black was not replicated correctly**—masked Optical Black border consistency fails verification. Optical Black is excluded from the passed layers above.

---

## 2. Why PRNU Correlation Is Not Proof of Authenticity

- **Self-referenced PRNU creates a closed circular loop:** Extracting a fixed-pattern template from the questioned images themselves and measuring how strongly those same images match it proves only **internal consistency across the questioned set**. Without verified, independently captured authentic photos from physical custody of that exact camera body, there is **no proof** the pattern matches a genuine camera.
- **Pseudo-noise or a copied fixed pattern passes inter-file PRNU checks across diverse imagery:** Multiplying one consistent fixed-pattern map uniformly across a batch of different composites causes every file in the set to inter-correlate cleanly with every other file—regardless of how different the scenes, lighting, or focal lengths look—because the exact same 2D pattern was applied to all of them.
- **Why copied PRNU cannot be cleared without independent physical-custody controls:** Published forensic research (**Goljan, Fridrich & Chen**) documents how copied-PRNU attacks work and shows that reliably separating a copied fingerprint from genuine sensor capture requires an independent physical-custody archive of flat fields and authentic photos from the exact same body, with detection accuracy falling as more donor frames are averaged into the copied map.
- **Evidentiary boundary:** Passing an inter-file PRNU check shows only that a shared template or calibrated pseudo-PRNU layer was applied consistently across the questioned set—**not** that the files pass a real-camera authenticity test.

---

## 3. Published Technical Precedents Behind These Techniques

Each stage above is backed by publicly documented research or tooling:

| Component | Public Source | What It Shows |
| :--- | :--- | :--- |
| **In-camera memory-swap injection** | *Camera Obscura* (2021) | Built on Magic Lantern, researchers swapped the image held in camera memory so the camera outputs files carrying native metadata and previews. *(Abstract covers JPEG features rather than raw `.CR2` output or PRNU; demonstrates in-camera injection is real without itself proving how noise layers in any specific `.CR2` set were made.)* |
| **Canon `.CR2` & Dust Delete Data spec** | Laurent Clévy (`lclevy`, `libcraw2`) | Publicly documents Canon `.CR2` container layout, IFD/raw slicing, and embedded Dust Delete Data `(x, y, size)` sensor-dust coordinates. |
| **Canon 5D Mark II firmware access** | Magic Lantern (Trammell Hudson, 2009) | Open reverse-engineering of Canon's firmware began specifically on the Canon EOS 5D Mark II. |
| **Off-camera firmware emulation** | Magic Lantern QEMU guide | Shows Canon firmware components can be studied and partially emulated off-camera. |
| **Calibrated sensor noise** | SNIC (with published code) | Generates shot noise from camera calibration parameters while dark frames supply remaining noise layers. |
| **Copied PRNU attacks & detection** | Goljan, Fridrich & Chen (Binghamton Univ.) | Documents how copied-PRNU attacks work and the strict reference requirements needed to detect them. |

---

## 4. Why Passed Checks Cannot Outvote Broken Invariants — And Disclosure Policy

Authentication is **asymmetric**:
- **Authentic capture** requires every physical, sensor, exposure, and internal hardware invariant to hold simultaneously.
- **Non-authenticity** is proven when independent physical or hardware invariants break—regardless of how cleanly the container, previews, Bayer grid, noise masking, surface EXIF, dust/hot pixels, backstories, or inter-file PRNU were prepared.

Passing every surface layer in Section 1 does not resolve clear non-passing areas—such as **Optical Black border inconsistencies**, **color-channel (Red/Green/Blue) and upper-bit-depth / dynamic-range anomalies**, **internal metadata inconsistencies**, and **supporting visual / scene-kinematic anomalies** (`~1,110–1,140 km/h` for Fuji's `18.8°` turn; `~3,000–3,350 km/h` background cloud parallax if `20–30 km` behind Fuji, or `~1,190–1,350 km/h` at blue-light haze distances `59–79 km`, subject to unverified flight/cloud distances)—and does not address the primary forensic findings.

### Why Automated Forensic Tools Alone Fail Against Adversarial Iteration

Standard off-the-shelf forensic tools suffer from a structural disadvantage: **adversaries run their own output through the same public detectors** (EXIF validators, ELA, JPEG block-grid scans, copy-move checks, PRNU scripts, and basic noise curves) and iterate until every automated dashboard passes. Because those tools inspect narrow local statistics in isolation, they routinely miss macro-level visual, lighting, parallax, and scene-continuity contradictions that human eyes catch immediately—which is why disciplined human visual inspection and non-standard cross-invariant hardware verification are both required, and why disclosing exact detection markers publicly hands adversaries a checklist to patch.

> **Primary Forensic Findings (Restricted Disclosure):** Primary technical findings—including full byte-level evidence, reproducible verification scripts, and unmodified hardware-control comparisons—are intentionally withheld from public release to prevent anti-forensic patching. **Full primary findings are available upon verified journalist or law enforcement request.**
