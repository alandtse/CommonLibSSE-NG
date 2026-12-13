#pragma once

#include "RE/B/BSPointerHandle.h"
#include "RE/N/NiPoint3.h"

namespace RE
{
	struct HavokHitJob
	{
	public:
		// members
		NiPoint3        position;             // 00
		NiPoint3        direction;            // 0C
		ObjectRefHandle refHandle;            // 18
		std::uint32_t   endTimeMilliseconds;  // 1C - 0xFFFFFFFF until the hit is scheduled
	};
	static_assert(sizeof(HavokHitJob) == 0x20);
	static_assert(offsetof(HavokHitJob, endTimeMilliseconds) == 0x1C);
}
