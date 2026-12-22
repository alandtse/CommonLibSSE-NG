#pragma once

#include "RE/B/bhkCharacterState.h"

namespace RE
{
	class bhkCharacterController;
	class bhkCharacterStateJumping : public bhkCharacterState
	{
	public:
		inline static constexpr auto RTTI = RTTI_bhkCharacterStateJumping;
		inline static constexpr auto VTABLE = VTABLE_bhkCharacterStateJumping;

		~bhkCharacterStateJumping() override;  // 00

		// override (bhkCharacterState)
		hkpCharacterStateType GetType() const override;                               // 03 - { return kJumping; }
		void                  Unk_08(bhkCharacterController* a_controller) override;  // 08
	};
	static_assert(sizeof(bhkCharacterStateJumping) == 0x10);
}
