#pragma once

namespace RE
{
	class BGSZoneTargetListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSZoneTargetListener;
		inline static constexpr auto VTABLE = VTABLE_BGSZoneTargetListener;

		virtual ~BGSZoneTargetListener();  // 00

		// add
		virtual void Unk_01(void);  // 01
		virtual void Unk_02(void);  // 02

		// members
		void* unk08;  // 08 - head of an owned linked list (node next pointer at 10)
	};
	static_assert(sizeof(BGSZoneTargetListener) == 0x10);
}
