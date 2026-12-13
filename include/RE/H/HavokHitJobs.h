#pragma once

#include "RE/B/BSTArray.h"
#include "RE/H/HavokHitJob.h"

namespace RE
{
	struct HavokHitJobs
	{
	public:
		// members
		std::uint64_t                 unk00;  // 00
		BSTSmallArray<HavokHitJob, 5> jobs;   // 08
	};
	static_assert(offsetof(HavokHitJobs, jobs) == 0x08);
}
