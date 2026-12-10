#pragma once

#include <functional>
#include <string_view>

namespace DCURSES {
    void GenerateRandomDevices(RE::TESObjectREFR* activatedObject);

    bool DoStandardEvent(RE::Actor* actor, bool isBoss, std::string contName, std::string theme = "", int countOverride = -1, int minDevices = 1, std::vector<std::string> skipKeywords = {});

    bool DoSimpleSlaveryEvent(std::string contName);

    bool DoTattooEvent(RE::Actor* actor, std::string containerName, int num_tattoos = -1, bool skipMax = false);

    bool DoContraptionEvent(std::string containerName, RE::Actor* target = nullptr, std::string theme = "");

    bool DoLewdMarkEvent(std::string containerName, double multiplier = 1.0);

    void DoWickedEvent(std::string containerName);

    bool DoAbadonEvent(std::string containerName);

    enum class AbadonEventType : uint32_t {
        Warrior = 1,
        Scout = 2,
        Witch = 3
    };

    bool DoAbadonSetEvent(std::string containerName, RE::Actor* actor, AbadonEventType type);

    std::vector<RE::Actor*> GetFollowersForEvent();

    bool DoEvent(bool isBoss, std::string contName);

    void PlayWardEffect();

    struct ContainerData {
        bool isDeadActor = false;
        bool isPickpocket = false;
        bool isTalking = false;
        bool isBoss = false;
        bool isLeveled = false; // also isContainer
        bool isDoor = false;
        bool isLocked = false;
        bool isDragon = false;
        bool isMage = false;
        bool isMine = false; // ore vein
        bool isHarvest = false; // flora, or a tree with a produce item
        int lockLevel = 0;
        int goldValue = 0;
    };

    ContainerData GetContainerData(RE::TESObjectREFR* activatedObject);

    void PopulateContainer(RE::TESObjectREFR* activatedObject, ContainerData data);

    void CalculateEventChance(RE::TESObjectREFR* activatedObject);

    // Holds one event until the container, loot, barter or inventory menu is closed. Returns false if one is already waiting.
    bool HasPendingMenuEvent();

    // Holds one ore event until the player has finished mining. Returns false if one is already waiting.
    bool QueueEventUntilMiningEnds(std::function<void()> action);

    bool HasPendingMiningEvent();

    bool QueueEventUntilMenuClosed(std::function<void()> action);

    void OnMenuClosedForPendingEvent(std::string_view menuName);

    void ClearPendingMenuEvent();

    bool IsOreVein(RE::TESObjectREFR* object);


    void EventsCheckModIntergations();
}