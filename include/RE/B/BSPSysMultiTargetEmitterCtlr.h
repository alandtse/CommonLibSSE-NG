#pragma once

#include "RE/N/NiPSysEmitterCtlr.h"

namespace RE
{
	class BSMasterParticleSystem;

	class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSPSysMultiTargetEmitterCtlr;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSPSysMultiTargetEmitterCtlr;
		inline static constexpr auto VTABLE = VTABLE_BSPSysMultiTargetEmitterCtlr;

		~BSPSysMultiTargetEmitterCtlr() override;  // 00

		// override (NiPSysEmitterCtlr)
		const NiRTTI* GetRTTI() const override;                            // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;   // 17
		void          LoadBinary(NiStream& a_stream) override;             // 18
		void          LinkObject(NiStream& a_stream) override;             // 19
		bool          RegisterStreamables(NiStream& a_stream) override;    // 1A
		void          SaveBinary(NiStream& a_stream) override;             // 1B
		bool          IsEqual(NiObject* a_object) override;                // 1C
		void          ProcessClone(NiCloningProcess& a_cloning) override;  // 1D
		void          Update(NiUpdateData& a_data) override;               // 27

		// members
		BSMasterParticleSystem* masterParticleSystem;  // 90
		std::uint16_t           maxEmitters;           // 98
		std::uint16_t           pad9A;                 // 9A
		std::uint32_t           pad9C;                 // 9C
	};
	static_assert(sizeof(BSPSysMultiTargetEmitterCtlr) == 0xA0);
}
