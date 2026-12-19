#include "catch2/catch_all.hpp"

#include "RE/B/BSTArray.h"

#include <vector>

namespace
{
	using Array = RE::BSTSmallArray<int, 16>;

	struct ThrowsOnMove
	{
		ThrowsOnMove() = default;
		explicit ThrowsOnMove(int) noexcept {}
		explicit ThrowsOnMove(const char*) { throw 0; }
		ThrowsOnMove(ThrowsOnMove&&) { throw 0; }
	};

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
}

TEST_CASE("BSTArray/InsertingAnElementOfTheSameArray", "[unit]")
{
	SECTION("shifted by the insertion")
	{
		Array array;
		for (int i = 1; i <= 3; ++i) {
			array.push_back(i);
		}

		array.emplace(array.cbegin() + 1, array[2]);

		CHECK(Values(array) == std::vector<int>{ 1, 3, 2, 3 });
	}

	SECTION("freed by growth")
	{
		RE::BSTArray<int> array;
		array.push_back(1);
		while (array.size() < array.capacity()) {
			array.push_back(2);
		}
		const auto size = array.size();

		array.push_back(array[0]);

		REQUIRE(array.size() == size + 1);
		CHECK(array.back() == 1);
	}
}

TEST_CASE("BSTArray/EmplaceBackWithThrowingTypes", "[unit]")
{
	RE::BSTArray<ThrowsOnMove> array;

	SECTION("a throwing move is not needed to append")
	{
		CHECK_NOTHROW(array.emplace_back(1));

		CHECK(array.size() == 1);
	}

	SECTION("a throwing constructor leaves the size unchanged")
	{
		CHECK_THROWS(array.emplace_back(""));

		CHECK(array.empty());
	}
}
