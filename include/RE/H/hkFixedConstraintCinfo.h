#pragma once

#include "RE/H/hkGenericConstraintCinfo.h"

namespace RE
{
	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	struct hkFixedConstraintCinfo : public hkGenericConstraintCinfo
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkFixedConstraintCinfo;
		inline static constexpr auto VTABLE = VTABLE_hkFixedConstraintCinfo;

		~hkFixedConstraintCinfo() override;  // 00

		// override (hkGenericConstraintCinfo)
		void          CloneData(hkpConstraintData* a_data, NiCloningProcess& a_cloning) override;  // 01
		void          LoadBinary(NiStream& a_stream) override;                                     // 02
		void          SaveBinary(NiStream& a_stream) override;                                     // 03
		std::uint32_t CreateData() override;                                                       // 04 - { return 0x80; }

		// members
		std::int32_t  pivotBIndex;  // 28
		std::int32_t  basisBIndex;  // 2C
		std::uint8_t  unk30;        // 30 - type or something
		std::uint8_t  pad31;        // 31
		std::uint16_t pad32;        // 32
		std::uint32_t pad34;        // 34
	};
	static_assert(sizeof(hkFixedConstraintCinfo) == 0x38);
}
