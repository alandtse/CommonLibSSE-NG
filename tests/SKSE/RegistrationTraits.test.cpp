#include "catch2/catch_all.hpp"

#include "RE/Skyrim.h"
#include "SKSE/Impl/RegistrationTraits.h"
#include "SKSE/RegistrationMapUnique.h"
#include "SKSE/RegistrationSetUnique.h"

#include <cstdint>

using namespace SKSE::Impl;

namespace
{
	template <class T>
	concept holds_reference = requires { typename VMArg<T>::object_type; };
}

TEST_CASE("RegistrationTraits/ConstPointers", "[unit]")
{
	SECTION("References are held by NiPointer")
	{
		STATIC_REQUIRE(holds_reference<RE::TESObjectREFR*>);
		STATIC_REQUIRE(holds_reference<const RE::TESObjectREFR*>);
		STATIC_REQUIRE(holds_reference<const RE::Actor*>);
		STATIC_REQUIRE(std::is_same_v<VMArg<const RE::TESObjectREFR*>::object_type, RE::TESObjectREFR>);
	}
	SECTION("Forms are stored as FormIDs")
	{
		STATIC_REQUIRE(sizeof(VMArg<RE::TESForm*>) == sizeof(RE::FormID));
		STATIC_REQUIRE(sizeof(VMArg<const RE::TESForm*>) == sizeof(RE::FormID));
		STATIC_REQUIRE(sizeof(VMArg<const RE::SpellItem*>) == sizeof(RE::FormID));
		STATIC_REQUIRE(!holds_reference<const RE::SpellItem*>);
	}
}

TEST_CASE("RegistrationTraits/QueueEventCompiles", "[unit]")
{
	// Taking the address of QueueEvent instantiates its body, including the task lambda,
	// for const reference and const form argument packs. Nothing is invoked here: the
	// queued task must be captured (and typed) at compile time, not run.
	using SetUnique = SKSE::RegistrationSetUnique<const RE::TESObjectREFR*, const RE::TESForm*>;
	using SetUniqueNoArgs = SKSE::RegistrationSetUnique<>;
	using MapUnique = SKSE::RegistrationMapUnique<std::uint32_t, const RE::TESObjectREFR*, const RE::TESForm*>;
	using MapUniqueNoArgs = SKSE::RegistrationMapUnique<std::uint32_t>;

	// A member function pointer is never null; just prove the addresses are formable.
	(void)&SetUnique::QueueEvent;
	(void)&SetUnique::SendEvent;
	(void)&SetUniqueNoArgs::QueueEvent;
	(void)&SetUniqueNoArgs::SendEvent;
	(void)&MapUnique::QueueEvent;
	(void)&MapUnique::SendEvent;
	(void)&MapUniqueNoArgs::QueueEvent;
	(void)&MapUniqueNoArgs::SendEvent;

	SUCCEED("QueueEvent and SendEvent instantiate for const reference and const form args");
}
