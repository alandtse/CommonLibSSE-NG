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
	// taking the addresses instantiates the QueueEvent bodies (their task lambdas) with const reference and form arguments
	using SetUnique = SKSE::RegistrationSetUnique<const RE::TESObjectREFR*, const RE::TESForm*>;
	using MapUnique = SKSE::RegistrationMapUnique<std::uint32_t, const RE::TESObjectREFR*, const RE::TESForm*>;
	using MapUniqueNoArgs = SKSE::RegistrationMapUnique<std::uint32_t>;
	CHECK(&SetUnique::QueueEvent != nullptr);
	CHECK(&MapUnique::QueueEvent != nullptr);
	CHECK(&MapUniqueNoArgs::QueueEvent != nullptr);
}
