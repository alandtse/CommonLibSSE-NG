#pragma once

#include "RE/T/TargetEntry.h"

namespace RE
{
	class TrapTargetEntry : public TargetEntry
	{
	public:
		inline static constexpr auto RTTI = RTTI_TrapTargetEntry;
		inline static constexpr auto VTABLE = VTABLE_TrapTargetEntry;

		~TrapTargetEntry() override;  // 00

		// override (TargetEntry)
		void Update(ZoneEntry* a_zone, bool& a_expired) override;  // 01 - repeats the trap hit event after fTrapHitEventDelayMS
		void OnContact(ZoneEntry* a_zone, bool a_isNew) override;  // 02 - sends TESTrapHitEvent for a new target

		// members
		std::uint64_t hitTimestamp;  // 60 - performance counter ticks
		std::uint64_t pad68;         // 68
	};
	static_assert(sizeof(TrapTargetEntry) == 0x70);
}
