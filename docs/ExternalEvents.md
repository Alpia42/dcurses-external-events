---
layout: default
title: External event rolls
---

# External event rolls

Added in 0.10.0. Since 0.10.1, NaN or infinite weights are rejected, `wickeddevices` is reserved, and taking over another plugin's id logs a warning. Since 0.11.0, the run event is targeted per id (`DCurses_RunExternalEvent_<id>`) and the optional `~takekeys` flag lets an event take the player's keys.

Other mods can add a weighted bucket to the event roll that runs for chests, doors, bodies, the Stones of Barenziah, and `DCurses_DoEvent` with no argument. Devious Curses still decides whether any event fires. A registered event only competes with the built-in curse weights, on the same 0 to 500 scale. The DLL clamps a weight at 10000.

Registrations are not saved. The list is cleared on every load and on a new game, so register again each time. A weight of `0` or less removes the event. A weight that is NaN or infinite is rejected with a warning and changes nothing. A weight above 10000 is clamped to 10000 with a warning. Sending the same id again replaces its weight and display name. It does not add a second bucket.

Ids are case-insensitive. Letters, numbers, `_`, and `-` only, up to 64 characters. Add an optional display name after `~`, up to 80 characters. The whole string is lowercased, so the display name is shown in lower case. These ids are reserved: `bondage`, `oppressive`, `oppresive`, `contraption`, `tattoo`, `mark`, `lewdmark`, `simpleslavery`, `wicked`, `wickeddevice`, `wickeddevices`, `abadon`, `abadonplug`, `abadonset`, `abadonwarrior`, `abadonscout`, `abadonwitch`, `external`. An invalid or reserved id is rejected with a warning in the log.

### Key loss: `~takekeys`

By default an external event does not touch the player's keys. Add `takekeys` as a third part, after a second `~`, to opt in: `"MyCurse~My Curse~takekeys"`. Leave the display name empty to keep the id as the name: `"MyCurse~~takekeys"`. The flag is case-insensitive. When such an event is picked, Devious Curses rolls the MCM Key Loss Chance setting first, the same roll the standard bondage event uses, and on a hit removes all Restraints, Chastity and Piercing keys from the DD Integration master (and the Volatile Gem, unless the living latex rules keep it) from the player before your run event is sent. Custom keys from other mods are not touched. Registering the same id again also replaces the flag, so sending it without `~takekeys` turns key loss off. An unknown flag is ignored with a warning in the log.

## Register

Register when your quest starts, and again on reload. `RegisterForModEvent` does not survive a save load. Devious Curses also sends `DCurses_RequestEvents` once on reload. The same id replaces its weight, so answering both is safe. This needs the recompiled `DCurses_MCM.psc` from this fork. It is not sent on a new game, so also register in `OnInit`.

The quest script extends `SKI_QuestBase`, with `SKI_PlayerLoadGameAlias` on its player alias, so `OnGameReload` runs on every load.

```papyrus
Scriptname MyMod_DCBridge extends SKI_QuestBase

float Property EventWeight = 25.0 Auto

Event OnInit()
    RegisterListeners()
    SendModEvent("DCurses_RegisterEvent", "MyCurse~My Curse~takekeys", EventWeight)
EndEvent

Event OnGameReload()
    RegisterListeners()
    SendModEvent("DCurses_RegisterEvent", "MyCurse~My Curse~takekeys", EventWeight)
EndEvent

Event OnDCRequestEvents(string eventName, string strArg, float numArg, Form sender)
    SendModEvent("DCurses_RegisterEvent", "MyCurse~My Curse~takekeys", EventWeight)
EndEvent

Function RegisterListeners()
    RegisterForModEvent("DCurses_RequestEvents", "OnDCRequestEvents")
    ; The run event is named after your id, so only your script receives it.
    RegisterForModEvent("DCurses_RunExternalEvent_mycurse", "OnDCRunExternal")
EndFunction
```

`DCurses_UnregisterEvent` with the same id removes it. A weight of `0` or less does the same.

Devious Curses notes which plugin sent the register event (the plugin of the form that called `SendModEvent`). If a different plugin later registers the same id, the log warns `External event '<id>' from <new> replaces the one registered by <old>.` The new registration still replaces the old one, so pick an id unlikely to clash, for example one with your mod's prefix. Unregistering does not check the owner.

The mod events on this page are the supported interface.

