#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkReferencedObject.h"

namespace RE
{
	class hkJobQueue;
	class hkMemoryAllocator;

	class hkJobThreadPool : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkJobThreadPool;
		inline static constexpr auto VTABLE = VTABLE_hkJobThreadPool;

		struct TimerData
		{
		public:
			// members
			char* streamBegin;  // 00
			char* streamEnd;    // 08
		};
		static_assert(sizeof(TimerData) == 0x10);

		~hkJobThreadPool() override;  // 00

		// add
		virtual void         ProcessAllJobs(hkJobQueue* a_jobQueue) = 0;                                            // 03
		virtual void         WaitForCompletion() = 0;                                                               // 04
		virtual bool         IsProcessing() const = 0;                                                              // 05
		virtual std::int32_t GetNumThreads() const = 0;                                                             // 06
		virtual void         SetNumThreads(std::int32_t a_numThreads) = 0;                                          // 07
		virtual void         AppendTimerData(hkArray<TimerData>& a_timerData, hkMemoryAllocator& a_allocator) = 0;  // 08
		virtual void         ClearTimerData() = 0;                                                                  // 09
	};
	static_assert(sizeof(hkJobThreadPool) == 0x10);
}
