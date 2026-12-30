#pragma once

#include "RE/N/NiPSysModifierFloatCtlr.h"

namespace RE
{
	class NiPSysAirFieldInheritVelocityCtlr : public NiPSysModifierFloatCtlr
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysAirFieldInheritVelocityCtlr;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysAirFieldInheritVelocityCtlr;
		inline static constexpr auto VTABLE = VTABLE_NiPSysAirFieldInheritVelocityCtlr;

		~NiPSysAirFieldInheritVelocityCtlr() override;  // 00

		// override (NiPSysModifierFloatCtlr)
		const NiRTTI* GetRTTI() const override;                                         // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;                // 17
		void          LoadBinary(NiStream& a_stream) override;                          // 18
		void          LinkObject(NiStream& a_stream) override;                          // 19
		bool          RegisterStreamables(NiStream& a_stream) override;                 // 1A
		void          SaveBinary(NiStream& a_stream) override;                          // 1B
		bool          IsEqual(NiObject* a_object) override;                             // 1C
		bool          InterpTargetIsCorrectType(NiObjectNET* a_target) const override;  // 3C
		void          GetModifierValue(float& a_value) override;                        // 3E
		void          SetModifierValue(float a_value) override;                         // 3F
	};
	static_assert(sizeof(NiPSysAirFieldInheritVelocityCtlr) == 0x60);
}
