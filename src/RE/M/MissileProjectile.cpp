#include "RE/M/MissileProjectile.h"

using namespace REL;

namespace RE
{
#ifdef SKYRIM_CROSS_VR
	bool MissileProjectile::Unk_C2()
	{
		return RelocateVirtual<decltype(&MissileProjectile::Unk_C2)>(0xC2, 0xC3, this);
	}

	bool MissileProjectile::Unk_C3()
	{
		return RelocateVirtual<decltype(&MissileProjectile::Unk_C3)>(0xC3, 0xC4, this);
	}
#endif
}
