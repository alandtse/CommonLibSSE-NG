#pragma once

#include "RE/N/NiPSysModifier.h"
#include "RE/N/NiPoint3.h"

namespace RE
{
	class NiAVObject;

	class NiPSysBombModifier : public NiPSysModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysBombModifier;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysBombModifier;
		inline static constexpr auto VTABLE = VTABLE_NiPSysBombModifier;

		~NiPSysBombModifier() override;  // 00

		// override (NiPSysModifier)
		const NiRTTI* GetRTTI() const override;                                                                                                  // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;                                                                         // 17
		void          LoadBinary(NiStream& a_stream) override;                                                                                   // 18
		void          LinkObject(NiStream& a_stream) override;                                                                                   // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                                                                          // 1A
		void          SaveBinary(NiStream& a_stream) override;                                                                                   // 1B
		bool          IsEqual(NiObject* a_object) override;                                                                                      // 1C - { return false; }
		void          ProcessClone(NiCloningProcess& a_cloning) override;                                                                        // 1D
		bool          Update(float a_time, NiPSysData* a_particleData, NiPoint3* a_position, NiPoint3* a_radii, NiColorA* a_rotation) override;  // 25

		// members
		NiAVObject*   bombObj;       // 30
		NiPoint3      bombAxis;      // 38
		float         decay;         // 44
		float         deltaV;        // 48
		std::uint32_t decayType;     // 4C
		std::uint32_t symmetryType;  // 50
		std::uint32_t pad54;         // 54
	};
	static_assert(sizeof(NiPSysBombModifier) == 0x58);
}
