#include "Tats.h"
#include <mutex>
#include <atomic>
#include <chrono>
#include <optional>
#include <exception>

#pragma warning(default : 4062)

#include "apis/jcontainers.hpp"
#include "Consequences.h"
#include "Settings.h"
#include "MGEF_Controller.h"
#include "Sex.h"
#include "Serializer.h"
#include "Utils.h"
#include "Scripting.h"
#include "Translation.h"
#include "Devices.h"

#include "apis/SlaveTatsNG_Interface.h"

using namespace SKSE;

namespace DCURSES {
	namespace {
		std::atomic<bool> lewdMarksDetected{false};
		std::atomic<bool> resetLewdMarkPolling{true};
		// Serialize the Allure credit and mark lifecycle paths. Do not hold this
		// across SlaveTats calls or Papyrus notifications.
		std::recursive_mutex markStateMutex;

		int32_t& AllureCounter() {
			return Serialized::GetLewdMarkCounters()->allureCounter;
		}

		void InitializeAllureCounter(double rand, double multiplier) {
			AllureCounter() = static_cast<int32_t>(Settings::GetSingleton()->LMAllureSex * rand * multiplier);
			log::info("Allure counter initialized: {}", AllureCounter());
		}

		uint32_t MarkEffect(MARK mark) {
			switch (mark) {
			case MARK::TAT_ALLURE: return ALLURE_EFFECT;
			case MARK::TAT_HEAT: return HEAT_EFFECT;
			case MARK::TAT_BONDAGE: return BONDAGE_EFFECT;
			case MARK::TAT_NUDITY: return NUDITY_EFFECT;
			case MARK::TAT_HEALSLUT: return HEALSLUT_EFFECT;
			case MARK::TAT_PAINSLUT: return PAINSLUT_EFFECT;
			case MARK::TAT_BRANDING: return BRANDING_EFFECT;
			default: return 0;
			}
		}

		// Caller holds markStateMutex. Visual tattoo state is deliberately independent.
		MARK ClearMarkState() {
			auto counters = Serialized::GetLewdMarkCounters();
			const auto mark = static_cast<MARK>(counters->currentMark);
			counters->currentMark = 0;
			switch (mark) {
			case MARK::TAT_ALLURE: counters->allureCounter = INT32_MIN; break;
			case MARK::TAT_HEAT: counters->heatCounter = INT32_MIN; break;
			case MARK::TAT_BONDAGE: counters->bondageCounter = INT32_MIN; break;
			case MARK::TAT_NUDITY: counters->nudityCounter = INT32_MIN; break;
			case MARK::TAT_HEALSLUT: counters->healslutCounter = INT32_MIN; break;
			case MARK::TAT_PAINSLUT: counters->painslutCounter = INT32_MIN; break;
			default: break;
			}
			if (const auto effect = MarkEffect(mark)) {
				SetEffectVisible(effect, false);
			}
			return mark;
		}

		// Use indexed area/section lookups without changing the caller's template.
		// True means query failure, matching the SlaveTats API convention.
		bool QueryAvailableLewdMarks(int a_template, int matches, const char* pool) {
			using namespace jcontainers;
			const int targeted = JValue::addToPool(JMap::object(), pool);
			JMap::setStr(targeted, "section", JMap::getStr(a_template, "section"));
			const auto name = JMap::getStr(a_template, "name");
			if (name != "") {
				JMap::setStr(targeted, "name", name);
			}
			for (const char* area : { "Body", "Face", "Hands", "Feet" }) {
				JMap::setStr(targeted, "area", area);
				if (slavetats_ng::query_available_tattoos(targeted, matches)) {
					return true;
				}
				if (JArray::count(matches) > 0) {
					break;
				}
			}
			return false;
		}
	}

	void TatsOnGameLoad() {
		resetLewdMarkPolling.store(true);
	}

