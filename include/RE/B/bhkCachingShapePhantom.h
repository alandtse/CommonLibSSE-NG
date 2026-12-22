#pragma once

#include "RE/B/bhkShapePhantom.h"

namespace RE
{
	class bhkCachingShapePhantom : public bhkShapePhantom
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkCachingShapePhantom;
		inline static constexpr auto Ni_RTTI = NiRTTI_bhkCachingShapePhantom;
		inline static constexpr auto VTABLE = VTABLE_bhkCachingShapePhantom;

		~bhkCachingShapePhantom() override;  // 00

		// override (bhkShapePhantom)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
		void          FreeCinfo(bool a_free) override;                    // 2B
		std::uint32_t GetCinfoSize() override;                            // 2C - { return 112; }
		void          Init(void* a_cinfo) override;                       // 2E
		void*         CreateCinfo(bool& a_created) override;              // 2F
	};
	static_assert(sizeof(bhkCachingShapePhantom) == 0x30);
}
