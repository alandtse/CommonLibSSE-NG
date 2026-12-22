#pragma once

#include "RE/B/bhkSerializable.h"

namespace RE
{
	class bhkWorld;
	class hkpEntity;
	class hkpConstraintInstance;
	class hkpRigidBody;

	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0), which
	// redeclares a constraint/cinfo pointer pair here -- already covered by the
	// inherited bhkRefObject::referencedObject (0x10) and bhkSerializable::cinfo
	// (0x18), so this class adds no new fields of its own.
	class bhkConstraint : public bhkSerializable
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkConstraint;
		inline static constexpr auto VTABLE = VTABLE_bhkConstraint;

		// add
		virtual void       SetEntityA(hkpEntity* a_entity);              // 32
		virtual void       SetEntityB(hkpEntity* a_entity);              // 33
		virtual hkpEntity* GetEntityA();                                 // 34
		virtual hkpEntity* GetEntityB();                                 // 35
		virtual bool       MoveToWorld(bhkWorld* a_world, bool a_arg2);  // 36
	};
	static_assert(sizeof(bhkConstraint) == 0x20);
}