	std::string GetMarkAsString(MARK mark) {
		switch (mark) {
		case MARK::TAT_HEAT: return "HEAT";
		case MARK::TAT_ALLURE: return "ALLURE";
		case MARK::TAT_PAINSLUT: return "PAINSLUT";
		case MARK::TAT_BONDAGE: return "BONDAGE";
		case MARK::TAT_BRANDING: return "BRANDING";
		case MARK::TAT_HEALSLUT: return "HEALSLUT";
		case MARK::TAT_NUDITY: return "NUDITY";
		case MARK::TAT_NONE: return "NONE";
		}
		return "NONE";
	}
	int GetTattooCount(RE::Actor* actor) {
		static std::mutex poolMutex;
		const std::scoped_lock poolLock(poolMutex);
		if (!actor) return 0;
		if (!slavetats_ng::iface) return 0;
		if (!jcontainers::JCWrapper::GetSingleton()->IsInitialized()) return 0;

		using namespace jcontainers;

		int a_template = JValue::addToPool(JMap::object(), "DCURSES-GetTattooCount");
		int matches = JValue::addToPool(JArray::object(), "DCURSES-GetTattooCount");

		JArray::clear(matches);

		if (slavetats_ng::query_applied_tattoos(actor, a_template, matches)) {
			JValue::cleanPool("DCURSES-GetTattooCount");
			return -1;
		}

		const auto count = JArray::count(matches);
		JValue::cleanPool("DCURSES-GetTattooCount");
		return count;
	}
	bool CheckLewdMarksInstalled() {
		static std::mutex poolMutex;
		const std::scoped_lock poolLock(poolMutex);
		if (!slavetats_ng::iface) return false;
		if (!jcontainers::JCWrapper::GetSingleton()->IsInitialized()) return false;

		using namespace jcontainers;

		int a_template = JValue::addToPool(JMap::object(), "DCURSES-CheckLewdMarksInstalled");
		int matches = JValue::addToPool(JArray::object(), "DCURSES-CheckLewdMarksInstalled");

		JMap::setStr(a_template, "section", "LewdMarks");

		if (QueryAvailableLewdMarks(a_template, matches, "DCURSES-CheckLewdMarksInstalled")) {
			JValue::cleanPool("DCURSES-CheckLewdMarksInstalled");
			return false;
		}

		if (JArray::count(matches) == 0) {
			JValue::cleanPool("DCURSES-CheckLewdMarksInstalled");
			return false;
		}

		JValue::cleanPool("DCURSES-CheckLewdMarksInstalled");
		lewdMarksDetected.store(true);
		return true;
	}
	MARK GetLewdMark() {
		const std::scoped_lock lock(markStateMutex);
		return static_cast<MARK>(Serialized::GetLewdMarkCounters()->currentMark);
	}
	void CreditNudityDialogue() {
		auto& remaining = Serialized::GetLewdMarkCounters()->nudityCounter;
		if (remaining <= 0 || GetLewdMark() != MARK::TAT_NUDITY || IsModDisabled()) return;

		auto player = RE::PlayerCharacter::GetSingleton();
		if (!player || !getIsNude(player, true)) return;
		if (Settings::GetSingleton()->LMNuditySkipGagged && GetWornDeviceKeywords(player).contains("zad_DeviousGag")) return;

		--remaining;
	}
	int GetColorForMark(MARK mark) {
		auto settings = Settings::GetSingleton();

		switch (mark) {
		case MARK::TAT_NONE:
			return 0;
		case MARK::TAT_ALLURE:
			return settings->LMAllureColor;
		case MARK::TAT_HEAT:
			return settings->LMHeatColor;
		case MARK::TAT_BONDAGE:
			return settings->LMBondageColor;
		case MARK::TAT_NUDITY:
			return settings->LMNudityColor;
		case MARK::TAT_BRANDING:
			return settings->LMBrandingColor;
		case MARK::TAT_HEALSLUT:
			return settings->LMHealslutColor;
		case MARK::TAT_PAINSLUT:
			return settings->LMPainslutColor;
		}
		return 0;
	}
	void SetMarkToDefaultSettings(MARK mark, double multiplier) {
		const std::scoped_lock lock(markStateMutex);
		auto settings = Settings::GetSingleton();
		auto lewdMarkCounters = Serialized::GetLewdMarkCounters();

		double rand = Util::random(0.8, 1.2);
		log::trace("Rand: {}", rand);
		switch (mark) {
		case MARK::TAT_ALLURE:
			InitializeAllureCounter(rand, multiplier);
			SetEffectMagnitude(ALLURE_EFFECT, static_cast<float>(lewdMarkCounters->allureCounter));
			break;
		case MARK::TAT_HEAT:
			lewdMarkCounters->heatCounter = static_cast<int32_t>(settings->LMHeatContainerCount * rand * multiplier);
			SetEffectMagnitude(HEAT_EFFECT, static_cast<float>(lewdMarkCounters->heatCounter));
			break;
		case MARK::TAT_BONDAGE:
			lewdMarkCounters->bondageCounter = static_cast<int32_t>(settings->LMBondageDeviceCount * rand * multiplier);
			SetEffectMagnitude(BONDAGE_EFFECT, static_cast<float>(lewdMarkCounters->bondageCounter));
			break;
		case MARK::TAT_NUDITY:
			lewdMarkCounters->nudityCounter = static_cast<int32_t>(settings->LMNudityTalkTimes * rand * multiplier);
			SetEffectMagnitude(NUDITY_EFFECT, static_cast<float>(lewdMarkCounters->nudityCounter));
			break;
		case MARK::TAT_HEALSLUT:
			lewdMarkCounters->healslutCounter = static_cast<int32_t>(settings->LMHealslutHealing * rand * multiplier);
			SetEffectMagnitude(HEALSLUT_EFFECT, static_cast<float>(lewdMarkCounters->healslutCounter));
			break;
		case MARK::TAT_PAINSLUT:
			lewdMarkCounters->painslutCounter = static_cast<int32_t>(settings->LMPainslutCount * rand * multiplier);
			SetEffectMagnitude(PAINSLUT_EFFECT, static_cast<float>(lewdMarkCounters->painslutCounter));
			break;
		case MARK::TAT_BRANDING:
			SetEffectMagnitude(BRANDING_EFFECT, static_cast<float>(GetTattooCount(RE::PlayerCharacter::GetSingleton())));
			break;
		case MARK::TAT_NONE:
			break;
		}
	}
	bool _AddLewdMarkGlow(int index, int32_t color, int32_t glow) {
		static std::mutex poolMutex;
		const std::scoped_lock poolLock(poolMutex);
		auto actor = RE::PlayerCharacter::GetSingleton();

		using namespace jcontainers;
		std::string mark = fmt::format("{:03}", index);
		log::trace("adding tattoo glow {}", mark);
		int a_template = JValue::addToPool(JMap::object(), "DCURSES-_AddLewdMarkGlow");
		int matches = JValue::addToPool(JArray::object(), "DCURSES-_AddLewdMarkGlow");
		int tattoo = 0;

		JMap::setStr(a_template, "section", "LewdMarks-glow");
		JMap::setStr(a_template, "name", mark);

		if (QueryAvailableLewdMarks(a_template, matches, "DCURSES-_AddLewdMarkGlow")) {
			log::warn("JContainers error query_available_tattoos");
			JValue::cleanPool("DCURSES-_AddLewdMarkGlow");
			return false;
		}

		if (JArray::count(matches) == 0) {
			JValue::cleanPool("DCURSES-_AddLewdMarkGlow");
			log::warn("JContainers error count available");
			return false;
		}

		tattoo = JValue::addToPool(JArray::getObj(matches, 0), "DCURSES-_AddLewdMarkGlow");
		JMap::setInt(tattoo, "color", color);
		JMap::setInt(tattoo, "glow", glow);
		//JMap::setInt(tattoo, "locked", 1);
		JMap::setFlt(tattoo, "invertedAlpha", 0.0f);

		JArray::clear(matches);

		if (slavetats_ng::query_applied_tattoos(actor, a_template, matches)) {
			JValue::cleanPool("DCURSES-_AddLewdMarkGlow");
			log::warn("JContainers error query_applied_tattoos");
			return false;
		}

		if (JArray::count(matches) > 0) {
			JValue::cleanPool("DCURSES-_AddLewdMarkGlow");
			log::warn("JContainers error count");
			return false;
		}

		if (slavetats_ng::add_tattoo(actor, tattoo, -1, false, true)) {
			JValue::cleanPool("DCURSES-_AddLewdMarkGlow");
			log::warn("JContainers error add_tattoo");
			return false;
		}

		JValue::cleanPool("DCURSES-_AddLewdMarkGlow");
		return true;
	}
	bool _AddLewdMarkMain(int index, int32_t color, int32_t glow) {
		static std::mutex poolMutex;
		const std::scoped_lock poolLock(poolMutex);
		auto actor = RE::PlayerCharacter::GetSingleton();

		using namespace jcontainers;
		std::string mark = fmt::format("{:03}", index);
		log::trace("adding tattoo {}", mark);
		int a_template = JValue::addToPool(JMap::object(), "DCURSES-_AddLewdMarkMain");
		int matches = JValue::addToPool(JArray::object(), "DCURSES-_AddLewdMarkMain");
		int tattoo = 0;

		JMap::setStr(a_template, "section", "LewdMarks");
		JMap::setStr(a_template, "name", mark);

		if (QueryAvailableLewdMarks(a_template, matches, "DCURSES-_AddLewdMarkMain")) {
			JValue::cleanPool("DCURSES-_AddLewdMarkMain");
			log::warn("JContainers error query_available_tattoos");
			return false;
		}

		if (JArray::count(matches) == 0) {
			JValue::cleanPool("DCURSES-_AddLewdMarkMain");
			log::warn("JContainers error count available");
			return false;
		}

		tattoo = JValue::addToPool(JArray::getObj(matches, 0), "DCURSES-_AddLewdMarkMain");
		JMap::setInt(tattoo, "color", color);
		JMap::setInt(tattoo, "glow", glow);
		//JMap::setInt(tattoo, "locked", 1);
		JMap::setFlt(tattoo, "invertedAlpha", 0.0f);

		JArray::clear(matches);

		if (slavetats_ng::query_applied_tattoos(actor, a_template, matches)) {
			JValue::cleanPool("DCURSES-_AddLewdMarkMain");
			log::warn("JContainers error query_applied_tattoos");
			return false;
		}

		if (JArray::count(matches) > 0) {
			JValue::cleanPool("DCURSES-_AddLewdMarkMain");
			log::warn("JContainers error count");
			return false;
		}

		if (slavetats_ng::add_tattoo(actor, tattoo, -1, false, true)) {
			JValue::cleanPool("DCURSES-_AddLewdMarkMain");
			log::warn("JContainers error add_tattoo");
			return false;
		}

		if (slavetats_ng::synchronize_tattoos(actor, true)) {
			log::warn("JContainers error synchronize_tattoos");
			JValue::cleanPool("DCURSES-_AddLewdMarkMain");
			return false;
		}

		JValue::cleanPool("DCURSES-_AddLewdMarkMain");
		return true;
	}
	// A failed query is not an absent tattoo. Reconcile both main and glow
	// layers, including a partial removal left by a failed synchronization.
	std::optional<int32_t> GetLewdMarkApplied(const char* section) {
		static std::mutex poolMutex;
		const std::scoped_lock poolLock(poolMutex);
		if (!slavetats_ng::iface) return std::nullopt;
		if (!jcontainers::JCWrapper::GetSingleton()->IsInitialized()) return std::nullopt;

		auto actor = RE::PlayerCharacter::GetSingleton();
		if (!actor) return std::nullopt;
		using namespace jcontainers;

		int a_template = JValue::addToPool(JMap::object(), "DCURSES-GetLewdMarkApplied");
		int matches = JValue::addToPool(JArray::object(), "DCURSES-GetLewdMarkApplied");
		JMap::setStr(a_template, "section", section);
		JArray::clear(matches);

		if (slavetats_ng::query_applied_tattoos(actor, a_template, matches)) {
			JValue::cleanPool("DCURSES-GetLewdMarkApplied");
			return std::nullopt;
		}
		if (JArray::count(matches) > 0) {
			const std::string name = JMap::getStr(JArray::getObj(matches, 0), "name").c_str();
			JValue::cleanPool("DCURSES-GetLewdMarkApplied");
			try {
				return std::stoi(name);
			}
			catch (const std::exception&) {
				log::warn("Invalid mark tattoo name '{}' in {}", name, section);
				return std::nullopt;
			}
		}
		JValue::cleanPool("DCURSES-GetLewdMarkApplied");
		return 0;
	}

