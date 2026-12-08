#pragma once

#include "RE/N/NiObject.h"
#include "RE/N/NiPoint3.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class NiColorA;
	class NiPSysColliderManager;
	class NiPSysData;
	class NiPSysSpawnModifier;

	class NiPSysCollider : public NiObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysCollider;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysCollider;
		inline static constexpr auto VTABLE = VTABLE_NiPSysCollider;

		~NiPSysCollider() override;  // 00

		// override (NiObject)
		const NiRTTI* GetRTTI() const override;                            // 02
		void          LoadBinary(NiStream& a_stream) override;             // 18
		void          LinkObject(NiStream& a_stream) override;             // 19
		bool          RegisterStreamables(NiStream& a_stream) override;    // 1A
		void          SaveBinary(NiStream& a_stream) override;             // 1B
		bool          IsEqual(NiObject* a_object) override;                // 1C
		void          ProcessClone(NiCloningProcess& a_cloning) override;  // 1D

		// add
		virtual NiPSysCollider* TestCollision(float a_systemTime, float& a_time, NiPSysData* a_particleData, std::uint16_t a_index, const NiPoint3* a_position) = 0;          // 25
		virtual void            OnCollision(float a_time, NiPSysData* a_particleData, std::uint16_t a_index, NiPoint3* a_position, NiPoint3* a_radii, NiColorA* a_rotation);  // 26
		virtual void            UpdateTransforms() = 0;                                                                                                                       // 27

		// members
		float                          bounce;          // 10
		bool                           spawnOnCollide;  // 14
		bool                           dieOnCollide;    // 15
		std::uint16_t                  pad16;           // 16
		NiPointer<NiPSysSpawnModifier> spawnModifier;   // 18
		NiPoint3                       collisionPoint;  // 20
		float                          collisionTime;   // 2C
		NiPSysColliderManager*         manager;         // 30
		NiPointer<NiPSysCollider>      nextCollider;    // 38
	};
	static_assert(sizeof(NiPSysCollider) == 0x40);
}
