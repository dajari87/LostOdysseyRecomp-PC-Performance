# PC Performance Edition changes

## v1.2.3-pc-perf.2

- Disc importer: fixed the "Found multiple sources for Disc 1" error when the install folder sits inside the folder being scanned. Discs that are already installed are now marked and left unticked (upstream PR #830).
- Added a **Full character detail** option under **Settings > Graphics** (off by default). It keeps characters on their most detailed models, which reduces model pop-in. It may cost some performance.
- Fixed short freezes the first time some areas, characters and battles appear. The downloadable shader bundle was missing 183 shaders for both Vulkan and Direct3D 12. The game offers the complete bundle at the next start.
- Fixed the Vulkan shader cache filling up after several updates. Once full, new shaders were no longer saved and had to be prepared again on every launch. A full cache is now replaced with a fresh one, and the size limit is higher.
- Disc importer: after a successful import you can now choose **Import another disc** and keep the same destination, then **Finish** when you are done.
- Reduced object and shadow pop-in during movement and camera turns on Windows. The game uses fresher visibility results without adding GPU waits, retaining the smooth performance of deferred occlusion.
- Restored full graphics safety and compatibility defaults across Vulkan and Direct3D 12 (Vulkan buffer/image bounds protection, full shadow depth/stencil support, standard depth-only framebuffer handling, and upstream Vulkan render-pass synchronization) while preserving performance.
- Reduced GPU command queue depth to two slots for lower display latency, fresher visibility updates, and up to 256 MiB lower Vulkan VRAM usage, and improved quad/UI rendering efficiency.
- Restored working local debug logging and frame/render timing diagnostics when explicitly enabled by the user (all external uploads remain disabled).

## v1.2.3-pc-perf.1 (Windows x64 & Linux x64)

Includes all PC Performance Edition optimizations plus every upstream **`v1.2.3`** bugfix and **DLSS Model K**:

- **Upstream `v1.2.3` fixes & additions:**
  - **Cutscene voice/picture sync (`#827` / `#772`):** Steps real-time cutscenes at `1 / 1.001` (29.97 vs 30 fps drift) and gently slows the picture (`0.9×`) after an audio stall so voices stay aligned with lip movement.
  - **Ambient occlusion before fog & effects (`#824` / `#740`):** Multiplies AO onto the lit opaque scene in linear light before the first view-covering alpha draw, fixing white-washed characters during spell buffs, magic attacks, and fog/smoke (also faster when AO is enabled).
  - **Occlusion query completion fix (`#819` / `#796`):** Finishes `active_` occlusion queries whose batch completes before `END`, eliminating random freezes where the picture stops while audio continues.
  - **Bloom streak prefilter above 720p (`#822` / `#773`):** Downsamples the `428×242` streak source to guest size so bright lights stay smooth instead of breaking into a grid of dots.
  - **Scripted walk unstick (`#825` / `#785`):** Frees the player if a scripted walk is blocked (with extra guards against world-origin and clock-reset edge cases).
  - **Importer BFS discovery (`#820` / `#747`):** Finds discs even when located near folders containing thousands of unrelated files.
  - **Eleven missing cheat skills (`#756` / `#755`):** Restores missing skills (Auto Shield, Counter Up, Angel Heart, etc.) with compile-time catalog bounds verification.
  - **DLSS Model K (`#826` / `#807`):** Adds the lighter DLSS preset K option under **Settings → DLSS model** for RTX 20/30 cards.
- **Fresh 0-warning renderer PGO** retrained across Vulkan and D3D12 gameplay and applied to all three Windows CPU targets (`Zen 4`, `AVX2`, `Compatibility`).
- **Unified Windows x64 + Linux x64 release** (Linux AppImage + `.tar.gz`, `x86-64-v3 -O3`, `glibc <= 2.35`, automatic FUSE-less fallback).

## v1.2.0-pc-perf.4 (Linux x64)

- **First official Linux x64 release** (`AppImage` with automatic FUSE-less fallback + `.tar.gz` launcher bundle), built on Ubuntu 22.04 (`glibc <= 2.35`) with Clang 18, `LO_TURBO_PC=ON` (`-march=x86-64-v3 -O3` — works on Steam Deck Zen 2 and all 2013+ Intel / 2015+ AMD CPUs), NVIDIA DLSS 310.9.1, AMD FSR 3.1 Vulkan, and dynamic PipeWire/PulseAudio/ALSA audio.
- **Full PC Performance Vulkan parity on Linux:** Includes `shift_exact`, `Policy::History` occlusion culling, tight Vulkan barriers, redundant bind elision, batched `vkUpdateDescriptorSets`, 256-set chunked descriptor pools, AVX2 write-combined geometry uploads, lazy Vulkan shader modules, instant exit, and Strategic Hard Mode / Dynamic Hard.
- **First-load opt-in shader downloads & offline corpus on Linux:**
  - Enabled `LO_ENABLE_UPSTREAM_SHADER_PACKS` on Linux (`libcurl` + `#if !defined(LO_OFFLINE_BUILD)` guard in `posix_http.cpp`), matching the live `portable_vk-47b60e3ca36f71d2.lospv` (`28,504` shaders) contract byte-for-byte with zero GitHub requests until you click **Download**.
  - Bundled `shaders/pipelines_corpus.bin` (`454,040` B) and documentation inside the AppImage.

## v1.2.0-pc-perf.3

- **Direct3D 12 major overhaul (best D3D12):**
  - Enabled native `D3D12_HEAP_TYPE_GPU_UPLOAD` on discrete GPUs with Windows 11 / `D3D12_SDK_VERSION >= 610` OPTIONS16 support, placing both the vertex arena and upload ring in `GPU_UPLOAD` memory with automatic fallback to `UPLOAD` on older systems or integrated GPUs (`LO_D3D12_GPU_UPLOAD=0` opts out). Cuts system memory usage from **1,445 MiB → 165 MiB** (`-88.6%`).
  - Batched contiguous `ID3D12GraphicsCommandList::ResolveQueryData` calls into `pendingQueryResolves` (flushed at command-list end / `video::EndGpuCommands()`), eliminating per-draw query drains on AMD D3D12 occlusion passes (**13× faster** occlusion pass, **-0.97 ms** unprobed GPU time).
  - Updated `pc-d3d12.patch` so the Plume changes stay reproducible from a fresh checkout.
- **Shared Vulkan + Direct3D 12 shader fix (`shift_exact`):**
  - Replaced `XeGammaToLinear()`'s `trunc()` path with a bit-exact branchless convex-`max` + integer-shift decode, added an `(info & 0xAAu)` fast-skip, and scalarized `XeDecodeTexture()` channel decoding.
  - Rebuilt and hosted matching portable shader packs (`portable_vk-47b60e3ca36f71d2.lospv` and `portable_dx12-c44c7205fb17cf9e.lospd`) plus `pipelines_corpus-183df2d935260e33.bin` under this fork's `shader-packs` prerelease.
- **Opt-in first-load GitHub integration:**
  - Re-pointed `LO_UPDATE_REPOSITORY`, shader-pack downloads, and `publish_shader_packs.py` from `freefrank/LostOdysseyRecomp` to `dajari87/LostOdysseyRecomp-PC-Performance`.
  - Flipped `automaticUpdates` defaults to `false` and moved the GitHub `index.json` check behind the first-launch **Download / Skip** prompt: zero GitHub requests are made unless the player chooses **Download** (or triggers **Settings → Shader bundle → Download again** / `LO_SHADER_PACK_DOWNLOAD=1`). Choosing **Skip** stays offline and remembers the choice until shaders change; `LO_SHADER_PACK_DOWNLOAD=0` suppresses the prompt completely.
- **Fresh renderer PGO (0 warnings)** trained across Vulkan and D3D12 gameplay and applied to all three CPU targets (`AVX2`, `Zen 4`, `Compatibility`).
- **Uhra Main Street PresentMon 2.6.1 (4K internal → 1440p, 4× shadows, 7800X3D + RX 9070 XT):**
  - D3D12 uncapped: **131.4 FPS → 236.2 FPS** (`+79.8%`, `GPUMean 7.589 → 4.028 ms`, `GPUP99 4.270 ms`, `165 MiB` sysmem).
  - Vulkan uncapped: **30.1 FPS (warm) → 230.1 FPS** (`7.6×`, `GPUMean 33.179 → 4.014 ms`, `149.2 FPS` 1% low, `288 MiB` sysmem).
  - Locked **120.0 FPS** (`117.7 FPS` 1% low, `0` frames > 16.7 ms) on both APIs at the 120 FPS cap.

## v1.2.0-pc-perf.2

- Added optional **Strategic Hard Mode** and adaptive **Dynamic Hard** under **Settings → Gameplay → Difficulty** (`Normal` / `Hard` / `Dynamic Hard`, defaults to `Normal` — original Xbox 360 balance). Includes progressive Disc 1–4 enemy scaling, targeted boss tuning, Lv 85+ superboss exemptions, party-only anti-cheese rules, and the *Persistence* mid-battle equipment-swap fix. See [HARD_MODE.md](HARD_MODE.md).
- Updated `menu_flow_test.cpp` for the new Gameplay → Difficulty row (`GameRowCount == 11`).

## v1.2.0-pc-perf.1

- Vulkan now exits to desktop immediately after draining GPU work and flushing pipeline recipes and driver caches (set `LO_VK_FULL_EXIT_DESTROY=1` to force full ICD object teardown).
- Deferred rarely used Vulkan shader modules during first-launch shader preparation, matching warm starts.
- Added optional one-time upstream shader pack downloads from freefrank’s GitHub release on Windows (disable with `LO_SHADER_PACK_DOWNLOAD=0` or `-DLO_ENABLE_UPSTREAM_SHADER_PACKS=OFF`).
- Vulkan creates shader modules in parallel on warm starts and defers rarely used modules until needed.
- Pipeline workers finish before the final driver cache save.
- Direct3D 12 reuses descriptor allocations and shader hashes, skips redundant bindings and requests crash diagnostics only when enabled explicitly.
- Windows command-line tools now forward progress and errors to the terminal or redirected files.
- Included offline pipeline recipes and limited background driver cache saves to once every 30 seconds during play.
- Added automatic CPU selection for Windows.
- Optimised CPU draw preparation, Vulkan state reuse, frame pacing and texture memory management.
- Added Windows build targets for AVX2, AMD Zen 4 and older x86-64-v2 CPUs, with startup compatibility checks.
- Kept the upstream disc and DLC importer and added support for Unicode and long Windows paths.
- Enabled local shader preparation and ZIP compression for debug captures. Added support for DLSS, FSR and XeSS on compatible hardware.

[Original project changelog](docs/upstream/CHANGELOG.md)
