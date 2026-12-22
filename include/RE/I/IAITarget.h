#pragma once

#include "RE/I/IAIWorldLocationHandle.h"
#include "RE/I/IPackageData.h"

namespace RE
{
	class TESObjectREFR;

	class IAITarget :
		public IAIWorldLocationHandle,  // 00
		public IPackageData             // 08
	{
	public:
		inline static constexpr auto RTTI = RTTI_IAITarget;
		inline static constexpr auto VTABLE = VTABLE_IAITarget;

		~IAITarget() override;  // 00

		// add
		virtual void          Unk_04(void) = 0;                                       // 04
		virtual void*         TargetUnk_05(void* a_owner) = 0;                        // 05
		virtual std::uint32_t TargetUnk_06(void) = 0;                                 // 06
		virtual bool          TargetUnk_07(void* a_owner, TESObjectREFR* a_ref) = 0;  // 07
		virtual bool          Unk_08(void) = 0;                                       // 08
		virtual void          TargetUnk_09(void) = 0;                                 // 09
		virtual std::uint32_t Unk_0A(void) = 0;                                       // 0A
		virtual void*         Unk_0B(void);                                           // 0B - { return 0; }
	};
	static_assert(sizeof(IAITarget) == 0x10);
}
