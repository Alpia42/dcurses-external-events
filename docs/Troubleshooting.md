---
layout: default
title: Troubleshooting and reporting
---

# Troubleshooting and reporting

Save in a separate slot before using debug or recovery options. Do not remove a locked device by deleting its inventory record or force-unequipping its rendered armor in the console; the mod and DD can still be tracking it.

## Where to start

| Symptom | What to check |
| --- | --- |
| MCM missing, settings wrong, or startup failure | Launch through SKSE; verify the original ESP and matching fork DLL/MCM script win all file conflicts. Check the DLL log for the version, ESP detection, po3 Tweaks and DDNG API messages. On older runtimes, verify Backported Extended ESL Support. |
| Optional event never happens | Check the Help page for detected integrations, the outer Events weight, the individual weights and [eligibility rules](NativeEvents.md). Some weights are reset to zero if an integration is not detected. |
| No curses when opening objects | Check Suspend Mod, Base Event Chance, source modifiers, Locations, minimum arousal, device cap and Warding Charms. Use a new eligible container. Read the calculated chance and rejection reason in the DLL log. |
| A generic device never appears | Check its category weight, Max Held Keys, existing equipment, exclusions, themes and UD filters. See [Device exclusions and themes](DevicePools.md). |
| Random Mark does nothing | Ensure Lewd Marks is detected, no mark is active and at least one eligible individual mark has positive weight. Allure and Painslut require Sex → Enabled for random selection. The outer mark event weight does not control the forced debug action. |
| An encounter notification appears but no scene starts | A message can be displayed before SexLab accepts a scene request. Test whether a normal scene starts independently, check your device and animation restrictions, then provide the Papyrus and SexLab logs. |
| Allure counter does not decrease | Check that a qualifying scene actually completed with the player and another actor. The DLL should log an Allure counter decrement. Since 0.13.2 this credit also works during suspension. A notification alone is not progress. |
| Many effects or counters stop updating | Check Suspend Mod, menus, active scenes and stale animation/contraption state. The periodic update waits until the game is in an appropriate state. A stuck animation faction may also pause other mechanics. |
| Hotkey debug menu will not open | Verify its configured keyboard key, close the MCM and return to gameplay. The original menu depends on UIExtensions. Use the native MCM Debug controls in 0.13.2 as an alternative. |
| External Events list is empty | Check the add-on installation and settings, its registration messages after game load, and the MCM list after allowing time for registration. See [External Events API](ExternalEvents.md). |

## Recovery

Starting with 0.13.2, open **Misc → Debug** in the MCM, select a category and action, confirm removal where prompted, and close the MCM to run the queued action. When anti-cheat locks the normal settings pages, recovery actions remain available there. The existing hotkey menu still works independently.

- Remove Mark clears the current gameplay mark and attempts to remove its own tattoo layers. It does not intentionally delete unrelated tattoos.
- Remove All Basic/Restraints unlocks eligible generic DD devices. This can include equipment from other mods.
- Remove All Oppressive removes the base mod's special oppressive devices. Other mods' special devices have their own recovery paths.

These actions do not reset every other mod or replace a normal release method. See [native events and recovery](NativeEvents.md) for individual curse mechanics.

## Logs to attach

The default locations for Skyrim Special Edition are normally under `Documents/My Games/Skyrim Special Edition/` (or your runtime's equivalent My Games folder):

| File | Location and use |
| --- | --- |
| `DeviousCurses.log` | `SKSE/` — DLL initialization, selections, event failures and counter progress. TRACE messages are already logged without enabling developer debug mode. |
| `Papyrus.0.log` | `Logs/Script/` — script errors, stack dumps and SexLab request traces. Enable Papyrus logging before reproducing the issue. |
| `skse64.log` | `SKSE/` — SKSE DLL loading and version information. |
| `SexLabUtil.log` (where available) | `SKSE/` — especially useful when testing a failed P+ scene request. Include any relevant SexLab-specific log your installed version provides. |
| `DeviousCurses.json` | `Data/SKSE/Plugins/` — the active shared settings, unless using save-dependent settings. If using MO2, locate the winning file in the virtual Data folder or Overwrite. |

If Papyrus logging is off, enable it in the active `Skyrim.ini` (the profile-specific INI in MO2, if used):

```ini
[Papyrus]
bEnableLogging=1
bEnableTrace=1
```

Reproduce the problem in a short session and exit the game before collecting the logs. Start-up logs without the failing action rarely explain a gameplay issue. A large stack dump may identify an overloaded VM, but the presence of a script in one dump is not proof that script caused the backlog.

Developer `debugMode` in the Devious Curses JSON adds detailed timing and other developer diagnostics. It is not necessary for most bug reports. The MCM's debug hotkey and native Debug controls are separate recovery/testing features.

## What to include in a bug report

1. The Devious Curses build (regular or experimental), Skyrim runtime, SKSE, DDNG, SexLab version and any integration involved.
2. Exact steps to reproduce, what you expected and what actually happened. Quote any notification or error as shown and include the approximate time.
3. Whether it also happens on a separate test save, and whether it happens without the relevant device or mark.
4. For scene/counter issues, whether a scene started, completed, or ended prematurely, which mod initiated it, and whether Suspend Mod was active.
5. The complete relevant logs and settings listed above, rather than only a screenshot of the final error. For a crash, include the crash log from your installed crash logger if available.

If you're using a mod manager and suspect mismatched scripts, include which mod supplies the winning `DeviousCurses.dll`, `DCurses_MCM.pex` and `DCursesLib.pex`. The latter ordinarily comes from the original mod. Remove unrelated personal information from logs before posting them publicly.
