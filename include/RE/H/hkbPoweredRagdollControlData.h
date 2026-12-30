#pragma once

namespace RE
{
	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	class alignas(0x10) hkbPoweredRagdollControlData
	{
	public:
		// members
		float         maxForce = 50.0f;                     // 00
		float         tau = 0.8f;                           // 04
		float         damping = 1.0f;                       // 08
		float         proportionalRecoveryVelocity = 2.0f;  // 0C
		float         constantRecoveryVelocity = 1.0f;      // 10
		std::uint32_t pad14;                                // 14
		std::uint64_t pad18;                                // 18
	};
	static_assert(sizeof(hkbPoweredRagdollControlData) == 0x20);
}
