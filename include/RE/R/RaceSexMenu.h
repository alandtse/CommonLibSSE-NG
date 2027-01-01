#pragma once

#include "RE/B/BGSHeadPart.h"
#include "RE/B/BSTArray.h"
#include "RE/I/IMenu.h"
#include "RE/M/MenuEventHandler.h"
#include "RE/R/RaceSexCamera.h"
#include "RE/S/Sexes.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class TESRace;

	// menuDepth = 3
	// flags = kPausesGame | kUsesMenuContext | kRequiresUpdate | kTopmostRenderedMenu | kUpdateUsesCursor
	// context = kItemMenu
	class RaceSexMenu :
#ifndef SKYRIM_CROSS_VR
		public IMenu,            // 00
		public MenuEventHandler  // 30, 40
#else
		public IMenu           // 00
#endif
	{
	public:
		inline static constexpr auto      RTTI = RTTI_RaceSexMenu;
		inline static constexpr auto      VTABLE = VTABLE_RaceSexMenu;
		constexpr static std::string_view MENU_NAME = "RaceSex Menu";

		// RaceSexMenu::RUNTIME_DATA::sliderData element. No RTTI (POD); verified
		// against SkyrimSE.exe: sizeof 0x138, index at +0x124, +0x130 is float
		// (not uint32) with a ~FLT_MAX sentinel for "unset".
		struct MorphSlider
		{
			enum
			{
				kTypeHeadPart = 0,
				kTypeMorph,
				kTypeDoubleMorph,
				kTypePreset,
				kTypeTintingMask,
				kTypeHairColorPreset,
				kTypeUnk6,
				kTypeUnused7,
				kTypeMask,
				kTypeMaskColor,
				kTypeFaceDetails
			};

			float         min;                // 000
			float         max;                // 004
			float         position;           // 008
			float         interval;           // 00C
			std::uint32_t filterFlag;         // 010
			std::uint32_t type;               // 014
			const char*   text;               // 018
			char          callbackName[260];  // 020
			std::uint32_t index;              // 124 - index into the associated head-part list
			std::uint32_t sliderID;           // 128
			std::uint32_t unk12C;             // 12C
			float         value;              // 130 - selected value; ~FLT_MAX sentinel when unset
			std::uint8_t  unk134;             // 134
			std::uint8_t  pad135[3];          // 135
		};
		static_assert(sizeof(MorphSlider) == 0x138);

		// One race+sex slider set. Stride 0x28 verified against SkyrimSE.exe.
		struct RaceAndSliderSet
		{
			TESRace*              race;         // 00
			BSTArray<MorphSlider> sliders;      // 08
			bool                  initialized;  // 20
			std::uint8_t          modified;     // 21 - set to 1 after any slider in this set is changed
			std::uint16_t         pad22;        // 22
			std::uint32_t         pad24;        // 24
		};
		static_assert(sizeof(RaceAndSliderSet) == 0x28);

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                                  \
	BSTArray<BGSHeadPart*>            headParts[7];    /* 000 */                              \
	RaceSexCamera                     camera;          /* 0A8 */                              \
	BSTArray<RaceAndSliderSet>        sliderData[2];   /* 100 */                              \
	BSTArray<void*>                   unk170;          /* 130 */                              \
	std::uint32_t                     currentRace;     /* 148 - index into sliderData[sex] */ \
	std::uint32_t                     headPresetIndex; /* 14C */                              \
	std::uint32_t                     unk190;          /* 150 */                              \
	std::uint32_t                     unk194;          /* 154 */                              \
	REX::TEnumSet<SEX, std::uint32_t> sex;             /* 158 */                              \
	std::uint16_t                     unk19C;          /* 15C */                              \
	std::uint8_t                      unk19E;          /* 15E */                              \
	std::uint8_t                      unk19F;          /* 15F */                              \
	std::uint8_t                      unk1A0;          /* 160 */                              \
	std::uint8_t                      unk1A1;          /* 161 */                              \
	std::uint16_t                     unk1A2;          /* 162 */                              \
	std::uint32_t                     unk1A4;          /* 164 */
            RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x168);

		// Skyrim VR omits the embedded RaceSexCamera. The runtime data still
		// begins at +0x50, but fields after headParts are 0x58 bytes earlier,
		// and VR also has no counterpart of unk19F.
		struct VR_RUNTIME_DATA
		{
#define VR_RUNTIME_DATA_CONTENT                                                               \
	BSTArray<BGSHeadPart*>            headParts[7];    /* 000 */                              \
	BSTArray<RaceAndSliderSet>        sliderData[2];   /* 0A8 */                              \
	BSTArray<void*>                   unk170;          /* 0D8 */                              \
	std::uint32_t                     currentRace;     /* 0F0 - index into sliderData[sex] */ \
	std::uint32_t                     headPresetIndex; /* 0F4 */                              \
	std::uint32_t                     unk190;          /* 0F8 */                              \
	std::uint32_t                     unk194;          /* 0FC */                              \
	REX::TEnumSet<SEX, std::uint32_t> sex;             /* 100 */                              \
	std::uint16_t                     unk19C;          /* 104 */                              \
	std::uint8_t                      unk19E;          /* 106 */                              \
	std::uint8_t                      unk1A0;          /* 107 */                              \
	std::uint8_t                      unk1A1;          /* 108 */                              \
	std::uint8_t                      unk1A2;          /* 109 */                              \
	std::uint8_t                      unk1A3;          /* 10A */                              \
	std::uint8_t                      unk1A4;          /* 10B */                              \
	std::uint8_t                      unk1A5;          /* 10C */                              \
	std::uint8_t                      unk15D;          /* 10D */                              \
	std::uint8_t                      pad10E[2];       /* 10E */
            VR_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(VR_RUNTIME_DATA) == 0x110);
		static_assert(offsetof(VR_RUNTIME_DATA, sliderData) == 0xA8);
		static_assert(offsetof(VR_RUNTIME_DATA, currentRace) == 0xF0);
		static_assert(offsetof(VR_RUNTIME_DATA, sex) == 0x100);

		~RaceSexMenu() override;  // 00

		// override (IMenu)
		void               Accept(CallbackProcessor* a_processor) override;                       // 01
		void               PostCreate() override;                                                 // 02
		UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                         // 04
		void               AdvanceMovie(float a_interval, std::uint32_t a_currentTime) override;  // 05

		// override (MenuEventHandler)
