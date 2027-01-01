#pragma once

#include "RE/S/SeenData.h"

namespace RE
{
	// Interior cells chain one of these per explored block.
	class IntSeenData : public SeenData
	{
	public:
		inline static constexpr auto RTTI = RTTI_IntSeenData;
		inline static constexpr auto VTABLE = VTABLE_IntSeenData;

		~IntSeenData() override;  // 00

		// override (SeenData)
		void SaveGame(BGSSaveGameBuffer* a_buf) override;  // 01
		void LoadGame(BGSLoadGameBuffer* a_buf) override;  // 02

		// members
		std::int8_t   blockX;  // 28
		std::int8_t   blockY;  // 29
		std::uint16_t pad2A;   // 2A
		std::uint32_t pad2C;   // 2C
		IntSeenData*  next;    // 30
	};
	static_assert(sizeof(IntSeenData) == 0x38);
}
