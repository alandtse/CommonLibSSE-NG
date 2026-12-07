#pragma once

#include "RE/N/NiPSysModifier.h"

namespace RE
{
	class NiPSysSpawnModifier : public NiPSysModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysSpawnModifier;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysSpawnModifier;
		inline static constexpr auto VTABLE = VTABLE_NiPSysSpawnModifier;

		~NiPSysSpawnModifier() override;  // 00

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
		std::uint16_t numSpawnGenerations;  // 30
		std::uint16_t pad32;                // 32
		float         percentageSpawned;    // 34
		std::uint16_t minNumToSpawn;        // 38
		std::uint16_t maxNumToSpawn;        // 3A
		float         spawnSpeedChaos;      // 3C
		float         spawnDirChaos;        // 40
		float         lifeSpan;             // 44
		float         lifeSpanVariation;    // 48
		std::uint32_t pad4C;                // 4C
	};
	static_assert(sizeof(NiPSysSpawnModifier) == 0x50);
}
