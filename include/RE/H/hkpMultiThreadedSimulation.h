#pragma once

#include "RE/H/hkpContinuousSimulation.h"
#include "REX/W32/BASE.h"

namespace RE
{
	class hkpMultiThreadedSimulation : public hkpContinuousSimulation
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpMultiThreadedSimulation;
		inline static constexpr auto VTABLE = VTABLE_hkpMultiThreadedSimulation;

		~hkpMultiThreadedSimulation() override;  // 00

		// override (hkpContinuousSimulation)
		hkpStepResult InitMtStep(hkJobQueue* a_jobQueue, float a_physicsDeltaTime) override;                                                   // 07
		hkpStepResult FinishMtStep(hkJobQueue* a_jobQueue, hkJobThreadPool* a_pool) override;                                                  // 08
		void          GetMultithreadingConfig(hkpMultithreadingConfig& a_config) override;                                                     // 09
		void          SetMultithreadingConfig(const hkpMultithreadingConfig& a_config) override;                                               // 0A
		void          Unk_0D() override;                                                                                                       // 0D - { return; }
		void          Unk_0F() override;                                                                                                       // 0F - { return; }
		void          CollideEntitiesNarrowPhaseToi(hkpEntity** a_entities, std::int32_t a_numEntities, void* a_arg3, void* a_arg4) override;  // 13
		void          ReCollidePsi(void* a_arg1, void* a_arg2, void* a_arg3) override;                                                         // 14

		// members
		std::uint8_t               entityEntityBroadPhaseListener[0x10];  // 070 - MtEntityEntityBroadPhaseListener
		std::uint8_t               phantomBroadPhaseListener[0x10];       // 080 - MtPhantomBroadPhaseListener
		std::uint8_t               broadPhaseBorderListener[0x10];        // 090 - MtBroadPhaseBorderListener
		bool                       unk0A0;                                // 0A0
		std::uint8_t               pad0A1;                                // 0A1
		std::uint16_t              pad0A2;                                // 0A2
		std::uint32_t              pad0A4;                                // 0A4
		std::uint8_t               unk0A8[0x10];                          // 0A8 - hkArray of 0x10 byte elements
		REX::W32::CRITICAL_SECTION unk0B8;                                // 0B8
		std::uint8_t               unk0E0[0x10];                          // 0E0 - hkArray of 0x10 byte elements
		REX::W32::CRITICAL_SECTION unk0F0;                                // 0F0
		hkpMultithreadingConfig    multithreadingConfig;                  // 118
		std::int32_t               unk11C;                                // 11C
		std::uint8_t               unk120[0x20];                          // 120
		REX::W32::CRITICAL_SECTION unk140;                                // 140
		std::uint8_t               unk168[0x18];                          // 168
		REX::W32::CRITICAL_SECTION unk180;                                // 180
		std::uint8_t               unk1A8[0x18];                          // 1A8
	};
	static_assert(sizeof(hkpMultiThreadedSimulation) == 0x1C0);
}
