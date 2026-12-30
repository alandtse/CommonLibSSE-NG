#pragma once

namespace RE
{
	class BGSQueuedTerrainUpdate
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSQueuedTerrainUpdate;
		inline static constexpr auto VTABLE = VTABLE_BGSQueuedTerrainUpdate;

		virtual ~BGSQueuedTerrainUpdate();  // 00

		// add
		virtual bool          IsReady() = 0;        // 01 - polled by BGSTerrainUpdateManager::Update before Apply
		virtual void          Apply() = 0;          // 02
		virtual bool          IsStillValid() = 0;   // 03 - false cancels and deletes the task
		virtual void          Cancel() = 0;         // 04
		virtual std::uint32_t GetUpdateType() = 0;  // 05

		// members
		void*         unk08;  // 08
		std::uint32_t unk10;  // 10
		bool          unk14;  // 14
		std::uint8_t  pad15;  // 15
		std::uint16_t pad16;  // 16
	};
	static_assert(sizeof(BGSQueuedTerrainUpdate) == 0x18);
}
