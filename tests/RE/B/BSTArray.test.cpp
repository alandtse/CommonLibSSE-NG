#include "catch2/catch_all.hpp"

#include "RE/B/BSTArray.h"

#include <vector>

namespace
{
	using Array = RE::BSTSmallArray<int, 16>;

	[[nodiscard]] std::vector<int> Values(const Array& a_array)
	{
		return { a_array.begin(), a_array.end() };
	}
}

TEST_CASE("BSTArray/EmplaceShiftsAnOverlappingTail", "[unit]")
{
	SECTION("in place, with spare capacity")
	{
		Array array;
		for (int i = 1; i <= 3; ++i) {
			array.push_back(i);
		}
		REQUIRE(array.capacity() > array.size());

		array.emplace(array.cbegin(), 0);

		CHECK(Values(array) == std::vector<int>{ 0, 1, 2, 3 });
	}

	SECTION("growing into the same inline buffer")
	{
		Array array{ 1, 2, 4, 5 };
		REQUIRE(array.capacity() == array.size());
		const auto before = array.data();

		array.emplace(array.cbegin() + 2, 3);

		CHECK(array.data() == before);
		CHECK(Values(array) == std::vector<int>{ 1, 2, 3, 4, 5 });
	}
}
