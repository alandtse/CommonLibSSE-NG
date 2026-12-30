#pragma once

#include "RE/H/hkConstraintCinfo.h"

namespace RE
{
	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	class hkBallAndSocketConstraintCinfo : public hkConstraintCinfo
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkBallAndSocketConstraintCinfo;
		inline static constexpr auto VTABLE = VTABLE_hkBallAndSocketConstraintCinfo;
	};
	static_assert(sizeof(hkBallAndSocketConstraintCinfo) == 0x28);
}
