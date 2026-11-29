#pragma once

#include "RE/H/hkJobThreadPool.h"

namespace RE
{
	class hkCpuJobThreadPool : public hkJobThreadPool
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkCpuJobThreadPool;
		inline static constexpr auto VTABLE = VTABLE_hkCpuJobThreadPool;

		struct SharedThreadData
		{
		public:
			// members
			hkJobQueue*  jobQueue;               // 00
			void*        workerThreadFinished;   // 08 - hkSemaphore
			std::int32_t numThreads;             // 10
			std::int32_t timerBufferAllocation;  // 14
		};
		static_assert(sizeof(SharedThreadData) == 0x18);

		struct WorkerThreadData
		{
		public:
			// members
			SharedThreadData* sharedThreadData;    // 00
			std::uint8_t      thread[0x10];        // 08 - hkThread
			std::int32_t      threadId;            // 18 - 1-based Havok thread number
			std::int32_t      hardwareThreadId;    // 1C
			bool              killThread;          // 20
			bool              clearTimers;         // 21
			std::uint8_t      pad22[6];            // 22
			void*             semaphore;           // 28 - hkSemaphore
			char*             monitorStreamBegin;  // 30
			char*             monitorStreamEnd;    // 38
		};
		static_assert(sizeof(WorkerThreadData) == 0x40);

		~hkCpuJobThreadPool() override;  // 00

		// override (hkJobThreadPool)
		void         ProcessAllJobs(hkJobQueue* a_jobQueue) override;                                            // 03
		void         WaitForCompletion() override;                                                               // 04
		bool         IsProcessing() const override;                                                              // 05
		std::int32_t GetNumThreads() const override;                                                             // 06
		void         SetNumThreads(std::int32_t a_numThreads) override;                                          // 07
		void         AppendTimerData(hkArray<TimerData>& a_timerData, hkMemoryAllocator& a_allocator) override;  // 08
		void         ClearTimerData() override;                                                                  // 09

		// members
		WorkerThreadData workerThreads[12];  // 010
		SharedThreadData sharedThreadData;   // 310
		bool             isRunning;          // 328
		std::uint8_t     pad329[7];          // 329
		const char*      threadName;         // 330
		std::int32_t     stackSize;          // 338
		std::uint32_t    pad33C;             // 33C
	};
	static_assert(sizeof(hkCpuJobThreadPool) == 0x340);
}