	bool RemoveMarkTattooLayer(const char* section, int32_t index) {
		if (index <= 0) return true;
		if (!slavetats_ng::iface || !jcontainers::JCWrapper::GetSingleton()->IsInitialized()) return false;
		auto actor = RE::PlayerCharacter::GetSingleton();
		if (!actor) return false;
		return !slavetats_ng::simple_remove_tattoo(actor, section, fmt::format("{:03}", index), true);
	}

	void FinishMarkRemoval(MARK mark) {
		if (mark == MARK::TAT_NONE || GetLewdMark() == mark) return;
		// The mark's own perk, unlike its visual tattoo layers, can be removed
		// without SlaveTats/JContainers.
		if (mark == MARK::TAT_HEALSLUT && GetLewdMark() != MARK::TAT_HEALSLUT) {
			auto player = RE::PlayerCharacter::GetSingleton();
			auto perk = StaticDataHolder::GetSingleton()->LookupForm<RE::BGSPerk>(HEALSLUT_PERK, "Devious Curses.esp");
			if (player && perk && player->HasPerk(perk)) {
				player->RemovePerk(perk);
			}
		}
		// Do not make removal of gameplay state depend on either tattoo layer.
		const auto index = static_cast<int32_t>(mark);
		const bool mainRemoved = RemoveMarkTattooLayer("LewdMarks", index);
		const bool glowRemoved = RemoveMarkTattooLayer("LewdMarks-glow", index);
		if (!mainRemoved || !glowRemoved) {
			log::warn("Mark {} gameplay state cleared; visual removal pending (main {}, glow {})", GetMarkAsString(mark), mainRemoved, glowRemoved);
		}
		resetLewdMarkPolling.store(true);
	}

