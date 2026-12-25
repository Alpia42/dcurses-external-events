# DCurses External Events

A fork of [Devious Curses NG](https://www.loverslab.com/files/file/41083-devious-curses-ng/) by CyberCheese. Other mods can add their own weighted events to the chest, door and body roll. Devious Curses still decides whether anything fires, and a registered event only competes with the built-in weights. This fork also adds support for SLO Aroused NG and fixes several bugs from 0.9.0.

Version 0.13.2-experimental.1, based on Devious Curses NG 0.9.0.

This branch is for testing the main-thread update. A background timer queues at most one periodic gameplay pass at a time; the pass itself runs on the game thread. Use `main` for the regular background-thread build.

0.13.2 adds native debug and recovery controls to the Misc MCM page, without replacing the existing hotkey menu. Allure receives progress credit for qualifying completed scenes even during suspension; NPC influence and new encounter selection remain suspended. Mark counter initialization and removal are more reliable, including when tattoo visuals fail to update. Random Mark diagnostics now explain why selection failed, and the Belted Corset Weight setting now controls belted corsets independently. See the [native curse and event guide](docs/NativeEvents.md).

0.13.1 fixes a Dwarven collar selection lifetime bug and temporary tattoo query cleanup. It skips tattoo counts when the corresponding requirements are disabled and reduces the cost of checking and correcting Lewd Mark visuals. The regular branch retains the background-thread gameplay update.

0.12.0 adds support for Skyrim 1.7.99 and 1.7.104 and is still being tested. It keeps working on 1.5.97 and 1.6.x. On 1.7 you need SKSE 2.3.x and the 1.7 Address Library.

0.12.1 handles a broken install where SLO Aroused NG's DLL is loaded next to the real OSL Aroused. If SLO reads 0 and OSL reads more, it falls back to OSL Aroused for the session and shows a one-time popup asking to fix the install. A proper SLO install with its dummy OSL plugin is not affected.

0.12.2 stops Dwarven Cuirass masturbation from repeating when a scene fails to start, skips consequences while the player is in a scene or downed, guards the RTats call when the plugin is missing, and fixes the Unforgiving Devices set lookup typo. It also respects Suspend on chest, door and body rolls (including the external bucket), adds `DCurses_EffectsApplied` notifications, uses the Ringmaker toggle for that quest, fixes Nudity-mark dialogue credit, and checks that a pet suit form exists before locking one. Those event and notification fixes are from bondfan.

0.12.3 works with SlaveTats NG 0.9.4 and newer, whose plugin interface changed to version 2, and still works with older SlaveTats NG builds.

0.13.0 changes: two experimental options on the Misc page, both off by default. Silent Device Locking adds the player to the Devious Devices silent list (`zad_AlwaysSilent`) while events lock devices, so no equip prompt shows for each device; the player is taken off the list a few seconds after the last lock, once the container menus are closed, and again on load if a save was made in that window. Wait For Menu Close holds a curse rolled while looting until the container, loot, barter, gift, lockpicking or inventory menu is closed, then runs it shortly after; if no menu opens within about two seconds the event runs anyway. Plants skip this wait and fire on activation. Ore veins do not use it at all, whether the toggle is on or off: the ore event runs after the player has finished mining. An Abadon Level Gate (Events page, under Abadon Curse, default 0) keeps Abadon events from being picked while the player is below the set level; 0 turns it off. Mining Modifier (Main page, default 1.0) lets ore veins roll for a curse, once per vein, and Harvest Modifier (Main page, default 0.3) lets plants roll for a curse, once per plant, when the plant is activated; critters never roll.

See [docs/ExternalEvents.md](docs/ExternalEvents.md) for the register and run events, the id rules, the optional `~takekeys` flag, and a Papyrus example.

## Features

- **External events API.** Mods register a weighted bucket with `DCurses_RegisterEvent`. When it is picked, only that mod receives `DCurses_RunExternalEvent_<id>`. The MCM has an External Events page that lists what is registered.
- **Optional key loss.** An event registered with `~takekeys` rolls the MCM Key Loss Chance and removes DD keys before it runs, like the built-in bondage event. Without the flag, keys are kept.
- **SLO Aroused NG support** (3.3.0 or newer, through its native API). Arousal is read live for every actor. The arousal this mod adds is its own effect that halves over time (MCM: Arousal Half-Life). A Frigid Wash lowers arousal by 100 and wears off over a set time (MCM: Frigid Wash Duration). OSL Aroused and other SLA-compatible mods work as before.

## Install

This is a DLL. Replace `DeviousCurses.dll` in the installed Devious Curses NG 0.9.0 mod and keep the original plugin. Use the `DCurses_MCM.pex` built from `SourceScripts/DCurses_MCM.psc`. It sends `DCurses_RequestEvents` on reload and adds the External Events page and the new settings.

## Building

Visual Studio with the C++ and CMake workloads, using the vcpkg bundled with Visual Studio. `ports/commonlibsse-ng` pins CommonLibSSE NG to [MinLL/CommonLibVR](https://github.com/MinLL/CommonLibVR) v4.39.5, an MIT fork with 1.7 support. If you built 0.11.0 or older before, delete the build folder or use Delete Cache and Reconfigure so the new CommonLib gets built. Set `OUTPUT_FOLDER` to a mod folder to have the DLL copied there after a build.

The source of the Quests add-on is not public. `src/Quest/Stubs.cpp` keeps the DLL linkable and carries the add-on's save record through unchanged.

After changing the MCM block in `include/Settings.h`, run `python CODEGEN.py`. It regenerates `SourceScripts/DCurses_MCM.psc`, the English MCM strings in `translationData/`, and the generated parts of `src/Settings.cpp`. Then compile `DCurses_MCM.psc` against the SkyUI SDK, SexLab P+, PapyrusUtil and Devious Devices NG sources.

## Credits

- **CyberCheese**: Devious Curses NG, the original mod and source ([GitLab](https://gitlab.com/cybercheese/devious-curses)).
- **crajjjj**: SLO Aroused NG support, and the fixes for the stuck contraption faction, the Nocturnal piercing spectators, the settings migration and the quest save record, from [Devious-Curses-NG](https://github.com/crajjjj/Devious-Curses-NG).

## License

MIT, see [LICENSE](LICENSE). The original copyright notice is kept.
