---
layout: default
title: Native events and active curses
---

# Native events and active curses

A player-facing guide to the built-in Devious Curses NG mechanics in this fork. This describes what the mod does, which MCM settings control it, and how to get free again. It does not cover events registered by other mods. Some event categories require optional integrations. Actual availability depends on your installed mods and their device pools.

## How a curse is rolled

There are two decisions: **whether a curse triggers**, and **which curse is selected**.

- **Main** controls the initial chance, with separate multipliers for containers, boss chests, corpses, pickpocketing, doors, mining and harvesting. The base chance is 6.5% with default settings. A modifier of 0 disables that source. Only locked doors are considered by default.
- Container value, lock difficulty, location, the player's current arousal and restraint count can affect eligibility or the final chance. **Locations** controls area multipliers; locked and stolen objects have separate minimum location modifiers, so a normally safe town is not necessarily safe from theft-related curses. Dragon hoards have special rules.
- With **Event Scaling** enabled, the chance is reduced shortly after an event and increases after successive misses. Plant-harvesting misses do not advance this scaling counter.
- **Events** controls relative outcome weights, not percentages of activations. An outcome with weight 0 is not picked by the normal lottery. If a selected outcome reports that it cannot run, another eligible outcome can be tried. A successful initial roll is not a guarantee of any particular item or event.
- A Warding Charm can absorb a successful normal curse roll and is consumed in the process.
- The mod remembers recently processed objects; repeatedly opening the same container is not a reliable way to obtain another event. Mining and harvesting are checked once per remembered reference. Critters are not harvesting targets.
- **Wait For Menu Close** on Misc holds eligible loot-related events until the relevant menu has closed. Plant events run on activation; ore events normally wait until mining ends, regardless of this option. **Silent Device Locking** is a separate experimental option for reducing individual DD equip prompts.

The remaining sections describe the outcomes, not additional modifiers to the initial roll.

## Curses (Events page)

| Event | What happens | Availability / release |
| --- | --- | --- |
| Bondage Curse | Selects compatible generic DD devices. Main and Devices govern the number and types; boss chests can add devices. Themes, conflict checks, exclusions and key limits can narrow the available pool. | Devious Devices NG. Use the normal DD removal methods. The Key Loss Chance may also remove held keys. |
| Oppressive Curse | Chooses one of the special devices described below. | Separate weights on Oppressive Devices. These devices have their own release conditions, rather than ordinary generic-device escape rules. |
| Contraption Curse | Places the actor in a DD contraption; may also apply compatible devices. | DD Contraptions. The release time is expressed in **in-game hours** (default 4); zero disables automatic timed release. Additional device settings control the accompanying equipment. |
| Wicked Curse | Requests a device from Devious Wicked Devices. | Requires that mod; its own settings and release mechanics govern the outcome. |
| Tattoo Curse | Requests random tattoos from the tattoo integration. | Requires the supported Rape Tattoos integration and SlaveTats NG. The tattoo count range and cap are configurable. |
| Mark Curse | Applies one of the persistent Lewd Marks below, if no mark is already active. | Requires Lewd Marks and working SlaveTats NG/JContainers. Individual marks have separate weights and progress requirements. |
| Simple Slavery | Transfers the player to the optional Simple Slavery integration. | Disabled by default (weight 0); requires Simple Slavery and the configured minimum number of restraints. Protected-device conditions may prevent the handoff. The receiving mod governs the outcome and recovery. |
| Abadon Plug | Hands off to Unforgiving Devices' Abadon mechanic. | Requires UD and a compatible device situation. Follow UD's own release mechanics. |
| Abadon Warrior, Scout and Witch | Selects compatible pieces from the corresponding UD set. Each set has its own weight and item count. | Requires UD. The optional Abadon Level Gate applies to the plug and all three sets in the normal curse lottery. Zero disables the gate. |

The **Followers** page controls whether compatible followers can also receive generic-device or tattoo curses and their equipment restrictions. Other outcomes do not automatically affect every follower.

### Which generic devices can be selected?