	bool AddLewdMark(MARK mark, double allureMultiplier) {
		if (!slavetats_ng::iface) return false;
		if (!jcontainers::JCWrapper::GetSingleton()->IsInitialized()) return false;
		if (!CheckLewdMarksInstalled()) return false;

		int index = static_cast<int32_t>(mark);

		auto base_color = GetColorForMark(mark);
		auto glowColor = Util::ColorScale(base_color, 0.9);

		if (_AddLewdMarkGlow(index, glowColor, glowColor) && _AddLewdMarkMain(index, base_color, glowColor)) {
			const std::scoped_lock lock(markStateMutex);
			// Publish an Allure mark with its counter already initialized, so an
			// immediately arriving completion cannot be lost to a later reset.
			if (mark == MARK::TAT_ALLURE) {
				InitializeAllureCounter(Util::random(0.8, 1.2), allureMultiplier);
				SetEffectMagnitude(ALLURE_EFFECT, static_cast<float>(AllureCounter()));
			}
			Serialized::GetLewdMarkCounters()->currentMark = index;
			return true;
		}
		return false;

	}
	void RemoveLewdMark() {
		MARK oldMark;
		{
			const std::scoped_lock lock(markStateMutex);
			oldMark = ClearMarkState();
		}
		FinishMarkRemoval(oldMark);
	}

	// The override is existing debug behavior, but the Allure counter may now
	// also receive a completion callback while the mod is suspended.
	void SetAllureCounterOverride(int32_t remaining) {
		const std::scoped_lock lock(markStateMutex);
		AllureCounter() = remaining;
		SetEffectMagnitude(ALLURE_EFFECT, static_cast<float>(remaining));
		log::info("Allure counter overridden: {}", remaining);
	}
	void RemoveAllTattoos(RE::Actor* actor) {
		static std::mutex poolMutex;
		const std::scoped_lock poolLock(poolMutex);
		if (!actor) return;
		if (!slavetats_ng::iface) return;
		if (!jcontainers::JCWrapper::GetSingleton()->IsInitialized()) return;

		using namespace jcontainers;
		int a_template = JValue::addToPool(JMap::object(), "DCURSES-RemoveAllTattoos");
		slavetats_ng::remove_tattoos(actor, a_template);
		slavetats_ng::synchronize_tattoos(actor, true);
		JValue::cleanPool("DCURSES-RemoveAllTattoos");
		if (actor == RE::PlayerCharacter::GetSingleton()) {
			RemoveLewdMark();
		}
	}

	RE::TESSpellCastEvent healslutSpellBuffer;

