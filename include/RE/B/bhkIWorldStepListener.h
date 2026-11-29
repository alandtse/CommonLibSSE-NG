#pragma once

namespace RE
{
	// bhkWorld::StepSimulation walks bhkWorld's listener array (0xC530, lock 0xC5A0) around each step
	// and then clears it, so a listener registers again for every step.
	class bhkIWorldStepListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkIWorldStepListener;
		inline static constexpr auto VTABLE = VTABLE_bhkIWorldStepListener;

		virtual ~bhkIWorldStepListener() = default;  // 00

		// add
		virtual void BeforeWorldStep(float a_stepFraction, float a_substepDelta) = 0;  // 01
		virtual void AfterWorldStep() = 0;                                             // 02
	};
	static_assert(sizeof(bhkIWorldStepListener) == 0x8);
}