- **Main → Min Restraints / Max Restraints** sets the target number for ordinary bondage events. **Boss Restraints** adds to it for boss chests, and **Boss Heavy Restraints** restricts ordinary heavy-device rolls to boss chests (explicit device count overrides can bypass this last restriction). **Restraints Cap** governs whether a normal curse can trigger, rather than being a hard cap on the final outfit.
- The **Devices** weights choose among eligible device types, then a random item is selected from the chosen type. A zero weight excludes that type from ordinary weighted selection; a high weight cannot make an empty or incompatible pool selectable. **Corset Weight** and **Belted Corset Weight** are separate. **Hobble Dress Difficulty** divides the hobble-dress weight between relaxed and forced-walk dresses.
- **Devices → Belt Plugs** can add basic plugs when a belt is selected, independently of the ordinary plug weights. **Free Plugs** means randomly selected plugs do not use up the target device count. **Use Gendered Chastity**, **Use Gendered Plugs** and **Leg Shackles** narrow the kinds of devices available.
- **Keys → Max Held Keys** also filters the device pool: a single item requiring more keys than this limit is excluded. Zero disables the limit. For example, a device needing four keys cannot be randomly selected with the default limit of three.
- The mod skips blocked-generic and quest devices, devices requiring nonstandard keys, and keyless devices with 100% lock-access difficulty. Current equipment and already selected devices can block other types through their DD keywords. **Misc → Use Device Themes**, explicit themes and the follower theme/keyword settings can narrow the remaining pool further.
- The **Unforgiving Devices** page controls whether only UD-compatible devices are accepted and whether ordinary random selection includes UD Abadon devices, sets or miscellaneous devices. The Abadon Plug itself is excluded from the generic pool; its own event uses the Events page.
- Custom exclusions are read from `Data/SKSE/Plugins/DeviousCursesExclusions.json` (individual device conditions) and `DeviousCursesModExclusions.json` in the same folder (whole plugins). These filters are for generic selection, not a way to disable all special or quest events.

If you want to test a specific device type, use an empty equipment slot, a positive weight for that type, compatible installed devices and an appropriate key limit. The debug Bondage action skips the outer curse lottery, but still uses the generic device selector and its filters.

## Lewd Marks

Marks are persistent gameplay states with associated tattoos. Their progress is tracked internally in the SKSE co-save and shown as an active magic effect. For counter-based marks, the starting requirement can vary around the MCM value (normally 80–120%, rounded down). Quest interactions can apply their own variation.

| Mark | Main effect | How it clears |
| --- | --- | --- |
| Allure | Affects nearby NPC arousal and encounter frequency. | The remaining count falls by one per qualifying completed SexLab scene involving the player and another actor. A notification alone is not progress. |
| Heat | Periodically increases the player's arousal. | Open eligible new containers; already processed containers and other object types do not generally count. |
| Branding | Requires the player to accumulate tattoos. Optional punishment can remove gold if the tattoo total falls. | Reach the configured tattoo total. The mark itself contributes tattoo layers. |
| Healslut | Changes combat behavior and reacts to restoration spells cast on followers. | Heal followers with qualifying Restoration effects. Credit uses the matching spell magnitude rather than actual missing health, so full-health followers can count; concentration effects use reduced credit. |
| Bondage | Increases the chance of a generic-device curse and raises its restraint cap. | Progress is recorded by DCurses when its standard device event selects pieces for the player. It is not a general tracker of every device equipped by other mods. |
| Nudity | Enforces clothing restrictions, with an optional chest-only mode and additional slot list. | Qualifying dialogue while the player meets the nudity check; gagged dialogue may be excluded by settings. |
| Painslut | Reacts to hits received by the player. | Defeat qualifying enemies while the player's arousal meets the configured threshold. |

### Which marks can be selected?

**Events → Lewd Mark Weight** determines how often the normal curse lottery chooses a mark event. The individual weights on **Lewd Marks** determine which eligible mark is chosen. A mark cannot be rolled while another is already active. The random selector also requires Lewd Marks to be available through SlaveTats NG and JContainers.

| Mark | Additional selection requirements |
| --- | --- |
| Allure and Painslut | **Sex → Enabled** must be on. The separate Random Sex toggle is not checked by mark selection. |
| Branding | The current tattoo count must be less than half of **Total Tattoos** (integer division). For a total of 12, five tattoos is eligible; six is not. |
| Heat, Bondage, Nudity and Healslut | No additional mark-specific selection gate beyond their weight and the general requirements. |

A debug **Add Random Mark** skips the outer event weight but still uses the eligible individual mark weights. For example, setting Allure to 500 and every other mark to zero will still fail if Sex → Enabled is off. Directly selecting a named mark bypasses the random selection rules and can replace a current mark.

Turning Sex → Enabled off does not automatically remove an existing Allure mark. DCurses will stop selecting its own encounters, but the mark's periodic NPC arousal effect remains active. Completed encounters from other mods can still credit the counter and remove the mark. If no qualifying encounters occur, use the mark-only debug removal.

The numeric mark counters are not changed by editing the initial requirements after assignment. The initial setting determines a new mark's requirement; the current value is save-local. Completion removes the active mark and its two visual layers, not all of the player's tattoos.

