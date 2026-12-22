#pragma once

#include "RE/B/bhkShape.h"

namespace RE
{
	class NiCloningProcess;
	class bhkShapeCollection : public bhkShape
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkShapeCollection;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkShapeCollection;
		inline static constexpr auto VTABLE = VTABLE_bhkShapeCollection;

		~bhkShapeCollection() override;  // 00

		// override (bhkShape)
		const NiRTTI* GetRTTI() const override;                      // 02
		bhkShape*     Unk_34() override;                             // 34 - { return this; }
		bool          Unk_35(NiCloningProcess& a_cloning) override;  // 35

		// add
		virtual MATERIAL_ID GetSubShapeMaterialID(hkpShapeKey a_key) = 0;  // 36
	};
	static_assert(sizeof(bhkShapeCollection) == 0x28);
}
