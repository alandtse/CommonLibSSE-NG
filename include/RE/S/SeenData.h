#pragma once

namespace RE
{
	class BGSLoadGameBuffer;
	class BGSSaveGameBuffer;

	// Which parts of a cell the player has explored, as drawn on the local map.
	class SeenData
	{
	public:
		inline static constexpr auto RTTI = RTTI_SeenData;
		inline static constexpr auto VTABLE = VTABLE_SeenData;

		virtual ~SeenData();  // 00

		// add
		virtual void SaveGame(BGSSaveGameBuffer* a_buf);  // 01
		virtual void LoadGame(BGSLoadGameBuffer* a_buf);  // 02

		[[nodiscard]] bool IsSeen(std::uint32_t a_x, std::uint32_t a_y) const
		{
			const auto bit = a_y * 16 + a_x;
			return (bits[bit / 32] & (1u << (bit % 32))) != 0;
		}

		// members
		std::uint32_t bits[8];  // 08 - 16x16 grid
	};
	static_assert(sizeof(SeenData) == 0x28);
}
