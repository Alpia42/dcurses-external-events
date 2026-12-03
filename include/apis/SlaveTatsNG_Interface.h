#pragma once

#include "RE/Skyrim.h"
#include <cstdint>
#include <optional>

namespace SlaveTatsNG
{

	// Some SlaveTats functions return an error code, so "true" means error in these cases, and not _that_ the function was successful !!!
	typedef bool fail_t;

	enum MessageType
	{
		None,
		Interface,
	};

	struct Addresses
	{
		enum
		{
			// This header is for interface version one
			version = 1,
		};

		uint32_t current_version;

		static const Addresses* from_void(void* iface)
		{
			return ((Addresses*)iface)->current_version == version ? (Addresses*)iface : nullptr;
		}

		// public api
		fail_t(*simple_add_tattoo)(RE::Actor* target, RE::BSFixedString section, RE::BSFixedString name, int color, bool last, bool silent, float alpha);
		fail_t(*simple_remove_tattoo)(RE::Actor* target, RE::BSFixedString section, RE::BSFixedString name, bool last, bool silent);
		fail_t(*synchronize_tattoos)(RE::Actor* target, bool silent);
		void (*log_tattoo)(RE::BSFixedString message, int tattoo);

		// implementation, use at your own risk
		bool (*tattoo_matches)(int a_template, int tattoo, bool include_configurable);
		void (*_append)(int dest, int val);
		void (*_extend_matching)(int dest, int src, int a_template, int applied, RE::BSFixedString domain);
		fail_t(*query_available_tattoos)(int a_template, int matches, int applied, RE::BSFixedString domain);
		fail_t(*query_applied_tattoos)(RE::Actor* target, int a_template, int matches, RE::BSFixedString except_area, int except_slot);
		fail_t(*query_applied_tattoos_with_attribute)(RE::Actor* target, RE::BSFixedString attrib, int matches, RE::BSFixedString except_area, int except_slot);
		bool (*has_applied_tattoos_with_attribute)(RE::Actor* target, RE::BSFixedString attrib, RE::BSFixedString except_area, int except_slot);
		fail_t(*remove_tattoos)(RE::Actor* target, int a_template, bool ignore_lock, bool silent);
		fail_t(*remove_tattoo_from_slot)(RE::Actor* target, RE::BSFixedString area, int slot, bool ignore_lock, bool silent);
		int (*get_applied_tattoo_in_slot)(RE::Actor* target, RE::BSFixedString area, int slot);
		fail_t(*get_applied_tattoos_by_area)(RE::Actor* target, int on_body, int on_face, int on_hands, int on_feet);
		fail_t(*external_slots)(RE::Actor* target, RE::BSFixedString area, int matches);
		fail_t(*add_tattoo)(RE::Actor* target, int tattoo, int slot, bool ignore_lock, bool silent);
		int (*add_and_get_tattoo)(RE::Actor* target, int tattoo, int slot, bool ignore_lock, bool silent, bool try_upgrade);
		RE::TESForm* (*get_form)(int tattoo, RE::BSFixedString plugin_field, RE::BSFixedString formid_field, RE::TESForm* a_default);
		void (*_log_jcontainer)(int jc, RE::BSFixedString indent);
	};

	/**
	* Default arguments for the functions above (this is not part of the type of function pointers)
	**/
	class Wrapper
	{
	public:
		const Addresses* iface;

		inline Wrapper(const Addresses* a_iface) :
			iface(a_iface) {}

