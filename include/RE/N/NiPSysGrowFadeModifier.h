#pragma once

#include "RE/N/NiPSysModifier.h"

namespace RE
{
	class NiPSysGrowFadeModifier : public NiPSysModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysGrowFadeModifier;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysGrowFadeModifier;
		inline static constexpr auto VTABLE = VTABLE_NiPSysGrowFadeModifier;

		~NiPSysGrowFadeModifier() override;  // 00

		// override (NiPSysModifier)
		const NiRTTI* GetRTTI() const override;                                                                                                  // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;                                                                         // 17
		void          LoadBinary(NiStream& a_stream) override;                                                                                   // 18
		void          LinkObject(NiStream& a_stream) override;                                                                                   // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                                                                          // 1A
		void          SaveBinary(NiStream& a_stream) override;                                                                                   // 1B
		bool          IsEqual(NiObject* a_object) override;                                                                                      // 1C - { return false; }
		bool          Update(float a_time, NiPSysData* a_particleData, NiPoint3* a_position, NiPoint3* a_radii, NiColorA* a_rotation) override;  // 25

		// members
		float         growTime;        // 30
		std::uint16_t growGeneration;  // 34
		std::uint16_t pad36;           // 36
		float         fadeTime;        // 38
		std::uint16_t fadeGeneration;  // 3C
		std::uint16_t pad3E;           // 3E
		float         baseScale;       // 40
		std::uint32_t pad44;           // 44
	};
	static_assert(sizeof(NiPSysGrowFadeModifier) == 0x48);
}
