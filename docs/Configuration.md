---
layout: default
title: MCM configuration
---

# MCM configuration

The MCM lets you control how often curses happen, which outcomes are selected, the devices that can appear and how certain ongoing effects behave. These settings are separate. Increasing a device weight does not increase the initial chance that a curse happens.

## Understand the three rolls

1. **Main and Locations:** whether opening or activating something rolls a successful curse.
2. **Events:** which eligible curse type is picked after a successful roll.
3. **Devices, Lewd Marks or Oppressive Devices:** the selection within that curse type.

For the last two stages, weights are relative to the other available outcomes. For example, if the only two eligible outcomes have weights 80 and 20, they contribute 80% and 20% of that choice. Doubling both weights leaves the ratio unchanged. A zero weight removes an outcome from its ordinary lottery. When a candidate cannot run due to eligibility, another outcome may be tried.

External event weights compete in the second roll. Change those weights in the add-on that registered them, not by changing the displayed External Events list. See the [native eligibility rules](NativeEvents.md) for all built-in outcomes.

## Adjusting how often curses occur

**Main → Base Event Chance** is 6.5% by default. Object, location, lock difficulty, arousal and event scaling modifiers can multiply it. If the base chance were 5%, an ordinary container with a 2× multiplier would contribute 10% before the other modifiers.

- Setting a source modifier to zero excludes that source from the ordinary roll. Mining and harvesting have separate modifiers. Disable **Dragon Hoards** if you do not want its special dragon-loot behavior; some normal restrictions are bypassed by dragon hoards.
- With **Event Scaling** enabled, the chance is reduced after an event and rises with successive misses. The target controls how quickly that happens, not a guaranteed number of activations between curses.
- **Minimum Arousal** and **Restraints Cap** can block a normal event even if the calculated chance is high. The cap is checked before the event; it is not a hard limit on the final outfit.
- The **Container Gold Value** threshold, object type and recent activation history can also affect eligibility. For testing, use new eligible objects rather than repeatedly reopening one chest.
- **Locations → Lock Bypass / Theft Bypass** sets minimum location modifiers for locked or stolen objects. Setting a city multiplier to zero alone will not block every curse in a city. A Warding Charm can absorb a valid roll.

The DLL logs the contributing modifiers and calculated chance after eligibility checks. Look for an `Event: ... Total:` entry to understand a specific roll.

## Control outcomes rather than just frequency

- Prefer ordinary equipment over marks or special devices? Keep Bondage Curse Weight positive and reduce the other **Events** weights. External events and special quest hooks have their own rules.
- Want only one mark to appear normally? Keep the outer Lewd Mark Weight positive, set other individual mark weights to zero, and ensure the desired mark meets its extra prerequisites. A direct named-mark debug action is not the same test as Add Random Mark.
- Want fewer devices? Lower Min Restraints, Max Restraints and Boss Restraints. Review **Belt Plugs** and **Free Plugs** as these can increase the actual number equipped beyond the target.
- Want to exclude an item or pack? Adjust the **Devices** type weights, **Keys → Max Held Keys** or use [device exclusions and themes](DevicePools.md). Changing one item category's weight does not remove every possible occurrence of that device type: direct quest and special mechanics may equip items outside ordinary generic selection.

## Encounters, consequences and suspension

The **Sex** and **Consequences** pages govern systems separate from curse rolls.

- **Sex → Enabled** is the master restriction for the normal encounter system. The separate Random Sex switch controls periodic encounters. Allure and Painslut are excluded from random mark selection if the master switch is off.
- **Consequences** has its own NPC reaction requirements and outcome weights. Turning it off does not disable object curses; turning off Random Sex does not disable every consequence-based encounter.
- **Help → Suspend Mod** pauses normal curse rolls and routine effects. Other mods may set this switch using DHLP events. Existing Allure completion credit is still recorded during suspension in 0.13.2, but new NPC influence and encounters remain paused.

Use the [native events guide](NativeEvents.md) for details on ongoing marks, devices and quest interactions.

## Settings and saves

By default, the DLL reads and writes `Data/SKSE/Plugins/DeviousCurses.json`, including saving settings when the MCM closes. **Misc → Save Dependent Settings** changes the behavior so that settings are kept with the save rather than synchronised through the shared JSON. The mod also keeps ongoing curse state and counters in the save/co-save; changing default requirements does not necessarily change an existing mark's remaining count.

Back up your settings file before manually editing or resetting it. The Help page's **Return to Default [WARNING]** resets the MCM settings when you close the menu. It is not a cleanup action for active devices or marks.

The settings are applied when you close the MCM. Some options trigger a device-list rebuild, which can briefly take longer on a large load order. For further diagnosis, see [Troubleshooting](Troubleshooting.md).
