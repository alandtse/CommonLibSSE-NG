#pragma once

#include "RE/B/BSResourceHandle.h"
#include "RE/B/BSSoundHandle.h"
#include "RE/B/BSTEvent.h"
#include "RE/I/IMenu.h"
#include "RE/M/MenuEventHandler.h"
#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPoint3.h"
#include "RE/T/TESObjectREFR.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class MenuOpenCloseEvent;
	class NiAVObject;
	class NiControllerManager;
	class NiControllerSequence;

	// menuDepth = 3
	// flags = kPausesGame | kDisablePauseMenu | kRequiresUpdate
	// context = kLockpicking
	class LockpickingMenu :
		public IMenu,  // 00
#ifndef SKYRIM_CROSS_VR
		public MenuEventHandler,                 // 30
		public BSTEventSink<MenuOpenCloseEvent>  // 40
#else
		public MenuEventHandler  // 30
#endif
	{
	public:
		inline static constexpr auto      RTTI = RTTI_LockpickingMenu;
		inline static constexpr auto      VTABLE = VTABLE_LockpickingMenu;
		constexpr static std::string_view MENU_NAME = "Lockpicking Menu";

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                            \
	ModelDBHandle         lockpickShiv;        /* 00 */ \
	ModelDBHandle         pickModel;           /* 08 */ \
	NiMatrix3             pickRotation;        /* 10 */ \
	NiPoint3              lockRotCenter;       /* 34 */ \
	NiControllerManager*  lockController;      /* 40 */ \
	NiControllerSequence* lockIntro;           /* 48 */ \
	NiControllerSequence* lockRotate;          /* 50 */ \
	NiControllerManager*  pickController;      /* 58 */ \
	NiControllerSequence* pickIntro;           /* 60 */ \
	NiControllerSequence* pickDamage;          /* 68 */ \
	NiControllerSequence* pickBreak;           /* 70 */ \
	NiControllerSequence* currentPickSequence; /* 78 */ \
	float                 pickKeyTime;         /* 80 */ \
	std::uint32_t         unk0CC;              /* 84 */ \
	NiControllerSequence* currentLockSequence; /* 88 */ \
	float                 lockKeyTime;         /* 90 */ \
	float                 pickAngle;           /* 94 */ \
	float                 lockAngle;           /* 98 */ \
	float                 damagePickAngle;     /* 9C */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0xA0);

		// 1.7.99 inserts AE1799_RUNTIME_DATA ahead of these members
		struct RUNTIME_DATA2
		{
#define RUNTIME_DATA2_CONTENT                  \
	float         pickBreakSeconds;   /* 00 */ \
	BSSoundHandle pickTensionSound;   /* 04 */ \
	float         unk0F8;             /* 10 */ \
	float         sweetSpotAngle;     /* 14 */ \
	float         partialPickAngle;   /* 18 */ \
	std::uint32_t numBrokenPicks;     /* 1C */ \
	bool          init3DElements;     /* 20 */ \
	bool          animating;          /* 21 */ \
	bool          unk10A;             /* 22 */ \
	bool          menuCleared;        /* 23 */ \
	bool          animationFinished;  /* 24 */ \
	bool          isLockpickingCrime; /* 25 */ \
	std::uint8_t  unk10E;             /* 26 */ \
	std::uint8_t  pad10F;             /* 27 */

			RUNTIME_DATA2_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA2) == 0x28);

#ifdef ENABLE_SKYRIM_AE
#	pragma pack(push, 4)
		struct AE1799_RUNTIME_DATA
		{
			std::uint64_t unkE8;  // E8
			std::uint32_t unkF0;  // F0
			std::uint16_t unkF4;  // F4
			std::uint8_t  unkF6;  // F6
			std::uint8_t  padF7;  // F7
			std::uint32_t unkF8;  // F8
		};
#	pragma pack(pop)
		static_assert(sizeof(AE1799_RUNTIME_DATA) == 0x14);

		RUNTIME_DATA_ACCESSOR_VERSIONED_OPTIONAL_EX(AE1799_RUNTIME_DATA, GetAe1799RuntimeData, SKSE::RUNTIME_SSE_1_7_99, 0xE8);
#endif

		[[nodiscard]] inline RUNTIME_DATA2& GetRuntimeData2() noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA2>(this, REL::VersionShift(0xE8, 0x14, SKSE::RUNTIME_SSE_1_7_99), 0xF8);
		}

		[[nodiscard]] inline const RUNTIME_DATA2& GetRuntimeData2() const noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA2>(this, REL::VersionShift(0xE8, 0x14, SKSE::RUNTIME_SSE_1_7_99), 0xF8);
		}

		~LockpickingMenu() override;  // 00

		// override (IMenu)
		UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 04
#ifdef EXCLUSIVE_SKYRIM_VR
		void PostDisplay() override;  // 06
#endif

		// override (MenuEventHandler)
		bool CanProcess(InputEvent* a_event) override;  // 01
#ifdef EXCLUSIVE_SKYRIM_VR
		bool ProcessVrWandTouchpadPosition(VrWandTouchpadPositionEvent* a_event) override;  // 03
		bool ProcessThumbstick(ThumbstickEvent* a_event) override;                          // 06
		bool ProcessMouseMove(MouseMoveEvent* a_event) override;                            // 07
		bool ProcessButton(ButtonEvent* a_event) override;                                  // 08
#endif

#ifndef SKYRIM_CROSS_VR
		// override (BSTEventSink<MenuOpenCloseEvent>)
		BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent* a_event, BSTEventSource<MenuOpenCloseEvent>* a_eventSource) override;  // 01
#endif

		[[nodiscard]] static TESObjectREFRPtr GetTargetReference();
		[[nodiscard]] static std::int32_t     GetCurrentLockDifficulty();

		static void OpenMenu(TESObjectREFR* a_target);  // a_ref must be locked and player must have lockpicks

		RUNTIME_CAST_ACCESSOR(MenuEventHandler, AsMenuEventHandler, 0x30, 0x40);
#ifndef SKYRIM_CROSS_VR
		RUNTIME_CAST_ACCESSOR(BSTEventSink<MenuOpenCloseEvent>, AsMenuOpenCloseEventSink, 0x40, 0x50);
#endif

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x48, 0x58);
		// members
#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;  // 48, 58
#	ifndef ENABLE_SKYRIM_AE
		RUNTIME_DATA2_CONTENT;  // E8, F8
#	endif
#endif
	};
	STATIC_ASSERT_SIZE(LockpickingMenu, 0x110, 0xE8, 0x120, 0x40, 0xE8);
}
#undef RUNTIME_DATA_CONTENT
#undef RUNTIME_DATA2_CONTENT
