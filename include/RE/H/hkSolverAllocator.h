#pragma once

#include "RE/H/hkArray.h"
#include "RE/H/hkMemoryAllocator.h"
#include "REX/W32/BASE.h"

namespace RE
{
	class hkSolverAllocator : public hkMemoryAllocator
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkSolverAllocator;
		inline static constexpr auto VTABLE = VTABLE_hkSolverAllocator;

		struct Element
		{
		public:
			// members
			char*         start;  // 00
			std::int32_t  size;   // 08
			std::uint32_t pad0C;  // 0C
		};
		static_assert(sizeof(Element) == 0x10);

		~hkSolverAllocator() override;  // 00

		// override (hkMemoryAllocator)
		void*        BlockAlloc(std::int32_t a_numBytes) override;                           // 01
		void         BlockFree(void* a_ptr, std::int32_t a_numBytes) override;               // 02
		void*        BufAlloc(std::int32_t& a_reqNumBytesInOut) override;                    // 03
		void         BufFree(void* a_ptr, std::int32_t a_numBytes) override;                 // 04
		void         GetMemoryStatistics(MemoryStatistics& a_usage) override;                // 08
		std::int32_t GetAllocatedSize(const void* a_obj, std::int32_t a_numBytes) override;  // 09
		void         ResetPeakMemoryStatistics() override;                                   // 0A

		// members
		char*                      bufferStart;         // 008
		char*                      bufferEnd;           // 010
		char*                      currentEnd;          // 018
		std::int32_t               numAllocatedBlocks;  // 020
		std::uint32_t              pad024;              // 024
		std::uint64_t              peakUse;             // 028
		hkArray<Element>           freeElements;        // 030 - starts on elementStorage
		Element                    elementStorage[64];  // 040
		REX::W32::CRITICAL_SECTION criticalSection;     // 440
	};
	static_assert(sizeof(hkSolverAllocator) == 0x468);
}
