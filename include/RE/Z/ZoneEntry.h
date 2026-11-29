#pragma once

#include "RE/B/bhkTTNode.h"

namespace RE
{
	class TargetEntry;

	class ZoneEntry : public bhkTTNode<ObjectRefHandle>
	{
	public:
		inline static constexpr auto RTTI = RTTI_ZoneEntry;
		inline static constexpr auto VTABLE = VTABLE_ZoneEntry;

		~ZoneEntry() override;  // 00 - deletes the targets

		// add
		virtual TargetEntry* AddTarget(const ObjectRefHandle& a_target, hkpCollidable* a_collidable, std::uint32_t a_flags, bool& a_isNew);  // 01 - finds by handle or allocates
		virtual void         Update(bool& a_expired);                                                                                        // 02 - { return; }

		// members
		TargetEntry* targets;  // 28 - owned list
	};
	static_assert(sizeof(ZoneEntry) == 0x30);
}
