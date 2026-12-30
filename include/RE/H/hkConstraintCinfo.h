#pragma once

#include "RE/H/hkRefPtr.h"
#include "RE/H/hkSerializableCinfo.h"
#include "RE/H/hkpConstraintData.h"
#include "RE/H/hkpConstraintInstance.h"

namespace RE
{
	class hkpConstraintData;
	class hkpRigidBody;
	class NiCloningProcess;
	class NiStream;

	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	struct hkConstraintCinfo : public hkSerializableCinfo
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkConstraintCinfo;
		inline static constexpr auto VTABLE = VTABLE_hkConstraintCinfo;

		virtual ~hkConstraintCinfo();  // 00

		// add
		virtual void          CloneData(hkpConstraintData* a_data, NiCloningProcess& a_cloning);  // 01
		virtual void          LoadBinary(NiStream& a_stream);                                     // 02
		virtual void          SaveBinary(NiStream& a_stream);                                     // 03
		virtual std::uint32_t CreateData();                                                       // 04 - { return 0; }

		// members
		hkRefPtr<hkpConstraintData>                                          data = nullptr;  // 08
		REX::TEnum<hkpConstraintInstance::ConstraintPriority, std::uint32_t> priority =
			hkpConstraintInstance::ConstraintPriority::kInvalid;  // 10
		std::uint32_t pad14 = 0;                                  // 14
		hkpRigidBody* entityA = nullptr;                          // 18
		hkpRigidBody* entityB = nullptr;                          // 20
	};
	static_assert(sizeof(hkConstraintCinfo) == 0x28);
}