## Run

When the bucket is picked, it counts as the roll, even if no mod reacts. Devious Curses does not fall back to another event. The run event is targeted: it is sent as `DCurses_RunExternalEvent_<id>`, with the lowercased id, so only a script that registered for that exact name receives it. There is no shared `DCurses_RunExternalEvent` broadcast anymore. A mod with several ids registers one listener per id; they can all point at the same handler, which gets the id as its first argument.

```papyrus
Event OnDCRunExternal(String eventId, String containerName, Bool isBoss, Form akActor)
    ; eventId is "mycurse". With ~takekeys, the key loss roll has already happened.
    ; containerName is the chest, door, body, ore vein, plant, or stone name, or "" for DCurses_DoEvent. akActor is the player.
    ; isBoss is true for a boss or dragon body.
EndEvent
```

When the player rolls a curse while looting and Wait For Menu Close is on (Misc page, default off, experimental), the run event is sent only after the container, loot, barter, gift, lockpicking or inventory menu is closed (about 0.5 s later), or after about 2 s if no menu opens. Rolls from plants are not held and fire on activation. Rolls from ore veins are held until the player has finished mining, whether the toggle is on or off. The same applies to events picked by that roll. `DCurses_DoEvent` sent by another mod is not held: it runs at once, so a mod that wants to avoid open menus should send it when no menu is open.

`DCurses_EventTriggered` is also sent, as `Event OnDCTriggered(String eventName, String eventSource, Form akActor, String otherEventData)`. `eventName` is the id, `eventSource` is the container name, `akActor` is the player, and `otherEventData` is `External`.

`DCurses_EffectsApplied` reports the same attempt with the affected actor as `sender`, zero as `numArg`, and JSON in `strArg`. For example, `{"curse":"mycurse","source":"Chest","detail":"External","status":"attempted"}`. It also covers built-in traps that send `DCurses_EventTriggered`. The payload describes the attempt only.

## Built-in notifications

Initial oppressive device requests use `Oppressive` with one of these `detail` values: `SummonerCollar`, `LivingLatex`, `DwarvenCuirass`, `MadnessPlug`, or `NocturnalPiercing`. Latex and cuirass variants share their detail values. Direct mark selection emits `LewdMark` with the selected mark name when the mark is added.

Direct quest operations use `QuestInteraction` with an empty `source`.

| `detail` | Operation |
|---|---|
| `MeridiaBrandingMark` | Add the Branding mark |
| `SanguineStart` | Swap plugs or add the Nudity mark |
| `SanguineEnd` | Award a magic key or remove the Nudity mark |
| `BrelynaPetSuit` | Request a pet suit |
| `DwemerMuseumHeatMark` | Add the Heat mark |
| `CompanionsPuppyCollar` | Request a puppy collar |
| `Ringmaker` | Grant Lucky Piercings and request devices |
| `DeliveryReward` | Award a magic key |

Quest handlers can also emit `Bondage` or `Oppressive` for separate device requests. Saarthal's amulet removal is outside its `Oppressive` notification.

## Nudity dialogue credit

Send `DCurses_NudityTalkedTo` without a payload to request one credit. The player needs an active Nudity mark, a positive counter, and must meet the Nudity and gag rules while DCurses is active. Credit works with consequences disabled. The caller decides when to send it. Vanilla dialogue can still credit the same NPC repeatedly.

## Confirmation

The log records `Registered external event '<id>' weight N (<plugin>).` (with `, takes keys` after the weight when flagged) the first time an id is seen after a load, and `Updated external event '<id>' weight N (<plugin>).` when it is sent again. It also logs `Unregistered external event`, `Cleared external events.` on each load, `Ran external event <id> (<name>) from '<container>'` when the bucket is picked, `External event <id> removed keys.` when a `~takekeys` event wins the key loss roll, an unknown-flag warning, and a warning for a rejected id, a NaN or infinite weight, a clamped weight, or an id taken over from another plugin. There is no on-screen notice.

The Devious Curses MCM has an External Events page. It lists each registered display name, id, and weight, or `None registered`. It does not edit the weight. The mod that registered the event owns that.

## Suspend

The DCurses MCM Suspend toggle and the `dhlp-Suspend` / `dhlp-Resume` events set the same switch. While it is on, chest, door and body rolls stop, including the external event bucket. `dhlp-Resume` or turning the toggle off starts them again.
