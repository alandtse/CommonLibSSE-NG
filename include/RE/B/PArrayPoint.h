#pragma once

#include "RE/N/NiExtraData.h"

namespace RE
{
	class PArrayPoint : public NiExtraData
	{
	public:
		inline static constexpr auto RTTI = RTTI_PArrayPoint;
		inline static constexpr auto Ni_RTTI = NiRTTI_PArrayPoint;
		inline static constexpr auto VTABLE = VTABLE_PArrayPoint;

		~PArrayPoint() override;  // 00

		// override (NiExtraData)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
	};
	static_assert(sizeof(PArrayPoint) == 0x18);
}
