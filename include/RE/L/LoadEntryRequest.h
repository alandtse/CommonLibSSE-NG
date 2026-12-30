#pragma once

#include "RE/R/Request.h"

namespace RE
{
	class BGSSaveLoadFileEntry;

	namespace bgs
	{
		namespace saveload
		{
			class LoadEntryRequest : public Request
			{
			public:
				inline static constexpr auto RTTI = RTTI_bgs__saveload__LoadEntryRequest;
				inline static constexpr auto VTABLE = VTABLE_bgs__saveload__LoadEntryRequest;

				~LoadEntryRequest() override;  // 00

				// members
				BGSSaveLoadFileEntry* entry;  // 18 - not owned
			};
			static_assert(sizeof(LoadEntryRequest) == 0x20);
		}
	}
}
