# Player privacy

The Windows PC Performance Edition runs offline by default. Application auto-updating, telemetry, Discord presence and log uploading are disabled/omitted, and pipeline recipes are bundled locally.

GitHub shader-pack downloads are **opt-in** — no network request is made unless you explicitly choose to download:

- On first launch when no matching shader pack is installed for your active renderer (Vulkan or Direct3D 12), a local prompt lets you choose **Download** or **Skip**. Clicking **Skip** stays completely offline (zero GitHub requests) and remembers your choice until the shaders change.
- You can also trigger a download anytime later via **Settings → Shader bundle → Download again**, or set `LO_SHADER_PACK_DOWNLOAD=1` to download automatically without prompting.

When opted in, both `index.json` and the matching pack come from the [dajari87/LostOdysseyRecomp-PC-Performance shader-packs release](https://github.com/dajari87/LostOdysseyRecomp-PC-Performance/releases/tag/shader-packs). GitHub and its download servers receive your IP address and normal HTTP request information. The player matches and SHA-256-verifies the pack locally and does not upload game files or saves.

Set `LO_SHADER_PACK_DOWNLOAD=0` to skip the prompt and block all shader-pack network checks. Developers can override the index address with `LO_SHADER_PACK_INDEX_URL`. Build with `-DLO_ENABLE_UPSTREAM_SHADER_PACKS=OFF` to remove download support entirely.

`LO_UPDATE_REPOSITORY` also defaults to `dajari87/LostOdysseyRecomp-PC-Performance` and `automatic_updates` defaults to `0` (off) for builds that enable the updater.

The installer reads local media and writes the selected content to a local destination. A custom path is recorded in game-path.txt.

Settings, user profiles, saves, mods, caches, logs and crash dumps can contain personal data, including local file paths. Review diagnostics before sharing. Debug captures are compressed locally using miniz.

The player does not require an account. Third-party mods, Steam, Windows, third-party overlays and GPU drivers have their own behavior.
