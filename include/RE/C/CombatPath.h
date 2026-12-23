#pragma once

#include "RE/A/AITimer.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/C/CombatObject.h"

namespace RE
{
	class BSPathingRequest;
	class CombatPath : public CombatObject
	{
	public:
		enum class STATE : uint32_t
		{
			kNone,
			kStarted,
			kMoving,
			kWaitingRepath,
			kStopped,
			kUnreachable,
			kUnk6
		};

		void SetAccelerationDecelerationMult(float accelerationMult, float DecelerationMult);
		void Start();
		void Update();

		// add
		virtual BSPathingRequest* GetPathingRequest() = 0;  // 05
		virtual void              Unk_06() = 0;             // 06
		virtual void              Unk_07() = 0;             // 07
		virtual void              Unk_08() = 0;             // 08
		virtual bool              Unk_09() = 0;             // 09
		virtual bool              Unk_0A() = 0;             // 0A
		virtual void              Unk_0B() = 0;             // 0B
		virtual void              Unk_0C() = 0;             // 0C

		// members
		ActorHandle actorhandle;
		STATE       state;
		STATE       last_state;
		uint32_t    speed;
		AITimer     PathRetryTimer;
		AITimer     timer;
		void*       speedcontroller;  // TODO: add
	};
	static_assert(sizeof(CombatPath) == 0x38);
}