		bool simple_add_tattoo(RE::Actor* target, RE::BSFixedString section, RE::BSFixedString name, int color = 0, bool last = true, bool silent = false, float alpha = 1.0)
		{
			return iface->simple_add_tattoo(target, section, name, color, last, silent, alpha);
		}
		bool simple_remove_tattoo(RE::Actor* target, RE::BSFixedString section, RE::BSFixedString name, bool last = true, bool silent = false)
		{
			return iface->simple_remove_tattoo(target, section, name, last, silent);
		}
		bool synchronize_tattoos(RE::Actor* target, bool silent = false)
		{
			return iface->synchronize_tattoos(target, silent);
		}
		void log_tattoo(RE::BSFixedString message, int tattoo)
		{
			return iface->log_tattoo(message, tattoo);
		}
		bool tattoo_matches(int a_template, int tattoo, bool include_configurable = false)
		{
			return iface->tattoo_matches(a_template, tattoo, include_configurable);
		}
		void _append(int dest, int val)
		{
			iface->_append(dest, val);
		}
		void _extend_matching(int dest, int src, int a_template, int applied = 0, RE::BSFixedString domain = "default")
		{
			iface->_extend_matching(dest, src, a_template, applied, domain);
		}
		bool query_available_tattoos(int a_template, int matches, int applied = 0, RE::BSFixedString domain = "default")
		{
			return iface->query_available_tattoos(a_template, matches, applied, domain);
		}
		bool query_applied_tattoos(RE::Actor* target, int a_template, int matches, RE::BSFixedString except_area = "", int except_slot = -1)
		{
			return iface->query_applied_tattoos(target, a_template, matches, except_area, except_slot);
		}
		bool query_applied_tattoos_with_attribute(RE::Actor* target, RE::BSFixedString attrib, int matches, RE::BSFixedString except_area = "", int except_slot = -1)
		{
			return iface->query_applied_tattoos_with_attribute(target, attrib, matches, except_area, except_slot);
		}
		bool has_applied_tattoos_with_attribute(RE::Actor* target, RE::BSFixedString attrib, RE::BSFixedString except_area = "", int except_slot = -1)
		{
			return iface->has_applied_tattoos_with_attribute(target, attrib, except_area, except_slot);
		}
		bool remove_tattoos(RE::Actor* target, int a_template, bool ignore_lock = false, bool silent = false)
		{
			return iface->remove_tattoos(target, a_template, ignore_lock, silent);
		}
		bool remove_tattoo_from_slot(RE::Actor* target, RE::BSFixedString area, int slot, bool ignore_lock = false, bool silent = false)
		{
			return iface->remove_tattoo_from_slot(target, area, slot, ignore_lock, silent);
		}
		int get_applied_tattoo_in_slot(RE::Actor* target, RE::BSFixedString area, int slot)
		{
			return iface->get_applied_tattoo_in_slot(target, area, slot);
		}
		bool get_applied_tattoos_by_area(RE::Actor* target, int on_body, int on_face, int on_hands, int on_feet)
		{
			return iface->get_applied_tattoos_by_area(target, on_body, on_face, on_hands, on_feet);
		}
		bool external_slots(RE::Actor* target, RE::BSFixedString area, int matches)
		{
			return iface->external_slots(target, area, matches);
		}
		bool add_tattoo(RE::Actor* target, int tattoo, int slot = -1, bool ignore_lock = false, bool silent = false)
		{
			return iface->add_tattoo(target, tattoo, slot, ignore_lock, silent);
		}
		int add_and_get_tattoo(RE::Actor* target, int tattoo, int slot = -1, bool ignore_lock = false, bool silent = false,
			bool try_upgrade = true)
		{
			return iface->add_and_get_tattoo(target, tattoo, slot, ignore_lock, silent, try_upgrade);
		}
		RE::TESForm* get_form(int tattoo, RE::BSFixedString plugin_field, RE::BSFixedString formid_field, RE::TESForm* a_default = nullptr)
		{
			return iface->get_form(tattoo, plugin_field, formid_field, a_default);
		}
		void _log_jcontainer(int jc, RE::BSFixedString indent)
		{
			return iface->_log_jcontainer(jc, indent);
		}
	};

}

// Interface version two (SlaveTats NG 0.9.4 and newer). Field order and types match upstream
// include/SlaveTatsNG_Interface.h. Work that touches overlays is queued and runs on a later frame.
namespace SlaveTatsNGv2
{
	typedef bool fail_t;

	struct Addresses
	{
		enum
		{
			version = 2,
		};

		uint32_t current_version;

		// public api
		fail_t (*simple_add_tattoo)(RE::Actor* target, RE::BSFixedString section, RE::BSFixedString name, int color, bool last, float alpha, std::optional<RE::VMStackID> a_stack_id);
		fail_t (*simple_remove_tattoo)(RE::Actor* target, RE::BSFixedString section, RE::BSFixedString name, bool last);
		fail_t (*synchronize_tattoos)(RE::Actor* target, std::optional<RE::VMStackID> a_stack_id);
		void (*log_tattoo)(RE::BSFixedString message, int tattoo);

		// implementation, use at your own risk
		bool (*tattoo_matches)(int a_template, int tattoo, bool include_configurable);
		void (*_append)(int dest, int val);
		void (*_extend_matching)(int dest, int src, int a_template, int applied, RE::BSFixedString domain);
		fail_t (*query_available_tattoos)(int a_template, int matches, int applied, RE::BSFixedString domain);
		fail_t (*query_applied_tattoos)(RE::Actor* target, int a_template, int matches, RE::BSFixedString except_area, int except_slot);
		fail_t (*query_applied_tattoos_with_attribute)(RE::Actor* target, RE::BSFixedString attrib, int matches, RE::BSFixedString except_area, int except_slot);
		bool (*has_applied_tattoos_with_attribute)(RE::Actor* target, RE::BSFixedString attrib, RE::BSFixedString except_area, int except_slot);
		fail_t (*remove_tattoos)(RE::Actor* target, int a_template, bool ignore_lock);
		fail_t (*remove_tattoo_from_slot)(RE::Actor* target, RE::BSFixedString area, int slot, bool ignore_lock);
		int (*get_applied_tattoo_in_slot)(RE::Actor* target, RE::BSFixedString area, int slot);
		fail_t (*get_applied_tattoos_by_area)(RE::Actor* target, int on_body, int on_face, int on_hands, int on_feet);
		fail_t (*external_slots)(RE::Actor* target, RE::BSFixedString area, int matches);
		fail_t (*add_tattoo)(RE::Actor* target, int tattoo, int slot, bool ignore_lock, std::optional<RE::VMStackID> a_stack_id);
		fail_t (*add_and_get_tattoo)(RE::Actor* target, int tattoo, int slot, bool ignore_lock, std::optional<RE::VMStackID> a_stack_id);
		RE::TESForm* (*get_form)(int tattoo, RE::BSFixedString plugin_field, RE::BSFixedString formid_field, RE::TESForm* a_default);
		void (*_log_jcontainer)(int jc, RE::BSFixedString indent);

