#pragma once

#include "RE/N/NiPSysEmitter.h"
#include "RE/N/NiTransform.h"

namespace RE
{
	class NiAVObject;

	class NiPSysVolumeEmitter : public NiPSysEmitter
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysVolumeEmitter;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysVolumeEmitter;
		inline static constexpr auto VTABLE = VTABLE_NiPSysVolumeEmitter;

		~NiPSysVolumeEmitter() override;  // 00

		// override (NiPSysEmitter)
		const NiRTTI* GetRTTI() const override;                                                         // 02
		void          LoadBinary(NiStream& a_stream) override;                                          // 18
		void          LinkObject(NiStream& a_stream) override;                                          // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                                 // 1A
		void          SaveBinary(NiStream& a_stream) override;                                          // 1B
		bool          IsEqual(NiObject* a_object) override;                                             // 1C
		void          ProcessClone(NiCloningProcess& a_cloning) override;                               // 1D
		void          GetEmitPositionAndVelocity(NiPoint3* a_position, NiPoint3* a_velocity) override;  // 2B

		// add
		virtual void SetEmitterObject(NiAVObject* a_object);                                                        // 2C
		virtual void EmitInVolume(const NiTransform& a_transform, NiPoint3* a_position, NiPoint3* a_velocity) = 0;  // 2D

		// members
		NiAVObject* emitterObject;  // 70
	};
	static_assert(sizeof(NiPSysVolumeEmitter) == 0x78);
}
