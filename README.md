![Lost Odyssey Recomp — PC Performance Edition](assets/pc-performance/social.jpg)

# Lost Odyssey Recomp — PC Performance Edition

An unofficial Windows x64 and Linux x64 fork of **[freefrank’s Lost Odyssey Recomp](https://github.com/freefrank/LostOdysseyRecomp)**, focused on **higher PC performance** and **less online integration**. It runs the Xbox 360 game natively on PC using files imported from your own copy.

## Project aims

- **Higher PC performance.** Lower CPU and graphics driver overhead across both Vulkan and Direct3D 12, fewer frame-time hitches, faster shader startup, and instant exit to desktop.
- **Less online integration.** No auto-updater, no telemetry, no Discord Rich Presence, and no log uploaders. Works completely offline by default — **zero GitHub requests unless you opt in**. On first launch without a matching shader pack, a prompt asks whether to download precompiled shaders from this fork’s [shader-packs release](https://github.com/dajari87/LostOdysseyRecomp-PC-Performance/releases/tag/shader-packs) or **Skip** to stay offline (you can also re-download anytime via **Settings → Shader bundle → Download again**, or disable the prompt with `LO_SHADER_PACK_DOWNLOAD=0`). [Privacy details](PRIVACY.md)
- **Automatic CPU optimization.** One launcher (**LostOdysseyRecomp.exe**) detects your CPU at startup and runs the best build for your hardware: AMD Zen 4 (AVX-512), AVX2 (`x86-64-v3`), or Compatibility (`x86-64-v2`).
- **Modern graphics & upstream features.** Keeps NVIDIA DLSS, AMD FSR, and Intel XeSS upscaling and frame generation on supported GPUs, high frame-rate modes (30, 60, 90, and 120 FPS), the multi-disc/DLC importer, and mod support.
- **Optional Strategic Hard Mode & Dynamic Hard (testing).** Choose **Normal**, **Hard**, or adaptive **Dynamic Hard** under **Settings → Gameplay → Difficulty** for a smoother Disc 1–4 challenge curve, boss-specific tuning, and anti-cheese rules (Normal stays 100% vanilla). [Hard Mode guide](HARD_MODE.md)

## How the renderer is faster

![Uhra Main Street A/B Benchmark — FreeFrank v1.2.0 vs PC Performance v1.2.0-pc-perf.3](assets/pc-performance/uhra-main-street-ab-benchmark.png)

*45-second steady capture in Uhra Main Street (4K internal → 1440p borderless output, uncapped, 4× shadows, 16× AF, warm caches, no mods, measured externally with Intel PresentMon 2.6.1 on Ryzen 7 7800X3D + Radeon RX 9070 XT). At the 120 FPS cap, both D3D12 (`165 MiB` sysmem) and Vulkan (`288 MiB` sysmem) hold a locked **120.0 FPS** (`117.7 FPS` 1% low, `0` frames > 16.7 ms).*

| Backend (Uncapped 45 s) | Avg FPS | Median | 1% Low | Max ms | `GPUMean` | `GPUP99` | Sysmem |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| FreeFrank `v1.2.0` (Vulkan, warm) | 30.1 | 31.4 | 25.2 | 39.84 | 33.18 ms | 41.49 ms | 288 MiB |
| FreeFrank `v1.2.0` (D3D12) | 131.4 | 132.0 | 119.0 | 15.27 | 7.59 ms | 7.90 ms | 1,445 MiB |
| **PC Performance `.3` (Vulkan)** | **230.1** | **240.9** | **149.2** | **11.18** | **4.01 ms** | 7.60 ms | 288 MiB |
| **PC Performance `.3` (D3D12)** | **236.2** | **247.1** | **151.6** | **9.14** | **4.03 ms** | **4.27 ms** | **165 MiB** |

- **Zero mid-frame occlusion stalls (`Policy::History`):** Defaults to Unreal Engine 3’s previous-frame deferred occlusion path instead of switching to synchronous GPU query readbacks in busy areas, preserving GPU culling while eliminating multi-millisecond mid-frame fence stalls and extra render-pass breaks.
- **Lower Vulkan command & driver overhead:** Prevents no-op barriers from breaking active render passes, skips redundant pipeline/viewport/scissor/push-constant/descriptor/dynamic-state binds, batches `vkUpdateDescriptorSets` on Linux, and uses 256-set chunked descriptor pools with shared layouts while preserving full Vulkan robustness and upstream render-pass synchronization defaults.
- **Direct3D 12 backend overhaul:** Zero-allocation descriptor-range splitting, redundant root-descriptor bind elision, removal of unnecessary UAV barriers on read/copy states, striped parallel PSO library loading (128 key locks + pre-hashed DXIL bytecode), on-demand fence waiting, and opt-in DRED (`LO_D3D12_DRED=1`).
- **Faster CPU draw & geometry prep:** 2× unrolled AVX2 64-byte cache-line byte-swapping (with SSSE3 fallback) straight into persistently mapped write-combined upload arenas, direct-mapped framebuffer/attachment and pipeline hot caches, and renderer hot paths trained with Profile-Guided Optimization (PGO) across real Vulkan and D3D12 gameplay.
- **Smoother streaming, startup & instant exit:** 8 MiB/frame upload budget for HD texture replacement mods, bundled offline pipeline corpus (`shaders/pipelines_corpus.bin`), 30-second cooldown on background driver cache saves, lazy Vulkan shader module creation on both first launch and warm starts, and instant Vulkan exit to desktop after draining GPU work and flushing caches.

## Quick start

Extract the full Windows package into one writable folder and run **LostOdysseyRecomp.exe**. Keep all four executables together so automatic CPU selection works.

[System & graphics compatibility](COMPATIBILITY.md) · [Hard Mode guide](HARD_MODE.md) · [Privacy & offline controls](PRIVACY.md) · [Build from source](BUILD-PC.md)

## Import your game

Run **LostOdysseyRecomp.exe** in a fresh folder to open the disc importer.

1. Choose **Files** for an ISO, an extracted disc’s `default.xex`, or a Games on Demand header. Choose **Folder** to scan for multiple discs and DLC.
2. Check the detected edition and disc numbers. Disc 1 is required to start; keep all four discs available for the complete game.
3. Choose a destination and confirm. The importer remembers a custom location in `game-path.txt`.
4. For discs in separate folders, choose **Import another disc** after each import. The destination stays selected. Choose **Finish** when done.
5. To add another disc or DLC later, use **Settings → System → Import discs & DLC**. Keep your originals and back up existing saves before switching builds.

## Project origins

**freefrank and the LostOdysseyRecomp community** created the native port, game integration, disc importer, and core renderer.

[Credits and acknowledgements](CREDITS.md) · [Changes](CHANGELOG.md) · [GPLv3 License](LICENSE)

Lost Odyssey was developed by Mistwalker and feelplus and published by Microsoft. This independent project has no affiliation with or endorsement from the rights holders. Game files, DLC, generated guest source, keys, saves, and shader caches are excluded from this repository — please keep them out of issues and pull requests.