		// Appended at the end of the table upstream.
		int (*compile_cache)();
	};
}

namespace slavetats_ng {
	// Bound interface (version 1 or 2 of the SlaveTats NG table), or null when none matched.
	inline const void* iface = nullptr;
	inline uint32_t iface_version = 0;

	inline const SlaveTatsNG::Addresses* v1() {
		return iface_version == 1 ? static_cast<const SlaveTatsNG::Addresses*>(iface) : nullptr;
	}
	inline const SlaveTatsNGv2::Addresses* v2() {
		return iface_version == 2 ? static_cast<const SlaveTatsNGv2::Addresses*>(iface) : nullptr;
	}

	inline void messaging_hook(SKSE::MessagingInterface::Message* a_msg)
	{
		if (!a_msg || a_msg->type != SlaveTatsNG::MessageType::Interface || !a_msg->data) return;

		// Both tables start with the same uint32 version field.
		const uint32_t version = *static_cast<const uint32_t*>(a_msg->data);
		if (version == SlaveTatsNG::Addresses::version) {
			iface = a_msg->data;
			iface_version = 1;
		}
		else if (version == SlaveTatsNGv2::Addresses::version) {
			iface = a_msg->data;
			iface_version = 2;
		}
		else {
			iface = nullptr;
			iface_version = 0;
			log::warn("SlaveTatsNG interface version {} is not supported (known: 1, 2)", version);
			return;
		}
		log::info("SlaveTatsNG Interface found: version = {}, address = {}", iface_version, iface);
	}

	// The query functions have the same signature in both versions.
	inline bool query_available_tattoos(int a_template, int matches, int applied = 0, RE::BSFixedString domain = "default") {
		if (auto t = v1()) return t->query_available_tattoos(a_template, matches, applied, domain);
		if (auto t = v2()) return t->query_available_tattoos(a_template, matches, applied, domain);
		return true;
	}
	inline bool query_applied_tattoos(RE::Actor* target, int a_template, int matches, RE::BSFixedString except_area = "", int except_slot = -1) {
		if (auto t = v1()) return t->query_applied_tattoos(target, a_template, matches, except_area, except_slot);
		if (auto t = v2()) return t->query_applied_tattoos(target, a_template, matches, except_area, except_slot);
		return true;
	}
	// Version 2 has no silent argument.
	inline bool simple_remove_tattoo(RE::Actor* target, RE::BSFixedString section, RE::BSFixedString name, bool last = true, bool silent = false) {
		if (auto t = v1()) return t->simple_remove_tattoo(target, section, name, last, silent);
		if (auto t = v2()) return t->simple_remove_tattoo(target, section, name, last);
		return true;
	}
	inline bool remove_tattoos(RE::Actor* target, int a_template, bool ignore_lock = false, bool silent = false) {
		if (auto t = v1()) return t->remove_tattoos(target, a_template, ignore_lock, silent);
		if (auto t = v2()) return t->remove_tattoos(target, a_template, ignore_lock);
		return true;
	}
	// Version 2 queues the sync and this caller does not wait for it.
	inline bool synchronize_tattoos(RE::Actor* target, bool silent = false) {
		if (auto t = v1()) return t->synchronize_tattoos(target, silent);
		if (auto t = v2()) return t->synchronize_tattoos(target, std::nullopt);
		return true;
	}
	// Version 2 queues the add. A sync request that arrives after a queued add does not mark
	// that queued task for a sync, so the sync is requested first. The queued task then runs
	// the add and the sync together on a later frame.
	inline bool add_tattoo(RE::Actor* target, int tattoo, int slot = -1, bool ignore_lock = false, bool silent = false) {
		if (auto t = v1()) return t->add_tattoo(target, tattoo, slot, ignore_lock, silent);
		if (auto t = v2()) {
			if (t->synchronize_tattoos(target, std::nullopt)) return true;
			return t->add_tattoo(target, tattoo, slot, ignore_lock, std::nullopt);
		}
		return true;
	}
}