	void TatsOnMagicHitEvent(const RE::TESMagicEffectApplyEvent* magicEvent) {
		auto player = RE::PlayerCharacter::GetSingleton();

		//Healslut
		auto mark = GetLewdMark();
		if (mark == MARK::TAT_HEALSLUT && magicEvent->caster && magicEvent->target) {
			auto effect = RE::TESForm::LookupByID(magicEvent->magicEffect)->As<RE::EffectSetting>();
			auto caster = magicEvent->caster->As<RE::Actor>();
			auto target = magicEvent->target->As<RE::Actor>();

			if (effect && caster && target && caster == player && target->IsPlayerTeammate() && effect->data.associatedSkill == RE::ActorValue::kRestoration && !effect->IsDetrimental() && (effect->data.primaryAV == RE::ActorValue::kHealth || effect->data.secondaryAV == RE::ActorValue::kHealth)) {
				Util::ExecuteWithDelay(100ms, [player, effect, target] {
					auto scriptManager = ScriptingManager();
					auto spellEvent = healslutSpellBuffer;
					auto actor = spellEvent.object->As<RE::Actor>();
					auto spell = RE::TESForm::LookupByID(spellEvent.spell)->As<RE::SpellItem>();
					if (actor && spell && actor == player) {
						for (auto spellEffect : spell->effects) {
							if (spellEffect && spellEffect->baseEffect == effect) {
								float mag = spellEffect->GetMagnitude() * (effect->data.castingType == RE::MagicSystem::CastingType::kConcentration ? 0.5f : 1.0f);
								if (Serialized::GetLewdMarkCounters()->healslutCounter > 0) {
									Serialized::GetLewdMarkCounters()->healslutCounter -= static_cast<int32_t>(ceilf(mag));
								}
								SetEffectMagnitude(HEALSLUT_EFFECT, static_cast<float>(Serialized::GetLewdMarkCounters()->healslutCounter));
								auto targetAV = target->AsActorValueOwner();
								auto targetHealth = targetAV->GetActorValue(RE::ActorValue::kHealth);
								auto targetMaxHealth = targetAV->GetBaseActorValue(RE::ActorValue::kHealth);

								scriptManager.ModifyArousal(target, mag / 4.0f);
								if (Settings::GetSingleton()->LMHealslutArousal <= 100) {
									scriptManager.WithArousal(target, [targetHealth, targetMaxHealth, target, mag](float arousal) {
										auto scriptManager = ScriptingManager();
										auto settings = Settings::GetSingleton();
										if (settings->sexEnabled && (targetHealth + 1) >= targetMaxHealth && arousal > settings->LMHealslutArousal && SexActorFilter(target, false) && !RE::PlayerCharacter::GetSingleton()->IsInCombat()) {
											scriptManager.StartSex(target, false);
										}
									});
								}
								break;
							}
						}
					}
					});
			}
		}
	}
	void TatsOnPlayerHit(const RE::TESHitEvent* hitEvent) {
		auto mark = GetLewdMark();
		if (mark == MARK::TAT_PAINSLUT) {
			auto player = RE::PlayerCharacter::GetSingleton();
			auto settings = Settings::GetSingleton();
			auto source = RE::TESForm::LookupByID(hitEvent->source);
			auto aggressor = hitEvent->cause.get()->As<RE::Actor>();
			if (aggressor && source) {

				float arousalMod = static_cast<float>(settings->LMPainslutMod);
				auto chance = settings->LMPainslutSexChance;

				if (source->As<RE::SpellItem>() || source->As<RE::Explosion>()) {
					arousalMod *= 0.25f;
					chance *= 0.2f;
				}
				else if (hitEvent->flags.all(RE::TESHitEvent::Flag::kPowerAttack)) {
					arousalMod *= 1.5f;
					chance *= 1.25f;
				}

				auto scriptManager = ScriptingManager();

				scriptManager.ModifyArousal(player, arousalMod);

				scriptManager.WithArousal(player, [player, chance, aggressor](float arousal) {
					auto settings = Settings::GetSingleton();
					auto scriptManager = ScriptingManager();
					log::trace("chance: {}", chance);
					if (SexActorFilter(aggressor, true) && arousal > settings->LMPainslutArousal && Util::random<float>() < chance) {
						//log::info("Attempting to start sex with {}", aggressor->GetName());
						auto PlayerAllyFaction = StaticDataHolder::GetSingleton()->LookupForm<RE::TESFaction>(0x5A1A4, "Skyrim.esm");

						PlayerMessage(Translator(Translation::MarkPainslutSex, aggressor->GetName()));

						Util::StopPlayerCombat();

						aggressor->AddToFaction(PlayerAllyFaction, 1);
						Serialized::GetLewdMarkCounters()->painslutSexTarget = aggressor->formID;

						scriptManager.StartSex(aggressor, true);
					}
					});
			}
		}
	}
	void TatsOnSpellCast(const RE::TESSpellCastEvent* spellEvent) {
		auto player = RE::PlayerCharacter::GetSingleton();
		auto mark = GetLewdMark();
		auto actor = spellEvent->object->As<RE::Actor>();
		auto spell = RE::TESForm::LookupByID(spellEvent->spell)->As<RE::SpellItem>();
		if (mark == MARK::TAT_HEALSLUT && actor && spell && actor == player) {
			log::trace("Pushing spell to buffer");
			healslutSpellBuffer = *spellEvent;
		}
	}
	// Passive credit only; the scene callback does not change any actors,
	// equipment, or visuals. The existing update loop handles display/removal.
	void CreditAllureCompletion() {
		const std::scoped_lock lock(markStateMutex);
		if (GetLewdMark() != MARK::TAT_ALLURE) return;
		if (AllureCounter() == INT32_MIN) {
			InitializeAllureCounter(Util::random(0.8, 1.2), 1.0);
		}
		if (AllureCounter() > 0) {
			const auto previous = AllureCounter();
			--AllureCounter();
			log::info("Allure counter: {} -> {}", previous, AllureCounter());
		}
	}

	bool TatsUpdateAllureProgress() {
		MARK completed = MARK::TAT_NONE;
		{
			const std::scoped_lock lock(markStateMutex);
			if (GetLewdMark() != MARK::TAT_ALLURE) return false;
			if (AllureCounter() == INT32_MIN) {
				InitializeAllureCounter(Util::random(0.8, 1.2), 1.0);
			}
			if (AllureCounter() <= 0) {
				completed = ClearMarkState();
			}
			else {
				SetEffectVisible(ALLURE_EFFECT);
				SetEffectMagnitude(ALLURE_EFFECT, static_cast<float>(AllureCounter()));
			}
		}
		if (completed != MARK::TAT_NONE) {
			log::info("Allure counter completed");
			FinishMarkRemoval(completed);
			PlayerMessage(Translator(Translation::MarkAllureRemove), Settings::GetSingleton()->surpriseMode);
			return true;
		}
		return false;
	}

