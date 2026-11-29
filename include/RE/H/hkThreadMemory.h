#pragma once

#include "RE/H/hkMemoryAllocator.h"

namespace RE
{
	class hkThreadMemory : public hkMemoryAllocator
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkThreadMemory;
		inline static constexpr auto VTABLE = VTABLE_hkThreadMemory;

		struct FreeList
		{
		public:
			// members
			void*         head;     // 00
			std::int32_t  numElem;  // 08
			std::uint32_t pad0C;    // 0C
		};
		static_assert(sizeof(FreeList) == 0x10);

		~hkThreadMemory() override;  // 00

		// override (hkMemoryAllocator)
		void*        BlockAlloc(std::int32_t a_numBytes) override;                                                       // 01
		void         BlockFree(void* a_ptr, std::int32_t a_numBytes) override;                                           // 02
		void*        BufAlloc(std::int32_t& a_reqNumBytesInOut) override;                                                // 03
		void         BufFree(void* a_ptr, std::int32_t a_numBytes) override;                                             // 04
		void*        BufRealloc(void* a_ptrOld, std::int32_t a_oldNumBytes, std::int32_t& a_reqNumBytesInOut) override;  // 05
		void         BlockAllocBatch(void** a_ptrsOut, std::int32_t a_numPtrs, std::int32_t a_blockSize) override;       // 06
		void         BlockFreeBatch(void** a_ptrsIn, std::int32_t a_numPtrs, std::int32_t a_blockSize) override;         // 07
		void         GetMemoryStatistics(MemoryStatistics& a_usage) override;                                            // 08
		std::int32_t GetAllocatedSize(const void* a_obj, std::int32_t a_numBytes) override;                              // 09

		// add
		virtual void Unk_0B();  // 0B - walks the 17 free lists from last to first and flushes the non-empty ones

		// members
		hkMemoryAllocator* memory;                 // 008
		std::int32_t       maxNumElemsOnFreeList;  // 010
		std::uint32_t      pad014;                 // 014
		FreeList           freeLists[17];          // 018
		std::int32_t       rowToSizeLut[17];       // 128
		char               smallSizeToRowLut[41];  // 16C
		std::uint8_t       pad195[3];              // 195
		std::int32_t       largeSizeToRowLut[8];   // 198
	};
	static_assert(sizeof(hkThreadMemory) == 0x1B8);
}
