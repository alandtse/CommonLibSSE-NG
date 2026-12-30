#pragma once

#include "RE/H/hkArray.h"

namespace RE
{
	struct hkJobQueueHwSetup
	{
	public:
		// members
		std::int32_t                   unk00;                   // 00
		bool                           noSpu;                   // 04
		std::uint8_t                   pad05[3];                // 05
		std::int32_t                   unk08;                   // 08
		std::int32_t                   numCpuThreads;           // 0C
		hkArray<hkArray<std::int32_t>> threadIdsSharingCaches;  // 10
	};
	static_assert(sizeof(hkJobQueueHwSetup) == 0x20);
}
