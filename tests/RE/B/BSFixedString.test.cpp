#include "catch2/catch_all.hpp"

#include "RE/B/BSFixedString.h"

#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>

static_assert(std::is_nothrow_invocable_r_v<std::size_t, std::hash<RE::BSFixedString>, const RE::BSFixedString&>);

TEST_CASE("BSFixedString/EmptyKeysShareOneHash", "[BSFixedString]")
{
	using Storage = std::array<std::byte, sizeof(RE::BSFixedString)>;

	// ~BSFixedString calls into the game, so the keys are constructed in raw storage and never destroyed.
	alignas(RE::BSFixedString) Storage firstStorage{};
	alignas(RE::BSFixedString) Storage secondStorage{};
	const auto&                        first = *std::construct_at(reinterpret_cast<RE::BSFixedString*>(firstStorage.data()));
	const auto&                        second = *std::construct_at(reinterpret_cast<RE::BSFixedString*>(secondStorage.data()));

	const std::hash<RE::BSFixedString> hasher;
	REQUIRE(first == second);
	REQUIRE(hasher(first) == hasher(second));
	REQUIRE(hasher(first) == 0);
}
