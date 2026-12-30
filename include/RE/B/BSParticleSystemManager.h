#pragma once

#include "RE/B/BSTArray.h"
#include "RE/N/NiNode.h"
#include "RE/N/NiSmartPointer.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSMasterParticleSystem;
	class BSValueNode;
	class NiUpdateData;

	class BSParticleSystemManager : public NiNode
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSParticleSystemManager;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSParticleSystemManager;
		inline static constexpr auto VTABLE = VTABLE_BSParticleSystemManager;

		~BSParticleSystemManager() override;  // 00

		// override (NiNode)
		NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // 17
#if defined(EXCLUSIVE_SKYRIM_FLAT)
		void AttachChild(NiAVObject* a_child, bool a_firstAvail = false) override;             // 35
		void DetachChild1(NiAVObject* a_child, NiPointer<NiAVObject>& a_childOut) override;    // 37
		void DetachChild2(NiAVObject* a_child) override;                                       // 38
		void DetachChildAt1(std::uint32_t a_idx, NiPointer<NiAVObject>& a_childOut) override;  // 39
		void DetachChildAt2(std::uint32_t a_idx) override;                                     // 3A
		void SetAt2(std::uint32_t a_idx, NiAVObject* a_child) override;                        // 3C
#elif defined(EXCLUSIVE_SKYRIM_VR)
		void AttachChild(NiAVObject* a_child, bool a_firstAvail = false) override;             // 36
		void DetachChild1(NiAVObject* a_child, NiPointer<NiAVObject>& a_childOut) override;    // 38
		void DetachChild2(NiAVObject* a_child) override;                                       // 39
		void DetachChildAt1(std::uint32_t a_idx, NiPointer<NiAVObject>& a_childOut) override;  // 3A
		void DetachChildAt2(std::uint32_t a_idx) override;                                     // 3B
		void SetAt2(std::uint32_t a_idx, NiAVObject* a_child) override;                        // 3D
#else
		// VR shifts these slots by +1 (NiAVObject::ApplyLocalTransformToWorld is inserted ahead of
		// them); resolve the real per-runtime slot via RelocateVirtual instead of a fixed ordinal.
		void AttachChild(NiAVObject* a_child, bool a_firstAvail = false);             // SE/AE 35, VR 36
		void DetachChild1(NiAVObject* a_child, NiPointer<NiAVObject>& a_childOut);    // SE/AE 37, VR 38
		void DetachChild2(NiAVObject* a_child);                                       // SE/AE 38, VR 39
		void DetachChildAt1(std::uint32_t a_idx, NiPointer<NiAVObject>& a_childOut);  // SE/AE 39, VR 3A
		void DetachChildAt2(std::uint32_t a_idx);                                     // SE/AE 3A, VR 3B
		void SetAt2(std::uint32_t a_idx, NiAVObject* a_child);                        // SE/AE 3C, VR 3D
#endif

		// add

		// A master particle system that has been requested but not yet built. RemoveMasterParticleSystem
		// turns each record into a live BSMasterParticleSystem stored in the manager's children.
		struct PendingMasterParticleSystem
		{
		public:
			// members
			BSTArray<NiPointer<NiAVObject>> emitterObjs;           // 00
			void*                           modelEntry;            // 18
			NiPointer<BSValueNode>          valueNode;             // 20
			std::uint32_t                   maxParticlesPerFrame;  // 28
			std::uint32_t                   index;                 // 2C
			bool                            alwaysLoaded;          // 30
			std::uint8_t                    pad31[7];              // 31
		};
		static_assert(sizeof(PendingMasterParticleSystem) == 0x38);

		[[nodiscard]] static BSParticleSystemManager* GetSingleton()
		{
			static REL::Relocation<BSParticleSystemManager**> singleton{ RELOCATION_ID(524630, 411270) };
			return *singleton;
		}

		// Adds an emitter object to the master particle system with this index, live or still pending.
		void AddEmitterObject(std::uint32_t a_index, NiAVObject* a_emitterObject)
		{
			using func_t = decltype(&BSParticleSystemManager::AddEmitterObject);
			static REL::Relocation<func_t> func{ RELOCATION_ID(74849, 76597) };
			return func(this, a_index, a_emitterObject);
		}

		// Queues a pending record. The handle a_model points to is moved from.
		void CreateMasterParticleSystem(void** a_model, bool a_alwaysLoaded, std::uint32_t a_index, std::uint32_t a_maxParticles, BSValueNode* a_node)
		{
			using func_t = decltype(&BSParticleSystemManager::CreateMasterParticleSystem);
			static REL::Relocation<func_t> func{ RELOCATION_ID(74858, 76606) };
			return func(this, a_model, a_alwaysLoaded, a_index, a_maxParticles, a_node);
		}

		// Per-frame update job body for the system at this index.
		void UpdateMasterParticleSystemAt(NiUpdateData& a_data, std::uint32_t a_index)
		{
			using func_t = decltype(&BSParticleSystemManager::UpdateMasterParticleSystemAt);
			static REL::Relocation<func_t> func{ RELOCATION_ID(74853, 76601) };
			return func(this, a_data, a_index);
		}

		// Thread-safe (mutex-guarded) registry of live BSMasterParticleSystem entries (the children).
		bool                    IsValidMasterParticleSystem(std::uint32_t a_index);
		BSMasterParticleSystem* GetMasterParticleSystemAt(std::uint32_t a_index);

		struct PARTICLE_SYSTEM_MANAGER_RUNTIME_DATA
		{
#define PARTICLE_SYSTEM_MANAGER_RUNTIME_DATA_CONTENT                                                             \
	PendingMasterParticleSystem** pendingSystems;         /* 00 - BSTArray<PendingMasterParticleSystem*> data */ \
	std::uint32_t                 pendingSystemsCapacity; /* 08 */                                               \
	std::uint32_t                 unk134;                 /* 0C - pad */                                         \
	std::uint32_t                 pendingSystemsCount;    /* 10 */                                               \
	std::uint32_t                 unk13C;                 /* 14 - pad */                                         \
	void*                         unk140;                 /* 18 - not yet reverse engineered */
            PARTICLE_SYSTEM_MANAGER_RUNTIME_DATA_CONTENT
		};

		RUNTIME_DATA_ACCESSOR_EX(PARTICLE_SYSTEM_MANAGER_RUNTIME_DATA, GetParticleSystemManagerRuntimeData, 0x128, 0x150);

#ifndef SKYRIM_CROSS_VR
	private:
		PARTICLE_SYSTEM_MANAGER_RUNTIME_DATA_CONTENT
#endif
	};
	STATIC_ASSERT_SIZE(BSParticleSystemManager, 0x148, 0x148, 0x170, 0x110, 0x148);
}
#undef PARTICLE_SYSTEM_MANAGER_RUNTIME_DATA_CONTENT
