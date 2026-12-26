#include "catch2/catch_all.hpp"

#include "RE/V/VertexDesc.h"

#include <bit>

TEST_CASE("VertexDesc/GetSize agrees with the size in the descriptor", "[VertexDesc]")
{
	const auto [name, desc] = GENERATE(table<const char*, std::uint64_t>({
		{ "static", 0x0001B00000650407 },
		{ "vertex colors", 0x0003B00007650408 },
		{ "terrain", 0x000BB0080765040A },
	}));
	CAPTURE(name);
	CHECK(std::bit_cast<RE::BSGraphics::VertexDesc>(desc).GetSize() == (desc & 0xF) * sizeof(float));
}