The MCM's **Suspend** setting pauses normal curse rolls and routine effects. In particular, Heat and Nudity progress is tied to their active gameplay paths. Other mods may also send DHLP suspension events during their own scenes. Do not assume that every subsystem advances while suspended. Allure credits qualifying completion callbacks even during suspension; its displayed counter and completion are processed after animation/menu guards clear, while NPC influence and new encounter selection remain suspended. Other mark-specific suspension behavior is unchanged.

## Oppressive devices

These are the special devices implemented by Devious Curses itself, not the similarly named devices added by other mods. The **Only One** toggle limits new random oppressive curses while one is already worn; individual quest interactions can have different rules.

- **Summoner Collar:** has its own summon-related completion counter and may drain magicka. Only matching player-commanded summon encounters count; other scenes do not. Track its remaining requirement in Active Effects. On completion, it can either remove itself or supply its special key, depending on Auto Remove.
- **Living Latex:** starts dormant. After its initial waiting period, combat can awaken it. The awakened suit can be weakened by shock damage or a Volatile Gem. If Clinging is enabled, remove the associated black rubber/ebonite devices before the suit dissolves. Extra periodic equipment and the open-suit variant are configurable. This is separate from Cursed Outfits' Living Armour.
- **Dwarven Cuirass:** consumes eligible Dwemer components (such as gears and gyros) toward its displayed value requirement. Ordinary dwarven ingots and tableware do not count. It can apply additional equipment along the way; the appropriate components reduce its remaining value until the release sequence. Its normal random event can be restricted to Dwemer locations.
- **Madness Plug:** has a multi-stage device counter. The Number of Events and Orgasms Per Event settings determine the stage requirements, and Only Device Orgasms controls which completion events count. Some stages can change the remaining requirement. Watch Active Effects for progress; completion handles removal. **True Madness** is an especially consequential optional setting that can permit permanent character changes.
- **Nocturnal Piercings:** grants a conditional invisibility effect and tracks completed scenes meeting the configured spectator requirement. Participants themselves do not count as spectators. The remaining requirement is shown in Active Effects. Its scripted completion removes the special device and may apply further generic equipment.

Each has its own weight and settings on **Oppressive Devices**. If a special device fails to progress, use the recovery options below rather than deleting its inventory record or forcing removal of its rendered armor in the console.

### Which oppressive devices can be selected?

**Events → Oppressive Curse Weight** controls entry into this event category; the individual weights on **Oppressive Devices** control the choice within it. **Only One** rejects a random oppressive event when any of its special devices is already worn. A failed candidate is removed from the current roll and another eligible weighted candidate can be tried.

| Device | Additional selection requirements |
| --- | --- |
| Summoner Collar | **Sex → Enabled** and **Allow Creature Actors** must both be on. An existing non-generic collar prevents selection. |
| Living Latex | No existing non-generic suit. **Use Open Catsuit** selects the visual/device variant when newly equipped. |
| Dwarven Cuirass | **Require Location** limits the normal event to Dwemer locations. Protected non-generic suits, heavy restraints, arm/leg cuffs, gloves or boots can block it. **Heavy Restraint** selects the alternative cuirass variant. |
| Madness Plug | An existing non-generic anal plug blocks it. **Belt Filter** also rejects a non-generic belt or vaginal plug. |
| Nocturnal Piercings | An existing non-generic vaginal piercing blocks it. The random selection path does not check Sex → Enabled, although ordinary completion requires qualifying encounters. |

These special events can replace eligible generic devices. The corresponding dedicated debug actions and quest interactions may bypass the random weights or location/Only One restrictions, but should not be assumed to override every equipment check.

## Encounters and consequences

These are separate from the object-activation curse lottery.

- **Sex** governs the optional SexLab encounter system, including enable/disable, eligible participants, cooldowns and restrictions. Disable this feature if you do not want those events. A popup does not mean that SexLab successfully started or completed a scene.
- **Consequences** governs NPC reactions during dialogue and periodic proximity scans, including reactions to clothing, restraints, tattoos and trespassing. Some reactions are checked after a scene ends rather than during the scan. Separate guard settings control penalties and fines.
- The possible results include an additional device, tattoo, SexLab encounter, a fine where applicable, or mercy (such as help with a device or useful item). The consequences subsystem has its own chances, outcome weights and actor filters. **Try All Consequences** changes whether a failed result can fall through to another. Turning off consequences does not by itself disable the separate curse lottery.

A locked or stalled scene can prevent the periodic gameplay update. If effects stop updating after a scene, check the logs rather than assuming a mark or a device has been permanently broken.

## Quest interactions (spoilers)

