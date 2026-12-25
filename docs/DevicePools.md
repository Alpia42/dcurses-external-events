---
layout: default
title: Device exclusions and themes
---

# Device exclusions and themes

The generic bondage event draws from compatible devices registered with Devious Devices NG. It first builds a pool of accepted items, then applies the device type weights and the current equipment restrictions. You can customize the pool without changing the source ESPs.

## Excluding devices

The following files are stored under `Data/SKSE/Plugins/` in your game or mod-manager virtual Data folder:

| File | Purpose |
| --- | --- |
| `DeviousCursesExclusions.json` | Exclude individual devices or groups by matching an expression against the inventory item's EditorID or name. |
| `DeviousCursesModExclusions.json` | Exclude whole plugins by their exact filenames. Both inventory and rendered records are checked. |
| `DeviousCursesThemes.json` | Expressions used to pick a consistent theme for ordinary generic events. |

The files are created if missing. The default mod exclusion list contains `DeviousFollowers.esp`, `TheTrappingsOfFate.esp` and `DeviouslyAccessible.esp`. Preserve existing entries when adding new ones, including those provided by other mods. These files are JSON arrays of strings, not objects.

Example of individual exclusions:

```json
[
  "ExampleCollarEditorID",
  "red & leather",
  "ExampleHarness&!Gag"
]
```

These examples are illustrative, not names of required devices. Every matching item is removed from the generic pool. Matching is substring-based and case-insensitive, so use a sufficiently specific EditorID to avoid excluding other items accidentally. With **Misc → Use Device Names in Themes** off, only EditorIDs are matched, which is useful when using translated device names. This switch also affects individual exclusions.

Example of a whole-plugin exclusion file:

```json
[
  "DeviousFollowers.esp",
  "TheTrappingsOfFate.esp",
  "DeviouslyAccessible.esp",
  "ExampleOutfit.esp"
]
```

Replace the example filename with the actual plugin. Edit the winning file, not a copy overwritten by another mod in your mod manager.

## Expressions and themes

Use the same expression syntax for theme selections and individual exclusions:

- `&` means both parts must match.
- `|` means either part may match.
- `!` excludes a matching part from the expression.
- Parentheses group conditions, e.g. `red & (ebonite | rubber)`.

For example, the following themes are included among the defaults:

```json
[
  "red & (ebonite | rubber)",
  "black & leather",
  "iron | rust | steel",
  "rope & !(white | red | black)"
]
```

Enable **Misc → Use Device Themes** to let ordinary events choose among themes that can supply an eligible device. If no configured theme fits free device types, the random theme selection falls back to an unthemed event. With an explicit theme sent through the API or entered in the debug action, a restrictive theme may yield no suitable devices or fewer than expected. Theme matching does not override DD equipment restrictions.

A theme describes a device's name or EditorID, not the material in its mesh or a separate keyword lookup. Enable name matching only if your device names are useful for that purpose.

The Followers page also supports a theme override and a comma-separated list of DD keywords to skip when selecting follower equipment. Use those settings to keep follower equipment different from the player's.

## Apply and verify changes

After editing exclusions, open and close the MCM to prompt a device-list rebuild, or reload the game. The DLL rebuilds the pool when it detects changes to these exclusion files. Theme expressions are read when a theme is selected.

Check `DeviousCurses.log` for the total accepted device count, skipped mods and individual device-list sizes. To test a theme, use a positive weight for a matching device type and a character with free compatible device slots.

The pool always applies built-in filters, such as quest/blocked-generic keywords, custom keys and the configured **Max Held Keys** limit. Optional UD settings can further restrict it. See [generic device eligibility](NativeEvents.md#which-generic-devices-can-be-selected).

Exclusions and themes apply to generic selection, not every device operation by the base mod, its quest interactions or external add-ons. If another mod explicitly equips an item, its own rules apply.
