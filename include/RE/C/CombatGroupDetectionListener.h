#pragma once

#include "RE/D/DetectionListener.h"

namespace RE
{
	class CombatGroupDetectionListener : public DetectionListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_CombatGroupDetectionListener;
		inline static constexpr auto VTABLE = VTABLE_CombatGroupDetectionListener;

		~CombatGroupDetectionListener() override;  // 00

		// override (DetectionListener)
		std::int32_t UpdateKnowledge(ActorKnowledge* a_knowledge) override;  // 02

		// add
		virtual void Unk_05(void);  // 05 - { unk10 = 0; }

		// members
		void* unk10;  // 10
	};
	static_assert(sizeof(CombatGroupDetectionListener) == 0x18);
}