The **Quest Interactions** MCM page independently controls these additions to existing Skyrim quests. These are scripted hooks, not extra random event weights. They can apply a specific mark/device or a themed generic curse; they still depend on the appropriate integrations and compatible equipment. Disable this category or the individual quest toggle before the relevant interaction if you prefer the unmodified quest.

| Quest / setting | Built-in modification |
| --- | --- |
| The Break of Dawn (Malkoran) | Applies the Branding Mark after the relevant Daedric quest stage. |
| A Night to Remember (Sanguine) | Adds themed equipment and the Nudity Mark during the quest; the ending gives a Magic Key and removes an active Nudity Mark. |
| The Black Star | Adds a themed curse during the quest. |
| The Mind of Madness (Sheogorath) | Can apply the Madness Plug. |
| Diplomatic Immunity (Thalmor Embassy) | Replaces the party outfit with a themed device selection if compatible items can be found. |
| Under Saarthal | The designated amulet interaction can replace the amulet with a Summoner Collar. |
| Brelyna's Practice | Her spells can apply a shorter randomized mark or a pet suit, subject to eligibility. |
| Dwemer Museum | Can apply the Heat Mark and Dwarven Cuirass in the associated Thieves Guild interaction. |
| Trinity Restored | Can apply the Nocturnal Piercings. |
| Proving Honor | A themed silver-device curse on the relevant quest object. |
| Companions collar interaction | A separate quest-stage hook may supply a collar if none is worn. |
| Laid to Rest | Adds a themed curse during the quest. |
| The Man Who Cried Wolf | Adds a themed curse once combat ends. |
| Ringmaker | Adds themed gold equipment, including optional integration equipment if present. |
| Delivery & Rare Gifts | The delivery stages can apply a device challenge; the later stage can provide a Magic Key or an additional curse. |
| No Stone Unturned | Activating the relevant gemstone can trigger a curse while within the restraint cap. |

This list covers the quest interactions contained in the base DLL. It does not describe the separate Devious Curses - Quests add-on.

## Useful items and getting free

- **Keys:** Keys can appear in eligible containers, corpses and pickpocket inventories under the Keys settings. Relevant-key preference, held-key cap and key forgiveness affect availability. The regular devices follow DD's escape rules.
- **Magic Key:** Removes generic restraints when used. It destroys the eligible generic restraints it removes. It can additionally remove one randomly selected oppressive device if its MCM option is enabled. It is not a universal release for unrelated quest or special devices.
- **Tattoo Charm:** Removes tattoos and the current mark. This is broader than removing just a mark; use the mark-only recovery action if you want to keep unrelated tattoos.
- **Warding Charm:** Consumed to cancel a qualifying normal curse roll. It does not undo an already active effect.
- **Volatile Gem:** A recovery item relevant to Living Latex.
- **Frigid Wash:** Reduces arousal. With SLO Aroused NG it applies the configured temporary effect rather than directly overwriting the framework's shared value.

For troubleshooting, the original debug hotkey is on **Misc** and opens the UIExtensions debug menu. It offers **Marks → Remove Mark**, **Oppressive Devices → Remove All Oppressive Devices**, and **Remove All Basic**. The last action removes eligible generic DD restraints regardless of which mod originally equipped them. Use it deliberately. These are separate actions; they do not reset all settings or clear every other mod's quest state.

The MCM also provides native Debug controls on **Misc**. Select a category and action, confirm cleanup when prompted, and close the MCM to execute the queued action. When anti-cheat locks the ordinary settings pages, only recovery actions are available from the locked view. The original hotkey menu remains available independently. See the selection rules above if a random debug action reports no eligible outcome.

Save in a separate slot before using recovery if you want to preserve your current game state. If something fails, report the exact action and symptom, the installed DCurses/DDNG/SexLab versions, `DeviousCurses.log`, `Papyrus.0.log` and `skse64.log`. The usual DLL log already records TRACE-level output; enabling JSON developer debug mode is not required for ordinary reports.

---

Reference: native implementations in [Events.cpp](https://github.com/Alpia42/dcurses-external-events/blob/main/src/Events.cpp), [Tats.cpp](https://github.com/Alpia42/dcurses-external-events/blob/main/src/Tats.cpp), [OppDevices.cpp](https://github.com/Alpia42/dcurses-external-events/blob/main/src/OppDevices.cpp), [Consequences.cpp](https://github.com/Alpia42/dcurses-external-events/blob/main/src/Consequences.cpp), [QuestInteractions.cpp](https://github.com/Alpia42/dcurses-external-events/blob/main/src/QuestInteractions.cpp) and the [MCM settings definitions](https://github.com/Alpia42/dcurses-external-events/blob/main/include/Settings.h).