	void TatsOnSexEnd(RE::Actor* actor) {
		auto mark = GetLewdMark();
		if (mark == MARK::TAT_HEALSLUT && actor->IsPlayerTeammate() && !actor->IsCommandedActor()) {
			log::trace("Casting healslut reward spell");
			auto player = RE::PlayerCharacter::GetSingleton();
			RE::SpellItem* restoration = StaticDataHolder::GetSingleton()->LookupForm<RE::SpellItem>(HEALSLUT_RESTORATION_SPELL, "Devious Curses.esp");
			for (auto* effect : restoration->effects) {
				if (effect) {
					effect->effectItem.duration = Settings::GetSingleton()->LMHealslutDuration;
				}
			}
			RE::MagicCaster* caster = player->GetMagicCaster(RE::MagicSystem::CastingSource::kOther);
			caster->CastSpellImmediate(restoration, false, player, 1.0f, false, 0.0f, nullptr);
		}
		if (Serialized::GetLewdMarkCounters()->painslutSexTarget == actor->formID) {
			auto PlayerAllyFaction = StaticDataHolder::GetSingleton()->LookupForm<RE::TESFaction>(0x5A1A4, "Skyrim.esm");
			actor->RemoveFromFaction(PlayerAllyFaction);
			Serialized::GetLewdMarkCounters()->painslutSexTarget = 0;
		}
	}

