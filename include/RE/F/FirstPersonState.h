#pragma once

#include "RE/N/NiPoint3.h"
#include "RE/P/PlayerInputHandler.h"
#include "RE/T/TESCameraState.h"

#include "REL/Common.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class NiNode;

	class FirstPersonState :
		public TESCameraState,     // 00
		public PlayerInputHandler  // 20
	{
	public:
		inline static constexpr auto RTTI = RTTI_FirstPersonState;
		inline static constexpr auto VTABLE = VTABLE_FirstPersonState;

		~FirstPersonState() override;  // 00

		// override (TESCameraState)
		void Begin() override;  // 01
		void End() override;    // 02
#if defined(EXCLUSIVE_SKYRIM_FLAT)
		// Function doesn't exist in SE/AE-only builds
#elif defined(EXCLUSIVE_SKYRIM_VR)
		void         Unk_03() override;             // 03 - VR only
#else
		void Unk_03();  // 03 - Multi-runtime
#endif
#ifndef SKYRIM_CROSS_VR
		void Update(BSTSmartPointer<TESCameraState>& a_nextState) override;  // 03/04
		void GetRotation(NiQuaternion& a_rotation) override;                 // 04/05
		void GetTranslation(NiPoint3& a_translation) override;               // 05/06
		void SaveGame(BGSSaveFormBuffer* a_buf) override;                    // 06/07
		void LoadGame(BGSLoadFormBuffer* a_buf) override;                    // 07/08
		void Revert(BGSLoadFormBuffer* a_buf) override;                      // 08/09
#endif

		// override (PlayerInputHandler)
		bool CanProcess(InputEvent* a_event) override;  // 01
#ifdef EXCLUSIVE_SKYRIM_VR
		void ProcessButton(ButtonEvent* a_event, PlayerControlsData* a_movementData) override;  // 06
#endif

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                               \
	float         unk7C;               /* 7C, AE1799 80 */ \
	std::uint32_t unk80;               /* 80, AE1799 84 */ \
	bool          cameraOverride;      /* 84, AE1799 88 */ \
	bool          cameraPitchOverride; /* 85, AE1799 89 */ \
	bool          unk86;               /* 86, AE1799 8A */ \
	bool          unk87;               /* 87, AE1799 8B */ \
	bool          unk88;               /* 88, AE1799 8C */ \
	std::uint8_t  pad89[3];            /* 89, AE1799 8D */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x10);

		// 1.7.99 inserts four bytes at 0x7C
		RUNTIME_DATA_ACCESSOR_VERSIONED(RUNTIME_DATA, SKSE::RUNTIME_SSE_1_7_99, 0x7C, 0x80);

		// members
		NiPoint3      lastPosition;             // 30
		NiPoint3      lastFrameSpringVelocity;  // 3C
		NiPoint3      dampeningOffset;          // 48
		std::uint32_t pad54;                    // 54
		NiAVObject*   firstPersonCameraObj;     // 58
		NiNode*       firstPersonFOVControl;    // 60
		float         sittingRotation;          // 68
		float         unk6C;                    // 6C
		float         unk70;                    // 70
		float         currentPitchOffset;       // 74 - [-100, 100]
		float         targetPitchOffset;        // 78 - [-100, 100]
#ifndef ENABLE_SKYRIM_AE
		RUNTIME_DATA_CONTENT;  // 7C
#else
		std::uint8_t runtimeDataPlaceholder[0x14];  // 7C
#endif
	};
	STATIC_ASSERT_SIZE(FirstPersonState, 0x90);
}
#undef RUNTIME_DATA_CONTENT
