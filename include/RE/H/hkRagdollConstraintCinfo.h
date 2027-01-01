#pragma once

#include "RE/H/hkConstraintCinfo.h"

namespace RE
{
	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	struct hkRagdollConstraintCinfo : public hkConstraintCinfo
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkRagdollConstraintCinfo;
		inline static constexpr auto VTABLE = VTABLE_hkRagdollConstraintCinfo;

		hkRagdollConstraintCinfo();
		~hkRagdollConstraintCinfo() override;  // 00

		// override (hkConstraintCinfo)
		void          CloneData(hkpConstraintData* a_data, NiCloningProcess& a_cloning) override;  // 01
		void          LoadBinary(NiStream& a_stream) override;                                     // 02
		void          SaveBinary(NiStream& a_stream) override;                                     // 03
		std::uint32_t CreateData() override;                                                       // 04 - { return 0x180; }
	};
	static_assert(sizeof(hkRagdollConstraintCinfo) == 0x28);
}