	void TatsUpdate() {
		auto mark = GetLewdMark();
		auto index = static_cast<int32_t>(mark);
		// Only reconcile the visual tattoo periodically; gameplay effects still update every tick.
		static int detectionAttempts = 0;
		using PollClock = std::chrono::steady_clock;
		static auto nextDetection = PollClock::time_point::min();
		static auto nextReconciliation = PollClock::time_point::min();
		static MARK lastCheckedMark = MARK::TAT_NONE;
		static bool verifyCorrection = false;
		if (resetLewdMarkPolling.exchange(false)) {
			detectionAttempts = 0;
			verifyCorrection = false;
			nextDetection = PollClock::time_point::min();
			nextReconciliation = PollClock::time_point::min();
		}

		if (!lewdMarksDetected.load() && slavetats_ng::iface &&
			jcontainers::JCWrapper::GetSingleton()->IsInitialized() && detectionAttempts < 2) {
			if (PollClock::now() >= nextDetection) {
				++detectionAttempts;
				if (CheckLewdMarksInstalled()) {
					nextReconciliation = PollClock::time_point::min();
					log::info("Lewd Marks detected; enabling periodic visual reconciliation.");
				}
				else {
					nextDetection = PollClock::now() + std::chrono::seconds(10);
					if (detectionAttempts == 2)
						log::info("Lewd Marks not detected; periodic detection suspended until next game load.");
				}
			}
		}

		if (lewdMarksDetected.load() && slavetats_ng::iface &&
			jcontainers::JCWrapper::GetSingleton()->IsInitialized() &&
			(mark != lastCheckedMark || verifyCorrection || PollClock::now() >= nextReconciliation)) {
			const bool isVerification = verifyCorrection && mark == lastCheckedMark;
			verifyCorrection = false;
			lastCheckedMark = mark;
			nextReconciliation = PollClock::now() + std::chrono::seconds(15);
			const auto applied = GetLewdMarkApplied("LewdMarks");
			const auto glow = GetLewdMarkApplied("LewdMarks-glow");
			if (!applied || !glow) {
				log::trace("Unable to query mark visuals; will retry");
			}
			else if (*applied != index || *glow != index) {
				// Check current state again before correcting either layer.
				if (GetLewdMark() == mark) {
					verifyCorrection = !isVerification;
					log::trace("Resolving mark discrepancy, expected {}, main {}, glow {}", index, *applied, *glow);
					const auto color = GetColorForMark(mark);
					const auto glowColor = Util::ColorScale(color, 0.9);
					bool addedGlow = false;
					bool addedMain = false;
					// Preserve the original glow-before-main order. The main helper
					// synchronizes both; a glow-only retry needs its own sync.
					if (*glow != index && RemoveMarkTattooLayer("LewdMarks-glow", *glow) && index > 0) {
						addedGlow = _AddLewdMarkGlow(index, glowColor, glowColor);
					}
					if (*applied != index && RemoveMarkTattooLayer("LewdMarks", *applied) && index > 0) {
						addedMain = _AddLewdMarkMain(index, color, glowColor);
					}
					if (addedGlow && !addedMain) {
						if (slavetats_ng::synchronize_tattoos(RE::PlayerCharacter::GetSingleton(), true)) {
							log::warn("Unable to synchronize recovered mark glow");
						}
					}
				}
			}
		}

		SetEffectVisible(ALLURE_EFFECT, false);
		SetEffectVisible(HEAT_EFFECT, false);
		SetEffectVisible(NUDITY_EFFECT, false);
		SetEffectVisible(BONDAGE_EFFECT, false);
		SetEffectVisible(BRANDING_EFFECT, false);
		SetEffectVisible(HEALSLUT_EFFECT, false);
		SetEffectVisible(PAINSLUT_EFFECT, false);

		switch (mark) {
		case MARK::TAT_NONE:
			break;
		case MARK::TAT_ALLURE:
			SetEffectVisible(ALLURE_EFFECT);
			break;
		case MARK::TAT_HEAT:
			SetEffectVisible(HEAT_EFFECT);
			break;
		case MARK::TAT_NUDITY:
			SetEffectVisible(NUDITY_EFFECT);
			break;
		case MARK::TAT_BONDAGE:
			SetEffectVisible(BONDAGE_EFFECT);
			break;
		case MARK::TAT_BRANDING:
			SetEffectVisible(BRANDING_EFFECT);
			break;
		case MARK::TAT_HEALSLUT:
			SetEffectVisible(HEALSLUT_EFFECT);
			break;
		case MARK::TAT_PAINSLUT:
			SetEffectVisible(PAINSLUT_EFFECT);
			break;
		}

		auto player = RE::PlayerCharacter::GetSingleton();
		auto scriptManager = ScriptingManager();
		auto settings = Settings::GetSingleton();
		auto lewdMarkCounters = Serialized::GetLewdMarkCounters();

		RE::BGSPerk* healslut_perk = StaticDataHolder::GetSingleton()->LookupForm<RE::BGSPerk>(HEALSLUT_PERK, "Devious Curses.esp");
		if (mark == MARK::TAT_HEALSLUT && !player->HasPerk(healslut_perk)) {
			player->AddPerk(healslut_perk);
		}
		else if (mark != MARK::TAT_HEALSLUT && player->HasPerk(healslut_perk)) {
			player->RemovePerk(healslut_perk);
		}

		else {
			switch (mark) {
			case (MARK::TAT_NONE): {
				return;
			}
			case (MARK::TAT_ALLURE): {
				if (TatsUpdateAllureProgress() || GetLewdMark() != MARK::TAT_ALLURE) {
					return;
				}
				break;
			}
			case (MARK::TAT_BONDAGE): {
				if (lewdMarkCounters->bondageCounter == INT32_MIN) {
					SetMarkToDefaultSettings(MARK::TAT_BONDAGE);
				}

				if (lewdMarkCounters->bondageCounter <= 0) {
					lewdMarkCounters->bondageCounter = INT32_MIN;
					RemoveLewdMark();
					PlayerMessage(Translator(Translation::MarkBondageRemove), Settings::GetSingleton()->surpriseMode);
					return;
				}

				SetEffectMagnitude(BONDAGE_EFFECT, static_cast<float>(lewdMarkCounters->bondageCounter));

				break;
			}
			case (MARK::TAT_HEALSLUT): {
				if (lewdMarkCounters->healslutCounter == INT32_MIN) {
					SetMarkToDefaultSettings(MARK::TAT_HEALSLUT);
				}

				if (lewdMarkCounters->healslutCounter <= 0) {
					lewdMarkCounters->healslutCounter = INT32_MIN;
					RemoveLewdMark();
					PlayerMessage(Translator(Translation::MarkHealslutRemove), Settings::GetSingleton()->surpriseMode);
					return;
				}

				SetEffectMagnitude(HEALSLUT_EFFECT, static_cast<float>(lewdMarkCounters->healslutCounter));

				break;
			}
			case (MARK::TAT_HEAT): {
				if (lewdMarkCounters->heatCounter == INT32_MIN) {
					SetMarkToDefaultSettings(MARK::TAT_HEAT);
				}

				if (lewdMarkCounters->heatCounter <= 0) {
					lewdMarkCounters->heatCounter = INT32_MIN;
					RemoveLewdMark();
					PlayerMessage(Translator(Translation::MarkHeatRemove), Settings::GetSingleton()->surpriseMode);
					return;
				}

				SetEffectMagnitude(HEAT_EFFECT, static_cast<float>(lewdMarkCounters->heatCounter));

				break;
			}
			case (MARK::TAT_NUDITY): {
				if (lewdMarkCounters->nudityCounter == INT32_MIN) {
					SetMarkToDefaultSettings(MARK::TAT_NUDITY);
				}

				if (lewdMarkCounters->nudityCounter <= 0) {
					lewdMarkCounters->nudityCounter = INT32_MIN;
					RemoveLewdMark();
					PlayerMessage(Translator(Translation::MarkNudityRemove), Settings::GetSingleton()->surpriseMode);
					return;
				}

				SetEffectMagnitude(NUDITY_EFFECT, static_cast<float>(lewdMarkCounters->nudityCounter));

				break;
			}
			case (MARK::TAT_PAINSLUT): {
				if (lewdMarkCounters->painslutCounter == INT32_MIN) {
					SetMarkToDefaultSettings(MARK::TAT_PAINSLUT);
				}

				if (lewdMarkCounters->painslutCounter <= 0) {
					lewdMarkCounters->painslutCounter = INT32_MIN;
					RemoveLewdMark();
					PlayerMessage(Translator(Translation::MarkPainslutRemove), Settings::GetSingleton()->surpriseMode);
					return;
				}

				SetEffectMagnitude(PAINSLUT_EFFECT, static_cast<float>(lewdMarkCounters->painslutCounter));

				break;
			}
			case (MARK::TAT_BRANDING): {
				auto playerTattooCount = GetTattooCount(player);
				if (playerTattooCount >= settings->LMBrandingTotal) {
					RemoveLewdMark();
					PlayerMessage(Translator(Translation::MarkBrandingRemove), Settings::GetSingleton()->surpriseMode);
					return;
				}

				SetEffectMagnitude(BRANDING_EFFECT, static_cast<float>(playerTattooCount));

				break;
			}
			}
		}


		if (Serialized::GetCounters()->clock_GlobalTicker % 15 == 0) {
			log::trace("events marks update");
			switch (mark) {
			case MARK::TAT_HEAT: {
				scriptManager.ModifyArousal(player, settings->LMHeatMod / 4.0f);
				break;
			}
			case MARK::TAT_ALLURE: {
				auto playerPosition = RE::PlayerCharacter::GetSingleton()->GetPosition();

				if (const auto processLists = RE::ProcessLists::GetSingleton(); processLists) {
					RE::BSSimpleList<RE::ActorHandle>* arr = &(processLists->aliveActorList);
					if (arr) {
						for (auto const& actorHandle : *arr) {
							auto actorPtr = actorHandle.get();
							if (auto actor = actorPtr.get(); actor && actor->Is3DLoaded() && !actor->IsDead() && actor->GetPosition().GetDistance(playerPosition) <= settings->sexSearchRadius) {
								scriptManager.ModifyArousal(actor, settings->LMAllureMod / 4.0f);
							}
						}
					}
				}
				break;
			}
								 /*case MARK::TAT_BONDAGE: {
								 if (Util::random() < settings->LMBondageChance) {
								 log::trace("Attempting bondage event");
								 std::vector<RE::TESObjectARMO*> equipable;

								 auto inventory = player->GetInventory();
								 auto keywords = GetKeywordsCantEquip(player);
								 for (auto const& [k, v] : inventory) {
								 RE::TESObjectARMO* armor = k->As<RE::TESObjectARMO>();
								 if (armor && armor->HasKeywordString("zad_InventoryDevice") && DeviceHasGenericKey(armor) && v.second.get() && !v.second.get()->IsWorn()) {
								 auto render = DeviousDevicesAPI::g_API->GetDeviceRender(armor);
								 if (render) {
								 bool canEquip = true;
								 for (auto const& key : render->GetKeywords()) {
								 if (Util::vectorContains<std::string>(keywords, Util::GetFormEditorId(key))) {
								 canEquip = false;
								 }
								 }
								 if (canEquip) {
								 equipable.push_back(armor);
								 }
								 }
								 }
								 }
								 log::trace("Total devices found for event: {}", equipable.size());
								 if (equipable.size() == 0) {
								 log::trace("Bondage mark found no items in inventory");
								 break;
								 }
								 auto device = equipable[Util::random(equipable.size())];
								 log::trace("Equipping device: {}", device->GetName());
								 if (lewdMarkCounters->bondageCounter > 0) {
								 lewdMarkCounters->bondageCounter -= 1;
								 }
								 scriptManager.LockDevice(player, device);
								 //PlayerMessage(fmt::format("Your mark pulses with light as your {} appears on your body!", device->GetName()));
								 PlayerMessage(Translator(Translation::MarkBondageDevice, device->GetName()), Settings::GetSingleton()->surpriseMode);
								 }
								 break;
								 }*/
			case MARK::TAT_BRANDING: {
				int tattoo_count = GetTattooCount(player);
				float mag = GetEffectMagnitude(BRANDING_EFFECT);
				if (settings->LMBrandingPunish && mag > tattoo_count) {
					RE::TESForm* gold = RE::TESForm::LookupByID(std::stoi("0f", 0, 16));
					int goldCount = GetItemCount(player, gold);
					int toRemove = static_cast<int>(goldCount * Util::random(0.2, 0.4));
					player->RemoveItem(skyrim_cast<RE::TESBoundObject*>(gold), toRemove, RE::ITEM_REMOVE_REASON::kRemove, nullptr, nullptr);
					//PlayerMessage(fmt::format("You loose {} gold as punishment for loosing tattoos!", toRemove));
					PlayerMessage(Translator(Translation::MarkBrandingPunish, toRemove));
					SetEffectMagnitude(BRANDING_EFFECT, static_cast<float>(GetTattooCount(player)));
				}

				if (Util::random() < settings->LMBrandingChance && CheckRapeTattoos()) {
					DoTattooEvent(player, "", 1, true);
					PlayerMessage(Translator(Translation::MarkBrandingTattoo), Settings::GetSingleton()->surpriseMode);
				}
				else {
					Util::ExecuteWithDelay(750ms, [player] {SetEffectMagnitude(BRANDING_EFFECT, static_cast<float>(GetTattooCount(player))); });
				}
				break;
			}
			default: break;
			}
		}
		if (mark == MARK::TAT_NUDITY) {
			typedef RE::BIPED_MODEL::BipedObjectSlot BOS;

			if (settings->LMNudityChestOnly) {
				std::vector<RE::TESForm*> removes;

				RE::TESObjectARMO* equipped = player->GetWornArmor(BOS::kBody);
				if (equipped != nullptr && !equipped->HasKeywordString("SexLabNoStrip")) {
					//UnequipItem(player, equipped);
					removes.push_back(equipped);
				}
				if (!settings->LMNudityAditionalForms.empty()) {
					auto forms = Util::split(settings->LMNudityAditionalForms, ",");
					for (auto s : forms) {
						int form = -1;
						try {
							form = stoi(s);
						}
						catch (...) {
							log::warn("Bad string in LMNudityAditionalForms: {}", s);
							continue;
						}

						if (form < 30 || form > 61) {
							log::warn("Bad string in LMNudityAditionalForms, Form must be in range 30 - 61: {}", form);
							continue;
						}

						equipped = player->GetWornArmor(static_cast<BOS>(1 << (form - 30)));
						if (equipped != nullptr && !equipped->HasKeywordString("SexLabNoStrip")) {
							//UnequipItem(player, equipped);
							removes.push_back(equipped);
						}

					}
				}
				if (removes.size() > 0) {
					log::trace("Lewd Mark removed {} items", removes.size());
					PlayerMessage(Translator(Translation::MarkNudityEnforce), Settings::GetSingleton()->surpriseMode);
					for (auto item : removes) {
						scriptManager.UnequipItem(player, item);
					}
				}
			}
			else {
				if (UndressActor(player, false)) {
					PlayerMessage(Translator(Translation::MarkNudityEnforce), Settings::GetSingleton()->surpriseMode);
				}
			}
		}
	}
}