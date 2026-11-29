#pragma once

#include "RE/C/CombatObject.h"
#include "RE/C/CombatTargetLocation.h"
#include "RE/C/CombatTargetLocationSearch.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{

	class CombatTargetLocationSearchResult : public RE::CombatObject
	{
	public:
		// members
		NiPointer<CombatTargetLocationSearch> search;    // 10
		NiPointer<CombatTargetLocation>       location;  // 18
	};
	static_assert(sizeof(CombatTargetLocationSearchResult) == 0x20);
}
