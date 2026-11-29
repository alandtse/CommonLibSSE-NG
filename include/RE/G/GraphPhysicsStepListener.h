#pragma once

#include "RE/B/BSAtomic.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTSmartPointer.h"
#include "RE/B/bhkIWorldStepListener.h"

namespace RE
{
	class BShkbAnimationGraph;

	class GraphPhysicsStepListener : public bhkIWorldStepListener
	{
	public:
		inline static constexpr auto RTTI = RTTI___GraphPhysicsStepListener;
		inline static constexpr auto VTABLE = VTABLE___GraphPhysicsStepListener;

		~GraphPhysicsStepListener() override;  // 00

		// override (bhkIWorldStepListener)
		void BeforeWorldStep(float a_stepFraction, float a_substepDelta) override;  // 01
		void AfterWorldStep() override;                                             // 02 - runs each graph's post step, then releases all graphs

		// members
		mutable BSReadWriteLock                        lock;            // 008
		std::uint32_t                                  numGraphs;       // 010 - entries used in graphs
		std::uint32_t                                  pad014;          // 014
		BSTSmartPointer<BShkbAnimationGraph>           graphs[30];      // 018
		BSTArray<BSTSmartPointer<BShkbAnimationGraph>> overflowGraphs;  // 108
		mutable BSSpinLock                             addLock;         // 120
	};
	static_assert(sizeof(GraphPhysicsStepListener) == 0x128);
}
