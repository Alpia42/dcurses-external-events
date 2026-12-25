---
layout: default
title: Installation and compatibility
---

# Installation and compatibility

## What to install

DCurses External Events is an update to Devious Curses NG, not a standalone replacement for the game data. Install the original mod and its requirements first. Keep its `Devious Curses.esp`, assets and scripts, and let the fork's DLL and matching MCM script overwrite the original versions.

1. Install the original Devious Curses NG release on which the fork is based and its requirements. See the [original mod and source credits](https://github.com/Alpia42/dcurses-external-events#credits).
2. Install the fork's `SKSE/Plugins/DeviousCurses.dll` and `Scripts/DCurses_MCM.pex` together. They must be from the same update. Do not put a source `.psc` in place of its compiled `.pex`.
3. Check the winning files in your mod manager, especially if you installed an update over an older mod or use a patched MCM. Do not replace `DCursesLib.pex` with unrelated versions to troubleshoot the fork.
4. Launch through SKSE and load a save. Open the Devious Curses MCM and check its Help page. Allow the game to finish initialising before testing a curse.

## Requirements and optional integrations

Use the original mod's full requirements and versions compatible with your Skyrim runtime. These are the checks and feature dependencies most relevant to the fork:

| Component | Purpose |
| --- | --- |
| Skyrim, corresponding SKSE and Address Library | SKSE DLL loading. The fork supports 1.5.97 and 1.6.x; support for 1.7.99/1.7.104 was added in 0.12.0 and is still being tested. Match SKSE and Address Library to your runtime. |
| Backported Extended ESL Support | Required to load the original ESP on older game versions that do not natively support its extended ESL format, including 1.5.97. Skyrim 1.6.1130 and later load that format natively. |
| powerofthree's Tweaks | Required; the DLL checks that it is loaded. |
| Devious Devices NG (4.0+) | Required; the DLL obtains its device database through DDNG's API. |
| SkyUI, SexLab and a supported arousal framework | The base mod's MCM, encounter callbacks and arousal calculations. Keep their original required scripts installed. |
| SlaveTats NG and JContainers | Tattoo queries and the mark integration. Use NG, not the original SlaveTats DLL/interface. The fork supports the SlaveTats NG interface change introduced in 0.9.4. |
| Lewd Marks | Enables mark curses. Use the version without the Glow Patch, as indicated by the base mod's MCM Help page. |
| Rape Tattoos | Enables random tattoo curses and automatic Branding tattoos; not required for the other marks. |
| Unforgiving Devices | Its Abadon events and optional generic device filtering. Follow UD's own patching instructions. |
| Devious Wicked Devices / Simple Slavery | Their corresponding event categories. |
| Quick Loot IE / Advanced Nudity Detection | Optional loot-event and nudity detection integrations. |
| Cursed Outfits or other external event add-ons | Optional. They register their own event weights through the [External Events API](ExternalEvents.md). |

The Help page shows whether supported optional integrations are detected. Some event weights are automatically set to zero when their integration is missing, so check the weights again after installing an optional mod.

### Arousal framework

SLO Aroused NG 3.3.0 or newer uses its native API. OSL Aroused and other SLA-compatible mods use the existing arousal interface; consult the original mod's requirements for those versions. Avoid loading the real OSL Aroused DLL alongside SLO's implementation. A dummy compatibility plugin supplied by SLO is not the same as the real OSL DLL. If the fork detects a conflicting installation, it may warn about the fallback.

### SexLab

The original `DCursesLib` script handles both legacy SexLab and P+ scene requests. The animation selection paths differ: legacy builds filter the animation list, while P+ requests a scene using tags. The legacy Futa animation filter is not a P+ feature. A successful scene request is not guaranteed by a notification: installed animations, device restrictions and other mods still matter.

## Regular or experimental?

Use the **regular build** unless you specifically want to test the experimental update scheduler.

- Regular `0.13.2`: periodic gameplay updates use the existing background-thread approach.
- `0.13.2-experimental.1`: a background timer queues at most one update pass, then the pass runs on the game thread.

Install only one version of the DLL. Both share the same MCM source and intended mechanics. Mention which build you use in bug reports.

## Updating

Keep a separate backup save, including its SKSE co-save, and a copy of any customised JSON files before updating. Replace the DLL and MCM together; do not remove the original ESP or change its FormIDs. Check the new settings after loading and close the MCM to apply changes. If you have older copies of the files in mod-manager overwrite folders, resolve those conflicts first.

See [MCM configuration](Configuration.md) and [Troubleshooting](Troubleshooting.md) for what to check after installation.
