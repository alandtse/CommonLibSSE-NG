#pragma once

#include "RE/B/bhkShapePhantom.h"
#include "RE/H/hkpSimpleShapePhantom.h"

namespace RE
{
	// Ported from https://github.com/adamhynek/activeragdoll (GPL-3.0)
	class bhkSimpleShapePhantom : public bhkShapePhantom
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkSimpleShapePhantom;
		inline static constexpr auto VTABLE = VTABLE_bhkSimpleShapePhantom;

		[[nodiscard]] hkpSimpleShapePhantom* GetPhantom() const noexcept
		{
			return static_cast<hkpSimpleShapePhantom*>(referencedObject.get());
		}
	};
	static_assert(sizeof(bhkSimpleShapePhantom) == 0x30);
}
