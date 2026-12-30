#pragma once

#include "RE/Z/ZoneEntry.h"

namespace RE
{
	class TrapEntry : public ZoneEntry
	{
	public:
		inline static constexpr auto RTTI = RTTI_TrapEntry;
		inline static constexpr auto VTABLE = VTABLE_TrapEntry;

		~TrapEntry() override;  // 00

		// override (ZoneEntry)
		void Run(bool& a_needsCleanup) override;  // 02 - updates each target
	};
	static_assert(sizeof(TrapEntry) == 0x30);
}
