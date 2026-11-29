#pragma once

#include "RE/B/bhkTTNode.h"
#include "RE/H/hkVector4.h"

namespace RE
{
	class ZoneEntry;

	class TargetEntry : public bhkTTNode<ObjectRefHandle>
	{
	public:
		inline static constexpr auto RTTI = RTTI_TargetEntry;
		inline static constexpr auto VTABLE = VTABLE_TargetEntry;

		~TargetEntry() override;  // 00

		// add
		virtual void Update(ZoneEntry* a_zone, bool& a_expired);  // 01 - { return; }
		virtual void OnContact(ZoneEntry* a_zone, bool a_isNew);  // 02 - { return; }

		// members
		hkVector4     position;        // 30 - contact position
		hkVector4     linearVelocity;  // 40 - of the target's rigid body
		std::uint32_t materialID;      // 50
	};
	static_assert(sizeof(TargetEntry) == 0x60);
}
