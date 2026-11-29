#pragma once

#include "RE/B/bhkTTNode.h"

namespace RE
{
	class TriggerEntry : public bhkTTNode<ObjectRefHandle>
	{
	public:
		inline static constexpr auto RTTI = RTTI_TriggerEntry;
		inline static constexpr auto VTABLE = VTABLE_TriggerEntry;

		~TriggerEntry() override;  // 00

		// members
		std::uint8_t  unk28[0x30];  // 28 - BSList<TriggerEntry::TriggerEvent*> and its storage
		std::uint64_t timestamp;    // 58 - performance counter ticks
	};
	static_assert(sizeof(TriggerEntry) == 0x60);
}
