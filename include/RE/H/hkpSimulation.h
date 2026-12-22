#pragma once

#include "RE/H/hkReferencedObject.h"

namespace RE
{
	class hkJobQueue;
	class hkJobThreadPool;
	class hkpEntity;
	class hkpWorld;
	class hkStepInfo;

	enum class hkpStepResult : std::uint32_t
	{
		kSuccess = 0,
		kMemoryFailureBeforeIntegration = 1,
		kMemoryFailureDuringCollide = 2,
		kMemoryFailureDuringToiSolve = 3
	};

	struct hkpMultithreadingConfig
	{
	public:
		// members
		std::int32_t maxNumConstraintsSolvedSingleThreaded;  // 0 - 70 by default
	};
	static_assert(sizeof(hkpMultithreadingConfig) == 0x4);

	class hkpSimulation : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpSimulation;
		inline static constexpr auto VTABLE = VTABLE_hkpSimulation;

		enum class LastProcessingStep : std::uint8_t
		{
			kIntegrate = 0,
			kCollide = 1
		};

		~hkpSimulation() override;  // 00

		// add
		virtual hkpStepResult StepDeltaTime(float a_physicsDeltaTime);                                                                                                                    // 03
		virtual hkpStepResult Integrate(float a_physicsDeltaTime);                                                                                                                        // 04
		virtual hkpStepResult Collide();                                                                                                                                                  // 05
		virtual hkpStepResult AdvanceTime();                                                                                                                                              // 06
		virtual hkpStepResult InitMtStep(hkJobQueue* a_jobQueue, float a_physicsDeltaTime);                                                                                               // 07 - { return 0; }
		virtual hkpStepResult FinishMtStep(hkJobQueue* a_jobQueue, hkJobThreadPool* a_pool);                                                                                              // 08 - { return 0; }
		virtual void          GetMultithreadingConfig(hkpMultithreadingConfig& a_config);                                                                                                 // 09 - { return; }
		virtual void          SetMultithreadingConfig(const hkpMultithreadingConfig& a_config);                                                                                           // 0A - { return; }
		virtual void          CollideEntitiesDiscrete(hkpEntity** a_entities, std::int32_t a_numEntities, hkpWorld* a_world, const hkStepInfo& a_stepInfo, std::int32_t a_findContacts);  // 0B
		virtual void          ResetCollisionInformationForEntities(hkpEntity** a_entities, std::int32_t a_numEntities, hkpWorld* a_world, std::uint8_t a_resetFlags);                     // 0C
		virtual void          Unk_0D();                                                                                                                                                   // 0D - { return; }
		virtual void          RemoveToiEvents(void* a_agentEntry);                                                                                                                        // 0E - { return; }
		virtual void          Unk_0F();                                                                                                                                                   // 0F - { return; }
		virtual void          ReintegrateAndRecollideEntities(hkpEntity** a_entities, std::int32_t a_numEntities, hkpWorld* a_world, std::uint32_t a_mode);                               // 10
		virtual void          Unk_11();                                                                                                                                                   // 11
		virtual void          WarpTime(float a_deltaTime);                                                                                                                                // 12 - { return; }

		// members
		std::uint32_t                                   determinismCheckFrameCounter;  // 10
		std::uint32_t                                   pad14;                         // 14
		hkpWorld*                                       world;                         // 18
		REX::TEnumSet<LastProcessingStep, std::uint8_t> lastProcessingStep;            // 20
		std::uint8_t                                    pad21;                         // 21
		std::uint16_t                                   pad22;                         // 22
		float                                           currentTime;                   // 24
		float                                           currentPsiTime;                // 28
		float                                           physicsDeltaTime;              // 2C
		float                                           simulateUntilTime;             // 30
		float                                           frameMarkerPsiSnap;            // 34
		REX::TEnumSet<hkpStepResult, std::uint32_t>     previousStepResult;            // 38
		std::uint32_t                                   pad3C;                         // 3C
	};
	static_assert(sizeof(hkpSimulation) == 0x40);
}
