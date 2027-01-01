#pragma once

#include "REL/RuntimeDataAccessors.h"

#include "RE/B/BSTEvent.h"
#include "RE/I/InputEvent.h"

#include "RE/H/HeldStateHandler.h"

namespace RE
{
	class Setting;

	struct AttackBlockHandler : public HeldStateHandler
	{
	public:
		inline static constexpr auto RTTI = RTTI_AttackBlockHandler;
		inline static constexpr auto VTABLE = VTABLE_AttackBlockHandler;

		enum class AttackType : std::uint32_t
		{
			kNone = 0,
			kLeft = 1,
			kRight = 2,
			kDual = 3
		};

		~AttackBlockHandler() override;  // 00

		// override (PlayerInputHandler)
		bool CanProcess(InputEvent* a_event) override;  // 01
#ifdef EXCLUSIVE_SKYRIM_VR
		void ProcessButton(ButtonEvent* a_event, PlayerControlsData* a_data) override;  // 06
		void UpdateHeldStateActive(const ButtonEvent* a_event) override;                // 07
		void SetHeldStateActive(bool a_flag) override;                                  // 08
#endif

#define ATTACK_BLOCK_RUNTIME_DATA_CONTENT      \
	std::uint64_t heldTimeMs; /* 18, 60, 58 */ \
	BSFixedString controlID;  /* 20, 68, 60 */

#define ATTACK_BLOCK_ATTACK_DATA_CONTENT        \
	AttackType    attackType;  /* 28, 70, 9C */ \
	std::uint32_t attackCount; /* 2C, 74, A0 */

// The delay settings point at the power bash pair after a dual attack or a right-hand bash.
#define ATTACK_BLOCK_STATE_DATA_CONTENT                        \
	Setting*      initialPowerAttackDelay;    /* 30, 78, A8 */ \
	Setting*      subsequentPowerAttackDelay; /* 38, 80, B0 */ \
	bool          ignore;                     /* 40, 88, B8 */ \
	bool          unk41;                      /* 41, 89, B9 */ \
	bool          heldLeft;                   /* 42, 8A, BA */ \
	bool          heldRight;                  /* 43, 8B, BB */ \
	std::uint32_t unk44;                      /* 44, 8C, BC */

#if defined(ENABLE_SKYRIM_AE) || defined(SKYRIM_CROSS_VR)
		struct AE1799_GESTURE_DATA
		{
			BSFixedString gestureEngageLL;     // 18
			BSFixedString gestureEngageLR;     // 20
			BSFixedString gestureEngageRL;     // 28
			BSFixedString gestureEngageRR;     // 30
			BSFixedString gesturePunchLeft;    // 38
			BSFixedString gesturePunchRight;   // 40
			BSFixedString gestureRaiseShield;  // 48
			BSFixedString gestureDropShield;   // 50
		};
		static_assert(sizeof(AE1799_GESTURE_DATA) == 0x40);

		// offsets are SE, VR, AE 1.7.99+
		struct RUNTIME_DATA
		{
			ATTACK_BLOCK_RUNTIME_DATA_CONTENT
		};

		struct ATTACK_DATA
		{
			ATTACK_BLOCK_ATTACK_DATA_CONTENT
		};

		struct STATE_DATA
		{
			ATTACK_BLOCK_STATE_DATA_CONTENT
		};

		RUNTIME_DATA_ACCESSOR_VERSIONED_OPTIONAL_EX(AE1799_GESTURE_DATA, GetAe1799GestureData, SKSE::RUNTIME_SSE_1_7_99, 0x18);
		RUNTIME_MEMBER_ACCESSOR_VERSIONED(RUNTIME_DATA, GetRuntimeData, SKSE::RUNTIME_SSE_1_7_99, 0x18, 0x60, 0x58);
		RUNTIME_MEMBER_ACCESSOR_VERSIONED(ATTACK_DATA, GetAttackData, SKSE::RUNTIME_SSE_1_7_99, 0x28, 0x70, 0x9C);
		RUNTIME_MEMBER_ACCESSOR_VERSIONED(STATE_DATA, GetStateData, SKSE::RUNTIME_SSE_1_7_99, 0x30, 0x78, 0xA8);

	private:
		std::uint8_t _pad18[0xA8];  // 18
#else
	public:
		// members
		ATTACK_BLOCK_RUNTIME_DATA_CONTENT
		ATTACK_BLOCK_ATTACK_DATA_CONTENT
		ATTACK_BLOCK_STATE_DATA_CONTENT
#endif
	};
	STATIC_ASSERT_SIZE(AttackBlockHandler, 0x48, 0xC0, 0x90, SIZE_UNDEFINED, 0xC0);
}
#undef ATTACK_BLOCK_RUNTIME_DATA_CONTENT
#undef ATTACK_BLOCK_ATTACK_DATA_CONTENT
#undef ATTACK_BLOCK_STATE_DATA_CONTENT
