#pragma once

#include "RE/H/hkVector4.h"

namespace RE
{
	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	class BSLookAtModifierBoneData
	{
	public:
		// members
		std::int16_t  index;              // 00
		std::uint16_t pad02;              // 02
		std::uint32_t pad04;              // 04
		std::uint64_t pad08;              // 08
		hkVector4     fwdAxisLS;          // 10
		float         limitAngleDegrees;  // 20
		float         onGain;             // 24
		float         offGain;            // 28
		bool          enabled;            // 2C
		std::uint8_t  pad2D;              // 2D
		std::uint16_t pad2E;              // 2E
		hkVector4     currentFwdAxisLS;   // 30
	};
	static_assert(sizeof(BSLookAtModifierBoneData) == 0x40);
}
