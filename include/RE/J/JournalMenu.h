#pragma once

#include "RE/B/BSTEvent.h"
#include "RE/I/IMenu.h"
#include "RE/J/Journal_QuestsTab.h"
#include "RE/J/Journal_StatsTab.h"
#include "RE/J/Journal_SystemTab.h"
#include "RE/M/MenuEventHandler.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSSystemEvent;

	// menuDepth = 5
	// flags = kPausesGame | kUsesMenuContext | kFreezeFrameBackground | kRequiresUpdate | kTopmostRenderedMenu | kUpdateUsesCursor | kAllowSaving
	// kDisablePauseMenu if game load prevented
	// context = kJournal
	class JournalMenu :
		public IMenu,  // 00
#ifndef SKYRIM_CROSS_VR
		public MenuEventHandler,            // 30
		public BSTEventSink<BSSystemEvent>  // 40
#else
		public MenuEventHandler  // 30
#endif
	{
	public:
		inline static constexpr auto      RTTI = RTTI_JournalMenu;
		inline static constexpr auto      VTABLE = VTABLE_JournalMenu;
		constexpr static std::string_view MENU_NAME = "Journal Menu";

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT              \
	Journal_QuestsTab questsTab; /* 00 */ \
	Journal_StatsTab  statsTab;  /* 38 */ \
	Journal_SystemTab systemTab; /* 50 */ \
	std::uint64_t     unkD0;     /* 88 */ \
	std::uint64_t     unkD8;     /* 90 */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x98);

		// VR narrows unkE0 and appends to it
		struct VR_TAIL_DATA
		{
#define VR_TAIL_DATA_CONTENT       \
	std::uint16_t unkE0;  /* 00 */ \
	std::uint16_t padF2;  /* 02 */ \
	std::uint32_t unkF4;  /* 04 */ \
	std::uint32_t unkF8;  /* 08 */ \
	std::uint32_t unkFC;  /* 0C */ \
	std::uint32_t unk100; /* 10 */ \
	std::uint32_t unk104; /* 14 */

			VR_TAIL_DATA_CONTENT
		};
		static_assert(sizeof(VR_TAIL_DATA) == 0x18);

		~JournalMenu() override;  // 00

		// override (IMenu)
		void               Accept(CallbackProcessor* a_processor) override;                       // 01
		UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                         // 04
		void               AdvanceMovie(float a_interval, std::uint32_t a_currentTime) override;  // 05
		void               PostDisplay() override;                                                // 06
#ifdef EXCLUSIVE_SKYRIM_VR
		void ResetOnShow() override;  // 0A
#endif

		// override (MenuEventHandler)
		bool CanProcess(InputEvent* a_event) override;  // 01
#ifdef EXCLUSIVE_SKYRIM_VR
		bool ProcessVrWandTouchpadSwipe(VrWandTouchpadSwipeEvent* a_event) override;        // 02
		bool ProcessVrWandTouchpadPosition(VrWandTouchpadPositionEvent* a_event) override;  // 03
		bool ProcessThumbstick(ThumbstickEvent* a_event) override;                          // 06
		bool ProcessButton(ButtonEvent* a_event) override;                                  // 08
#endif

#ifndef SKYRIM_CROSS_VR
		// override (BSTEventSink<BSSystemEvent>)
		BSEventNotifyControl ProcessEvent(const BSSystemEvent* a_event, BSTEventSource<BSSystemEvent>* a_eventSource) override;  // 01
#endif

		RUNTIME_CAST_ACCESSOR(MenuEventHandler, AsMenuEventHandler, 0x30, 0x40);
		RUNTIME_CAST_ACCESSOR(BSTEventSink<BSSystemEvent>, AsBSSystemEventSink, 0x40, 0x50);

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x48, 0x58);
		SE_ONLY_POINTER_ACCESSOR(std::uint64_t, GetUnkE0, 0xE0);
		VR_ONLY_POINTER_ACCESSOR(VR_TAIL_DATA, GetVRTailData, 0xF0);
		// members
#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;  // 48, 58
#	ifdef EXCLUSIVE_SKYRIM_VR
		VR_TAIL_DATA_CONTENT;  // F0
#	else
		std::uint64_t unkE0;  // E0
#	endif
#endif
	};
	STATIC_ASSERT_SIZE(JournalMenu, 0xE8, 0xE8, 0x108, 0x40);
}
#undef RUNTIME_DATA_CONTENT
#undef VR_TAIL_DATA_CONTENT
