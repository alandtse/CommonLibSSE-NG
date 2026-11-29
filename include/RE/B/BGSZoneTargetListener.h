#pragma once

#include "RE/B/BSPointerHandle.h"

namespace RE
{
	class hkpCollidable;
	class TargetEntry;
	class ZoneEntry;

	class BGSZoneTargetListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSZoneTargetListener;
		inline static constexpr auto VTABLE = VTABLE_BGSZoneTargetListener;

		virtual ~BGSZoneTargetListener();  // 00

		// add
		virtual ZoneEntry*   CreateZoneEntry(const ObjectRefHandle& a_zone, hkpCollidable* a_collidable);      // 01
		virtual TargetEntry* CreateTargetEntry(const ObjectRefHandle& a_target, hkpCollidable* a_collidable);  // 02

		// members
		ZoneEntry* zoneEntries;  // 08 - owned list
	};
	static_assert(sizeof(BGSZoneTargetListener) == 0x10);
}
