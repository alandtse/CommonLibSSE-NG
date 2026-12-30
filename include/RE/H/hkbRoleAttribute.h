#pragma once

namespace RE
{
	/// An attribute for describing the role of a property of a behavior node.  You
	/// can also specify additional flags that influence how HAT presents the UI for the property.
	class hkbRoleAttribute
	{
	public:
		enum class Role : std::int16_t
		{
			/// No particular role.
			kDefault,

			/// The property should be interpreted as a filename (char*).
			kFileName,

			/// The property is a bone index (std::int16_t).
			kBoneIndex,

			/// The property is a bone index map (hkArray<std::int16_t>).  Note that it is not recommended that you use this
			/// attribute because you will not be able to bind such a node property to a character property.
			kBoneIndexMap,

			/// The property is an event ID (hkInt32)
			kEventID,

			/// The property is a behavior variable index (hkInt32).
			kVariableIndex,

			/// The property is a behavior attribute index (hkInt32).
			kAttributeIndex,

			/// The property is a time in seconds (hkReal).
			kTime,

			/// The property is a script
			kScript,

			/// The property is a local frame
			kLocalFrame,

			/// The property is a bone attachment
			kBoneAttachment,
		};

		enum class RoleFlags
		{
			/// No flags.
			kNone = 0,

			/// The property refers to the ragdoll skeleton.  Use this in conjunction with
			/// ROLE_BONE_WEIGHT_ARRAY, ROLE_BONE_INDEX, or ROLE_BONE_INDEX_MAP.
			kRagdoll = 1,

			/// The property should be normalized (apply this to hkVector4).
			kNormalized = 1 << 1,

			/// HAT will not allow the property to be bound to a variable.
			kNotVariable = 1 << 2,

			/// HAT will not show the property in the UI.
			kHidden = 1 << 3,

			/// The property is an output (otherwise it is an input).
			kOutput = 1 << 4,

			/// HAT will not allow the property to be bound to a character property.
			kNotCharacterProperty = 1 << 5,
		};

		/// The role of the associated property.
		Role role;  // 0

		/// The flags for the associated property.
		REX::TEnumSet<RoleFlags, std::int16_t> flags;  // 2
	};
	static_assert(sizeof(hkbRoleAttribute) == 0x4);
}
