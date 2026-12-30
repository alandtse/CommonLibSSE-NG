#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkpSimulation.h"

namespace RE
{
	class hkpWorld;
	class hkpToiResourceMgr;

	struct hkpToiEvent
	{
	public:
		// members
		std::uint8_t unk00[0x90];  // 00
	};
	static_assert(sizeof(hkpToiEvent) == 0x90);

	class hkpContinuousSimulation : public hkpSimulation
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpContinuousSimulation;
		inline static constexpr auto VTABLE = VTABLE_hkpContinuousSimulation;

		~hkpContinuousSimulation() override;  // 00

		// override (hkReferencedObject)
		void CalcContentStatistics(hkStatisticsCollector* a_collector, const hkClass* a_class) const override;  // 02

		// override (hkpSimulation)
		hkpStepResult AdvanceTime() override;                                                                                                                           // 06
		void          ResetCollisionInformationForEntities(hkpEntity** a_entities, std::int32_t a_numEntities, hkpWorld* a_world, std::uint8_t a_resetFlags) override;  // 0C
		void          Unk_0D() override;                                                                                                                                // 0D - { return; }
		void          RemoveToiEvents(void* a_agentEntry) override;                                                                                                     // 0E
		void          Unk_0F() override;                                                                                                                                // 0F - { return; }
		void          ReintegrateAndRecollideEntities(hkpEntity** a_entities, std::int32_t a_numEntities, hkpWorld* a_world, std::uint32_t a_mode) override;            // 10
		void          Unk_11() override;                                                                                                                                // 11
		void          WarpTime(float a_deltaTime) override;                                                                                                             // 12

		// add
		virtual void CollideEntitiesNarrowPhaseToi(hkpEntity** a_entities, std::int32_t a_numEntities, void* a_arg3, void* a_arg4);  // 13
		virtual void ReCollidePsi(void* a_arg1, void* a_arg2, void* a_arg3);                                                         // 14
		virtual void Unk_15(hkpWorld* a_world, float* a_arg2, float a_arg3, std::uint32_t a_arg4);                                   // 15

		// members
		hkArray<hkpToiEvent> toiEvents;       // 40
		std::uint8_t         unk50[0x10];     // 50 - hkPointerMap
		hkpToiResourceMgr*   toiResourceMgr;  // 60
		std::uint32_t        unk68;           // 68
		std::uint32_t        pad6C;           // 6C
	};
	static_assert(sizeof(hkpContinuousSimulation) == 0x70);
}
