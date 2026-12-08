#pragma once

#include "RE/N/NiPSysModifier.h"
#include "RE/N/NiPoint3.h"

namespace RE
{
	class NiPSysRotationModifier : public NiPSysModifier
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysRotationModifier;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysRotationModifier;
		inline static constexpr auto VTABLE = VTABLE_NiPSysRotationModifier;

		~NiPSysRotationModifier() override;  // 00

		// override (NiPSysModifier)
		const NiRTTI* GetRTTI() const override;                                                                                                  // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;                                                                         // 17
		void          LoadBinary(NiStream& a_stream) override;                                                                                   // 18
		void          LinkObject(NiStream& a_stream) override;                                                                                   // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                                                                          // 1A
		void          SaveBinary(NiStream& a_stream) override;                                                                                   // 1B
		bool          IsEqual(NiObject* a_object) override;                                                                                      // 1C - { return false; }
		void          PostLinkObject(NiStream& a_stream) override;                                                                               // 1E
		bool          Update(float a_time, NiPSysData* a_particleData, NiPoint3* a_position, NiPoint3* a_radii, NiColorA* a_rotation) override;  // 25
		void          Initialize(NiPSysData* a_particleData, std::uint16_t a_unk, NiPoint3* a_unk2) override;                                    // 26

		// members
		float         initialRotSpeed;           // 30
		float         initialRotSpeedVariation;  // 34
		float         initialRotAngle;           // 38
		float         initialRotAngleVariation;  // 3C
		NiPoint3      initialAxis;               // 40
		bool          randomInitialAxis;         // 4C
		bool          randomRotSpeedSign;        // 4D
		std::uint16_t pad4E;                     // 4E
	};
	static_assert(sizeof(NiPSysRotationModifier) == 0x50);
}
