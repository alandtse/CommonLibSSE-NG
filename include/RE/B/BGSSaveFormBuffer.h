#pragma once

#include "RE/B/BGSNumericIDIndex.h"
#include "RE/B/BGSSaveGameBuffer.h"

namespace RE
{
	class BGSSaveFormBuffer : public BGSSaveGameBuffer
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSSaveFormBuffer;
		inline static constexpr auto VTABLE = VTABLE_BGSSaveFormBuffer;

		virtual ~BGSSaveFormBuffer();

		// override (BGSSaveGameBuffer)
		TESForm*       GetForm() override;       // 01 - { return form; }
		TESObjectREFR* GetReference() override;  // 02
		Actor*         GetActor() override;      // 03

#pragma pack(push, 1)
		struct ChangeFormHeader
		{
		public:
			// members
			BGSNumericIDIndex refID;             // 00
			std::uint32_t     changeFlags;       // 03
			std::uint8_t      typeAndSizeClass;  // 07 - type in the low 6 bits, length width in the high 2
			std::uint8_t      version;           // 08
		};
		static_assert(sizeof(ChangeFormHeader) == 0x9);
#pragma pack(pop)

		// members
		ChangeFormHeader header;  // 18
		TESForm*         form;    // 28
	};
	static_assert(sizeof(BGSSaveFormBuffer) == 0x30);
}
