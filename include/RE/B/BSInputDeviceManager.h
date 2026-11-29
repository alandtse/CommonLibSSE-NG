#pragma once

#include "RE/B/BSFixedString.h"
#ifdef ENABLE_SKYRIM_VR
#	include "RE/B/BSOpenVR.h"
#endif
#include "RE/B/BSTEvent.h"
#include "RE/B/BSTSingleton.h"
#include "RE/I/InputDevices.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSIInputDevice;
	class BSInputDevice;
	class BSPCGamepadDeviceDelegate;
	class BSPCGamepadDeviceHandler;
	class BSTrackedControllerDevice;
	class BSWin32KeyboardDevice;
	class BSWin32MouseDevice;
	class BSWin32VirtualKeyboardDevice;
	class InputEvent;
	struct BSRemoteGamepadEvent;

	class BSInputDeviceManager :
		public BSTEventSource<InputEvent*>,           // 00
		public BSTSingletonSDM<BSInputDeviceManager>  // 58
	{
	public:
		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                         \
	bool                                 queuedGamepadEnableValue{ false }; /* 00 */ \
	bool                                 valueQueued{ false };              /* 01 */ \
	bool                                 pollingEnabled{ false };           /* 02 */ \
	std::uint8_t                         pad03;                             /* 03 */ \
	std::uint32_t                        pad04;                             /* 04 */ \
	BSTEventSource<BSRemoteGamepadEvent> remoteGamepadEventSource;          /* 08 */ \
	std::uint8_t                         unk60;                             /* 60 */ \
	std::uint8_t                         unk61;                             /* 61 */ \
	std::uint16_t                        unk62;                             /* 62 */ \
	std::uint32_t                        unk64;                             /* 64 */ \
	std::uint64_t                        unk68;                             /* 68 */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x70);

		static BSInputDeviceManager* GetSingleton();

		bool                          GetButtonNameFromID(INPUT_DEVICE a_device, std::int32_t a_id, BSFixedString& a_buttonName) const;
		BSPCGamepadDeviceDelegate*    GetGamepad();
		BSPCGamepadDeviceHandler*     GetGamepadHandler();
		BSWin32KeyboardDevice*        GetKeyboard();
		BSWin32MouseDevice*           GetMouse();
		BSTrackedControllerDevice*    GetVRControllerRight();
		BSTrackedControllerDevice*    GetVRControllerLeft();
		BSWin32VirtualKeyboardDevice* GetVirtualKeyboard();
		bool                          IsGamepadConnected();
		bool                          IsGamepadEnabled();
		bool                          IsMouseBackground();
		bool                          GetDeviceButtonNameFromID(INPUT_DEVICE a_device, std::uint32_t a_key, BSFixedString& a_mapping);
		bool                          GetDeviceKeyCodeFromID(INPUT_DEVICE a_device, std::uint32_t a_key, std::uint32_t& a_outKeyCode);
		void                          ProcessGamepadEnabledChange();
		void                          ReinitializeMouse(bool a_backgroundMouse);
		void                          CreateInputDevices();
		void                          ResetInputDevices();
		void                          DestroyInputDevices();
		void                          PollInputDevices(float a_secsSinceLastFrame);
		void                          RefreshVRControllerDevices();

		[[nodiscard]] std::span<BSIInputDevice*> GetDevices() noexcept { return { std::addressof(devices[0]), INPUT_DEVICES::Total() }; }

		RUNTIME_MEMBER_ACCESSOR_VERSIONED(RUNTIME_DATA, GetRuntimeData, SKSE::RUNTIME_SSE_1_7_99, 0x80, 0xB8, 0x90);
		// members
		std::uint8_t  pad59;  // 59
		std::uint16_t pad5A;  // 5A
		std::uint32_t pad5C;  // 5C
#if defined(EXCLUSIVE_SKYRIM_VR)
		BSIInputDevice* devices[10];  // 60
		std::uint64_t   unkB0;        // B0
		RUNTIME_DATA_CONTENT;         // B8
#else
		// 4 on SE and AE before 1.7.99, 6 on AE 1.7.99+, 10 on VR; use GetDevices()
		BSIInputDevice* devices[4];  // 60
#endif
	};
	STATIC_ASSERT_SIZE(BSInputDeviceManager, 0x80, 0x80, 0x128, 0x80);
}
#undef RUNTIME_DATA_CONTENT
