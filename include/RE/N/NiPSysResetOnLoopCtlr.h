#pragma once

#include "RE/N/NiTimeController.h"

namespace RE
{
	class NiPSysResetOnLoopCtlr : public NiTimeController
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysResetOnLoopCtlr;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysResetOnLoopCtlr;
		inline static constexpr auto VTABLE = VTABLE_NiPSysResetOnLoopCtlr;

		~NiPSysResetOnLoopCtlr() override;  // 00

		// override (NiTimeController)
		const NiRTTI*      GetRTTI() const override;                           // 02
		NiObject*          CreateClone(NiCloningProcess& a_cloning) override;  // 17
		void               LoadBinary(NiStream& a_stream) override;            // 18
		void               LinkObject(NiStream& a_stream) override;            // 19
		bool               RegisterStreamables(NiStream& a_stream) override;   // 1A
		void               SaveBinary(NiStream& a_stream) override;            // 1B
		bool               IsEqual(NiObject* a_object) override;               // 1C
		void               Update(NiUpdateData& a_data) override;              // 27
		[[nodiscard]] bool TargetIsRequiredType() const override;              // 2E

		// members
		std::uint64_t unk48;  // 48
	};
	static_assert(sizeof(NiPSysResetOnLoopCtlr) == 0x50);
}
