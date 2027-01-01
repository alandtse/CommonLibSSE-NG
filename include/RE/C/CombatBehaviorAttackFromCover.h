#pragma once

#include "RE/A/AITimer.h"
#include "RE/C/CombatBehavior.h"
#include "RE/C/CombatPath.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class CombatBehaviorAttackFromCover : public CombatBehaviorAction
	{
	public:
		// members
		AITimer               waitTimer;    // 00
		AITimer               attackTimer;  // 08
		NiPointer<CombatPath> path;         // 10
	};
	static_assert(sizeof(CombatBehaviorAttackFromCover) == 0x18);
}
