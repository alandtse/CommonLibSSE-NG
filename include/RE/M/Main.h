#pragma once

#include "RE/B/BSTEvent.h"
#include "RE/B/BSTMessageQueue.h"
#include "RE/N/NiRefObject.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/S/ScrapHeap.h"

#include "REL/RuntimeDataAccessors.h"
#include "REX/W32/BASE.h"

namespace RE
{
	class NiNode;
	class NiCamera;
	class SceneGraph;
	class ScrapHeap;
	struct BSGamerProfileEvent;
	struct BSPackedTask;
	struct PositionPlayerEvent;

	struct BSPackedTaskQueue
	{
	public:
		using UnpackFunc_t = void(const BSPackedTask*);

		struct Semaphore
		{
		public:
			// members
			void*         handle;    // 00
			std::uint32_t size;      // 08
			std::uint32_t capacity;  // 0C
		};
		static_assert(sizeof(Semaphore) == 0x10);

		// members
		BSTCommonScrapHeapMessageQueue<BSPackedTask> queue;       // 00
		mutable Semaphore                            semaphore;   // 28
		UnpackFunc_t*                                unpackFunc;  // 38
	};
	static_assert(sizeof(BSPackedTaskQueue) == 0x40);

	struct BSSaveDataSystemUtilityImage
	{
	public:
		// members
		std::uint32_t size;    // 00
		std::uint32_t width;   // 04
		std::uint32_t height;  // 08
		std::uint32_t pad0C;   // 0C
		char*         buffer;  // 10
	};
	static_assert(sizeof(BSSaveDataSystemUtilityImage) == 0x18);

	class Main :
#if defined(EXCLUSIVE_SKYRIM_FLAT)
		public BSTEventSink<PositionPlayerEvent>,  // 00
		public BSTEventSink<BSGamerProfileEvent>   // 08
#else
		public BSTEventSink<PositionPlayerEvent>  // 00
#endif
	{
	public:
		inline static constexpr auto RTTI = RTTI_Main;
		inline static constexpr auto VTABLE = VTABLE_Main;

		~Main() override;  // 00

		// override (BSTEventSink<PositionPlayerEvent>)
		BSEventNotifyControl ProcessEvent(const PositionPlayerEvent* a_event, BSTEventSource<PositionPlayerEvent>* a_eventSource) override;  // 01 - { return BSEventNotifyControl::kContinue; }

#if defined(EXCLUSIVE_SKYRIM_FLAT)
		// override (BSTEventSink<BSGamerProfileEvent>)
		BSEventNotifyControl ProcessEvent(const BSGamerProfileEvent* a_event, BSTEventSource<BSGamerProfileEvent>* a_eventSource) override;  // 01
#endif
		static Main* GetSingleton();

		static float       QFrameAnimTime();
		static NiCamera*   WorldRootCamera();
		static SceneGraph* WorldRootNode();
		static void        RenderWorld(bool a_unk);

		bool IsRoomVisible(NiNode* a_room);
		void SetActive(bool a_active);

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT       \
	bool quitGame;        /* 00 */ \
	bool resetGame;       /* 01 */ \
	bool fullReset;       /* 02 */ \
	bool gameActive;      /* 03 */ \
	bool onIdle;          /* 04 */ \
	bool reloadContent;   /* 05 */ \
	bool freezeTime;      /* 06 */ \
	bool freezeNextFrame; /* 07 */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x08);

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x10, 0x08);

		struct MAIN_RUNTIME_DATA
		{
#define MAIN_RUNTIME_DATA_CONTENT                          \
	REX::W32::HWND      wnd;                     /* 000 */ \
	REX::W32::HINSTANCE instance;                /* 008 */ \
	std::uint32_t       threadID;                /* 010 */ \
	std::uint32_t       unk02C;                  /* 014 */ \
	std::uint64_t       unk030;                  /* 018 */ \
	ScrapHeap           packedTaskHeap;          /* 020 */ \
	BSPackedTaskQueue   taskQueue;               /* 0B0 */ \
	ScrapHeap           secondaryPackedTaskHeap; /* 0F0 */ \
	BSPackedTaskQueue   secondaryTaskQueue;      /* 180 */

			MAIN_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(MAIN_RUNTIME_DATA) == 0x1C0);

		struct SAVE_RUNTIME_DATA
		{
#define SAVE_RUNTIME_DATA_CONTENT                                      \
	std::uint8_t                 unk1D8;                      /* 00 */ \
	std::uint8_t                 unk1D9;                      /* 01 */ \
	std::uint16_t                unk1DA;                      /* 02 */ \
	std::uint32_t                unk1DC;                      /* 04 */ \
	BSSaveDataSystemUtilityImage saveDataBackgroundImages[3]; /* 08 */ \
	BSSaveDataSystemUtilityImage saveDataIconImages[3];       /* 50 */

			SAVE_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(SAVE_RUNTIME_DATA) == 0x98);

		RUNTIME_DATA_ACCESSOR_EX(MAIN_RUNTIME_DATA, GetMainRuntimeData, 0x18, 0x10);
		RUNTIME_DATA_ACCESSOR_EX(SAVE_RUNTIME_DATA, GetSaveRuntimeData, 0x1D8, 0x1E0);

		// members
#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;       // 10, 08
		MAIN_RUNTIME_DATA_CONTENT;  // 18, 10
#	ifdef EXCLUSIVE_SKYRIM_VR
		NiPointer<NiRefObject> unkVr1D0[2];  // 1D0
#	endif
		SAVE_RUNTIME_DATA_CONTENT;  // 1D8, 1E0
#endif
	};
	STATIC_ASSERT_SIZE(Main, 0x270, 0x270, 0x278, 0x8);
}
#undef RUNTIME_DATA_CONTENT
#undef MAIN_RUNTIME_DATA_CONTENT
#undef SAVE_RUNTIME_DATA_CONTENT
