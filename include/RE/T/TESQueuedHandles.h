#pragma once

#include "RE/B/BSQueuedResourceCollectionBase.h"

namespace RE
{
	namespace BSModelDB
	{
		struct DBTraits;
	}

	namespace TESModelDB
	{
		// The engine's intermediate BSModelDB::QueuedHandles is not declared; it adds no data.
		class TESQueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
		{
		public:
			inline static constexpr auto RTTI = RTTI_TESModelDB__TESQueuedHandles;
			inline static constexpr auto VTABLE = VTABLE_TESModelDB__TESQueuedHandles;

			~TESQueuedHandles() override;  // 00

			// override (BSQueuedResourceCollection)
			void Unk_18() override { return; }  // 12
		};
		STATIC_ASSERT_SIZE(TESQueuedHandles, 0x88, 0x88, 0x90, 0x18, 0x88);
	}
}
