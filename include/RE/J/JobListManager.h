#pragma once

#include "RE/B/BSJobs.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSEventFlag;

	struct JobListManager
	{
		enum RUNNING_STATE
		{
			kNone = 0,
			kJobs = 1,
			kLoadScreen = 2
		};

		struct JOB_FUNC
		{
			using func_t = void(void*);
			func_t*     func;  // 00
			const char* name;  // 08
		};

		class ManagerJL : public BSJobs::JobList
		{
		public:
			BSEventFlag     jobsDone;  // 08
			const JOB_FUNC* endFunc;   // 10
		};
		static_assert(sizeof(ManagerJL) == 0x18);

		class ServingThread : public BSThread, BSTSingletonSDM<ServingThread>
		{
		public:
			inline static constexpr auto RTTI = RTTI_JobListManager__ServingThread;
			inline static constexpr auto VTABLE = VTABLE_JobListManager__ServingThread;

			static ServingThread* GetSingleton()
			{
				static REL::Relocation<ServingThread**> singleton{ RELOCATION_ID(516848, 403107) };
				return *singleton;
			}

			~ServingThread() override;  // 00

			// override
			std::uint32_t ThreadProc() override;  // 01

			struct SERVING_THREAD_RUNTIME_DATA
			{
#define SERVING_THREAD_RUNTIME_DATA_CONTENT \
	BSEventFlag   newWork;     /* 00 */     \
	BSEventFlag   workDone;    /* 08 */     \
	RUNNING_STATE states[2];   /* 10 */     \
	volatile bool bShutDown;   /* 18 */     \
	volatile bool bProcessing; /* 19 */     \
	volatile bool bRunning;    /* 1A */

				SERVING_THREAD_RUNTIME_DATA_CONTENT
			};
			static_assert(sizeof(SERVING_THREAD_RUNTIME_DATA) == 0x20);

			RUNTIME_DATA_ACCESSOR_EX(SERVING_THREAD_RUNTIME_DATA, GetServingThreadRuntimeData, 0x58, 0x60);

			// members
#ifndef SKYRIM_CROSS_VR
			SERVING_THREAD_RUNTIME_DATA_CONTENT;  // 58, 60
#endif
		};
		STATIC_ASSERT_SIZE(ServingThread, 0x78, 0x78, 0x80, SIZE_UNDEFINED, 0x78);
	};
}
#undef SERVING_THREAD_RUNTIME_DATA_CONTENT
