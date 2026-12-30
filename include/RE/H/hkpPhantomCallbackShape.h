#pragma once

#include "RE/H/hkpShape.h"

namespace RE
{
	class hkpCollidable;

	class hkpPhantomCallbackShape : public hkpShape
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpPhantomCallbackShape;
		inline static constexpr auto VTABLE = VTABLE_hkpPhantomCallbackShape;

		// add
		virtual void PhantomEnterEvent(const hkpCollidable* a_phantom, const hkpCollidable* a_other) = 0;  // 0B
		virtual void PhantomLeaveEvent(const hkpCollidable* a_phantom, const hkpCollidable* a_other) = 0;  // 0C
	};
	static_assert(sizeof(hkpPhantomCallbackShape) == 0x20);
}
