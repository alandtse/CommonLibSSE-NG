#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkJobQueueHwSetup.h"

namespace RE
{
	struct hkJobQueueCinfo
	{
	public:
		// members
		hkJobQueueHwSetup jobQueueHwSetup;  // 00
		std::int32_t      maxNumJobTypes;   // 20
		std::uint32_t     pad24;            // 24
	};
	static_assert(sizeof(hkJobQueueCinfo) == 0x28);

	class hkJobQueue
	{
	public:
		struct JobHandlerFuncs
		{
		public:
			// members
			void**        processJobFuncs;     // 00 - table indexed by job sub type
			std::int32_t  numProcessJobFuncs;  // 08
			std::uint32_t pad0C;               // 0C
			void*         unk10;               // 10 - function pointer
			void*         unk18;               // 18 - function pointer
		};
		static_assert(sizeof(JobHandlerFuncs) == 0x20);

		struct CustomJobTypeSetup
		{
		public:
			// members
			std::int32_t jobType;     // 00
			std::int8_t  jobSubType;  // 04
			std::uint8_t pad05[3];    // 05
			std::int32_t unk08;       // 08
		};
		static_assert(sizeof(CustomJobTypeSetup) == 0xC);

		// members
		REX::W32::CRITICAL_SECTION  criticalSection;        // 000
		void*                       data;                   // 028 - 0x2B0 bytes of dynamic data
		void*                       unk030;                 // 030
		void*                       unk038;                 // 038
		std::int32_t                numJobTypes;            // 040
		std::int32_t                cpuCacheQueuesBegin;    // 044
		std::uint8_t                unk048[0x30];           // 048
		hkJobQueueHwSetup           hwSetup;                // 078
		std::uint8_t                unk098[0x8];            // 098
		void*                       queueSemaphores[5];     // 0A0 - hkSemaphore*
		std::int32_t                numQueueSemaphores;     // 0C8
		char                        nextQueueToGet[5][28];  // 0CC
		std::uint8_t                unk158[0x10];           // 158
		JobHandlerFuncs             jobHandlers[21];        // 168
		void*                       unk408;                 // 408
		hkArray<CustomJobTypeSetup> customJobTypeSetups;    // 410
	};
	static_assert(sizeof(hkJobQueue) == 0x420);
}
