#pragma once

#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPSysCollider.h"
#include "RE/N/NiPlane.h"
#include "RE/N/NiPoint3.h"
#include "RE/N/NiTransform.h"

namespace RE
{
	class NiAVObject;

	class NiPSysPlanarCollider : public NiPSysCollider
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysPlanarCollider;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysPlanarCollider;
		inline static constexpr auto VTABLE = VTABLE_NiPSysPlanarCollider;

		~NiPSysPlanarCollider() override;  // 00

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
		float       width;              // 48
		float       height;             // 4C
		NiPoint3    xAxis;              // 50
		NiPoint3    yAxis;              // 5C
		float       halfWidthSq;        // 68 - (width * scale * 0.5)^2
		float       halfHeightSq;       // 6C - (height * scale * 0.5)^2
		NiPlane     plane;              // 70
		NiPoint3    localPosition;      // 80
		NiMatrix3   localRotation;      // 8C
		NiTransform colliderTransform;  // B0
		NiTransform systemTransform;    // E4
	};
	static_assert(sizeof(NiPSysPlanarCollider) == 0x118);
}
