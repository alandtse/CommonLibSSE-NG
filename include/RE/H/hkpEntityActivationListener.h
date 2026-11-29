#pragma once

namespace RE
{
	class hkpEntity;

	class hkpEntityActivationListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpEntityActivationListener;
		inline static constexpr auto VTABLE = VTABLE_hkpEntityActivationListener;

		virtual ~hkpEntityActivationListener();  // 00

		// add
		virtual void EntityDeactivatedCallback(hkpEntity* a_entity) = 0;  // 01
		virtual void EntityActivatedCallback(hkpEntity* a_entity) = 0;    // 02
	};
	static_assert(sizeof(hkpEntityActivationListener) == 0x8);
}
