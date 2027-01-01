#pragma once

#include "RE/H/hkEntityCinfo.h"
#include "RE/H/hkpRigidBodyCinfo.h"

namespace RE
{
	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	class bhkRigidBodyCinfo : public hkEntityCinfo
	{
	public:
		// members
		hkpRigidBodyCinfo rigidBodyCinfo;  // 30
	};
	static_assert(offsetof(bhkRigidBodyCinfo, shape) == 0x08);
	static_assert(offsetof(bhkRigidBodyCinfo, rigidBodyCinfo) == 0x30);
	static_assert(sizeof(bhkRigidBodyCinfo) == 0x110);
}
