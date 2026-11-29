#pragma once

#include "RE/B/BSIntrusiveRefCounted.h"

namespace RE
{
	namespace bgs
	{
		namespace saveload
		{
			class Request : public BSIntrusiveRefCounted
			{
			public:
				inline static constexpr auto RTTI = RTTI_bgs__saveload__Request;
				inline static constexpr auto VTABLE = VTABLE_bgs__saveload__Request;

				// Types BGSSaveLoadManager::Thread processes; types with bit 31 set go to the manager's request queue
				enum class Type : std::uint32_t
				{
					kClearSaveList = 0x10008000,
					kWriteSave = 0x40000001,
					kDeleteSave = 0x40000004,
					kBuildCharacterNameMap = 0x50000008,
					kBuildSaveList = 0x50000020,
					kLoadEntry = 0x50001000
				};

				virtual ~Request();  // 00

				// members
				Type          type;   // 0C
				std::uint32_t unk10;  // 10
				std::uint32_t pad14;  // 14
			};
			static_assert(sizeof(Request) == 0x18);
		}
	}
}
