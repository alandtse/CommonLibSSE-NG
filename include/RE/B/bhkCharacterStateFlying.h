#pragma once

#include "RE/B/bhkCharacterState.h"

namespace RE
{
	class bhkCharacterController;
	class bhkCharacterStateFlying : public bhkCharacterState
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkCharacterStateFlying;
		inline static constexpr auto VTABLE = VTABLE_bhkCharacterStateFlying;

		~bhkCharacterStateFlying() override;  // 00

		// override (bhkCharacterState)
		hkpCharacterStateType GetType() const override;                               // 03 - { return kFlying; }
		void                  Unk_08(bhkCharacterController* a_controller) override;  // 08
	};
	static_assert(sizeof(bhkCharacterStateFlying) == 0x10);
}
