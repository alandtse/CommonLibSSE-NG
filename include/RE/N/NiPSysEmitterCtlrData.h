#pragma once

#include "RE/N/NiObject.h"

namespace RE
{
	class NiPSysEmitterCtlrData : public NiObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysEmitterCtlrData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysEmitterCtlrData;
		inline static constexpr auto VTABLE = VTABLE_NiPSysEmitterCtlrData;

		~NiPSysEmitterCtlrData() override;  // 00

		// override (NiObject)
		const NiRTTI* GetRTTI() const override;                          // 02
		void          LoadBinary(NiStream& a_stream) override;           // 18
		void          LinkObject(NiStream& a_stream) override;           // 19
		bool          RegisterStreamables(NiStream& a_stream) override;  // 1A
		void          SaveBinary(NiStream& a_stream) override;           // 1B
		bool          IsEqual(NiObject* a_object) override;              // 1C

		// members
		std::uint32_t numBirthRateKeys;  // 10
		std::uint32_t pad14;             // 14
		void*         birthRateKeys;     // 18
		std::uint32_t birthRateKeyType;  // 20
		std::uint32_t pad24;             // 24
		std::uint32_t numActiveKeys;     // 28
		void*         activeKeys;        // 30
		std::uint32_t activeKeyType;     // 38
		std::uint32_t pad3C;             // 3C
	};
	static_assert(sizeof(NiPSysEmitterCtlrData) == 0x40);
}