#ifndef SKYRIM_CROSS_VR
		bool CanProcess(InputEvent* a_event) override;  // 01
#endif
#ifdef EXCLUSIVE_SKYRIM_VR
		bool ProcessVrWandTouchpadPosition(VrWandTouchpadPositionEvent* a_event) override;  // 03
		bool ProcessThumbstick(ThumbstickEvent* a_event) override;                          // 06
		bool ProcessMouseMove(MouseMoveEvent* a_event) override;                            // 07
		bool ProcessButton(ButtonEvent* a_event) override;                                  // 08
#endif

#ifndef SKYRIM_CROSS_VR
		RUNTIME_CAST_ACCESSOR(MenuEventHandler, AsMenuEventHandler, 0x30, 0x40);
#endif

		SE_ONLY_POINTER_ACCESSOR(RUNTIME_DATA, GetRuntimeData, 0x40);
		VR_RUNTIME_DATA_ACCESSOR(VR_RUNTIME_DATA, GetVRRuntimeData, 0x50);
		void ChangeName(const char* a_name);

		// members
#ifdef EXCLUSIVE_SKYRIM_VR
		VR_RUNTIME_DATA_CONTENT;  // 50
#elif !defined(SKYRIM_CROSS_VR)
		RUNTIME_DATA_CONTENT;  // 40
#endif
	};
	STATIC_ASSERT_SIZE(RaceSexMenu, 0x1A8, 0x1A8, 0x160, 0x30, 0x1A8);
#ifdef EXCLUSIVE_SKYRIM_VR
	static_assert(offsetof(RaceSexMenu, sliderData) == 0xF8);
	static_assert(offsetof(RaceSexMenu, currentRace) == 0x140);
	static_assert(offsetof(RaceSexMenu, sex) == 0x150);
#endif
}
#undef RUNTIME_DATA_CONTENT
#undef VR_RUNTIME_DATA_CONTENT
