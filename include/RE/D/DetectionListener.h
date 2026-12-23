#pragma once

#include "RE/N/NiRefObject.h"

namespace RE
{
	class ActorKnowledge;

	class DetectionListener : public NiRefObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_DetectionListener;
		inline static constexpr auto VTABLE = VTABLE_DetectionListener;

		~DetectionListener() override;  // 00

		// add
		virtual std::int32_t UpdateKnowledge(ActorKnowledge* a_knowledge) = 0;  // 02
		virtual void         Unk_03(void);                                      // 03 - { return; }
		virtual void         Unk_04(void);                                      // 04 - { return; }
	};
	static_assert(sizeof(DetectionListener) == 0x10);
}
