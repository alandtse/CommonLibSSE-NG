#pragma once

#include "RE/B/bhkThreadMemorySource.h"
#include "RE/H/hkMemorySystem.h"
#include "RE/H/hkSolverAllocator.h"
#include "RE/H/hkThreadMemory.h"

namespace RE
{
	class bhkMemorySystem : public hkMemorySystem
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkMemorySystem;
		inline static constexpr auto VTABLE = VTABLE_bhkMemorySystem;

		~bhkMemorySystem() override;  // 00

		// override (hkMemorySystem)
		hkMemoryRouter*    MainInit(const FrameInfo& a_info, Flags a_flags) override;                         // 01
		hkResult           MainQuit(Flags a_flags) override;                                                  // 02
		void               ThreadInit(hkMemoryRouter& a_router, const char* a_name, Flags a_flags) override;  // 03
		void               ThreadQuit(hkMemoryRouter& a_router, Flags a_flags) override;                      // 04
		bool               SolverCanAllocSingleBlock(std::int32_t a_numBytes) override;                       // 07
		bool               HeapCanAllocTotal(std::int32_t a_numBytes) override;                               // 08
		void               PrintStatistics(hkOstream& a_ostream) override;                                    // 09
		hkMemoryAllocator* GetUncachedLockedHeapAllocator() override;                                         // 0A
		void               GetHeapStatistics(hkMemoryAllocator::MemoryStatistics& a_stats) override;          // 0B
		hkResult           WalkMemory(MemoryWalkCallback a_callback, void* a_param) override;                 // 0C
		void               GarbageCollectThread(hkMemoryRouter& a_router) override;                           // 0D
		void               GarbageCollectShared() override;                                                   // 0E

		// members
		bhkThreadMemorySource threadMemorySource;  // 008
		hkSolverAllocator     solverAllocator;     // 0E0
		hkThreadMemory        threadMemory;        // 548
		hkMemoryRouter        router;              // 700
		FrameInfo             frameInfo;           // 778
		std::uint32_t         pad77C;              // 77C
	};
	static_assert(sizeof(bhkMemorySystem) == 0x780);
}
