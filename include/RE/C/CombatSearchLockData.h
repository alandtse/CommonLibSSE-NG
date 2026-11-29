#pragma once

#include "RE/P/PathingLockData.h"

namespace RE
{
	class CombatSearchLockData : public PathingLockData
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatSearchLockData;
		inline static constexpr auto VTABLE = VTABLE_CombatSearchLockData;

		~CombatSearchLockData() override;                                              // 00
		std::uint32_t GetType() const override;                                        // 01
		bool          TryPassDoor(BSPathingDoor** a_door, float* a_costOut) override;  // 02
	};
	static_assert(sizeof(CombatSearchLockData) == 0x48);
}
