#pragma once

#include "RE/H/hkbRoleAttribute.h"

namespace RE
{
	/// A description of a behavior variable..
	class hkbVariableInfo
	{
	public:
		/// Variable types.
		enum class VariableType : std::int8_t
		{
			kInvalid = -1,

			// word-sized (at most)
			kBool,
			kInt8,
			kInt16,
			kInt32,
			kReal,

			kPointer,  // this must be after the word-sized types and before the quad-sized types

			// quad-word sized
			kVector3,
			kVector4,
			kQuaternion,
		};

		/// The role and flags for this variable.
		hkbRoleAttribute role;  // 0

		/// The type of the variable.
		VariableType type;  // 4
		std::uint8_t pad5;  // 5
	};
	static_assert(sizeof(hkbVariableInfo) == 0x6);
}
