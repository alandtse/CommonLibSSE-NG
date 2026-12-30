#pragma once

#include "RE/N/NiPSysModifier.h"
#include "RE/N/NiPoint3.h"

namespace RE
{
	class NiPSysSpawnModifier;

	class NiPSysAgeDeathModifier : public NiPSysModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysAgeDeathModifier;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysAgeDeathModifier;
		inline static constexpr auto VTABLE = VTABLE_NiPSysAgeDeathModifier;

		~NiPSysAgeDeathModifier() override;  // 00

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
		bool                 spawnOnDeath;   // 30
		std::uint8_t         pad31[7];       // 31
		NiPSysSpawnModifier* spawnModifier;  // 38
	};
	static_assert(sizeof(NiPSysAgeDeathModifier) == 0x40);
}
