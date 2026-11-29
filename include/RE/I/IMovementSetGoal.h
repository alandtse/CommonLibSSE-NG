#pragma once

#include "RE/I/IMovementInterface.h"

namespace RE
{
	class IMovementSetGoal : public IMovementInterface
	{
	public:
		inline static constexpr auto RTTI = RTTI_IMovementSetGoal;
		inline static constexpr auto VTABLE = VTABLE_IMovementSetGoal;

		~IMovementSetGoal() override;  // 00

		// add
		virtual bool SetGoal(void* a_request) = 0;  // 01
		virtual void Unk_02(void) = 0;              // 02 - SetGoalWithoutSolving
		virtual void ClearGoal() = 0;               // 03
		virtual void Unk_04(void) = 0;              // 04 - RepathFromCurrentLocation
	};
	static_assert(sizeof(IMovementSetGoal) == 0x8);
}
