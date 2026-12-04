#include "catch2/catch_all.hpp"

#include "RE/B/BSFixedString.h"
#include "RE/B/BSStringPool.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>

namespace
{
	// String-pool entries owned by this translation unit. BSFixedString points at the text, so
	// the header sits immediately before it, carrying a live refcount and length.
	struct alignas(8) PoolEntry
	{
		RE::BSStringPool::Entry header{};
		std::array<char, 0x40>  text{};

		void Set(std::string_view a_value)
		{
			std::ranges::fill(text, '\0');
			std::memcpy(text.data(), a_value.data(), a_value.size());
			header._flags = 1;
			header._length = static_cast<std::uint32_t>(a_value.size());
		}

		[[nodiscard]] char* data() { return text.data(); }
	};

	static_assert(sizeof(RE::BSStringPool::Entry) == 0x18);
	static_assert(offsetof(PoolEntry, text) == 0x18);

	PoolEntry g_empty;
	PoolEntry g_value;

	int g_emptyInterns = 0;
	int g_valueInterns = 0;

	RE::BSFixedString* Ctor8(RE::BSFixedString* a_this, const char* a_data)
	{
		const bool isValue = a_data && *a_data;
		++(isValue ? g_valueInterns : g_emptyInterns);

		auto& entry = isValue ? g_value : g_empty;
		entry.Set(a_data ? std::string_view{ a_data } : std::string_view{});
		return a_this->setUnderlying(entry.data());
	}

	void Release8(const char*& a_entry)
	{
		a_entry = nullptr;
	}

	// The hooks exist because ctor8/release8 otherwise cache a static REL::Relocation that only
	// the first fixture in the process can bind, and binding it needs an address library.
	struct PoolFixture
	{
		PoolFixture()
		{
			g_emptyInterns = 0;
			g_valueInterns = 0;
			RE::BSFixedString::ctor8Hook = &Ctor8;
			RE::BSStringPool::Entry::release8Hook = &Release8;
		}

		~PoolFixture()
		{
			RE::BSFixedString::ctor8Hook = nullptr;
			RE::BSStringPool::Entry::release8Hook = nullptr;
		}

		PoolFixture(const PoolFixture&) = delete;
		PoolFixture& operator=(const PoolFixture&) = delete;
	};
}

TEST_CASE("BSFixedString/EmptyCStringInterns", "[unit][bsfixedstring]")
{
	const PoolFixture fixture;

	// Variable::SetString relies on this: it converts an empty string_view to "" so an empty
	// value still goes through the pool instead of leaving _data null.
	const RE::BSFixedString empty{ "" };

	CHECK(empty.underlying() == g_empty.data());
	CHECK(empty.empty());
	CHECK(g_emptyInterns == 1);
}

TEST_CASE("BSFixedString/EmptyStringViewDoesNotIntern", "[unit][bsfixedstring]")
{
	const PoolFixture fixture;

	// Why Variable::SetString needed changing: an empty view skips the ctor entirely, so nothing
	// is interned and underlying() stays null.
	const RE::BSFixedString empty{ std::string_view{} };

	CHECK(empty.underlying() == nullptr);
	CHECK(empty.empty());
	CHECK(g_emptyInterns == 0);
	CHECK(g_valueInterns == 0);
}

TEST_CASE("BSFixedString/NonEmptyInterns", "[unit][bsfixedstring]")
{
	const PoolFixture fixture;

	const RE::BSFixedString value{ "hello" };

	CHECK(value.underlying() == g_value.data());
	CHECK(value == std::string_view{ "hello" });
	CHECK(g_valueInterns == 1);
}

TEST_CASE("BSFixedString/CopySharesEntry", "[unit][bsfixedstring]")
{
	const PoolFixture fixture;

	const RE::BSFixedString source{ "" };
	REQUIRE(source.underlying() == g_empty.data());

	// The copy shares the pool entry rather than re-interning, which is the identity
	// Variable::Assign preserves.
	const RE::BSFixedString copy{ source };
	CHECK(copy.underlying() == g_empty.data());
	CHECK(g_emptyInterns == 1);
}
