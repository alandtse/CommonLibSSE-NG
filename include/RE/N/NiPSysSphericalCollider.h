#pragma once

#include "RE/N/NiPSysCollider.h"
#include "RE/N/NiPoint3.h"
#include "RE/N/NiTransform.h"

namespace RE
{
	class NiAVObject;

	class NiPSysSphericalCollider : public NiPSysCollider
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysSphericalCollider;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysSphericalCollider;
		inline static constexpr auto VTABLE = VTABLE_NiPSysSphericalCollider;

		~NiPSysSphericalCollider() override;  // 00

		// override (NiPSysCollider)
		const NiRTTI*   GetRTTI() const override;                                                                                                                              // 02
		NiObject*       CreateClone(NiCloningProcess& a_cloning) override;                                                                                                     // 17
		void            LoadBinary(NiStream& a_stream) override;                                                                                                               // 18
		void            LinkObject(NiStream& a_stream) override;                                                                                                               // 19
		bool            RegisterStreamables(NiStream& a_stream) override;                                                                                                      // 1A
		void            SaveBinary(NiStream& a_stream) override;                                                                                                               // 1B
		bool            IsEqual(NiObject* a_object) override;                                                                                                                  // 1C
		void            ProcessClone(NiCloningProcess& a_cloning) override;                                                                                                    // 1D
		NiPSysCollider* TestCollision(float a_systemTime, float& a_time, NiPSysData* a_particleData, std::uint16_t a_index, const NiPoint3* a_position) override;              // 25
		void            OnCollision(float a_time, NiPSysData* a_particleData, std::uint16_t a_index, NiPoint3* a_position, NiPoint3* a_radii, NiColorA* a_rotation) override;  // 26
		void            UpdateTransforms() override;                                                                                                                           // 27

		// members
		NiAVObject* colliderObject;     // 40
		float       radius;             // 48
		float       unk4C;              // 4C
		float       unk50;              // 50
		NiPoint3    unk54;              // 54
		NiTransform colliderTransform;  // 60
		NiTransform systemTransform;    // 94
	};
	static_assert(sizeof(NiPSysSphericalCollider) == 0xC8);
}
