#pragma once

#include "RE/B/BSResourceHandle.h"
#include "RE/I/IMenu.h"
#include "RE/M/MenuEventHandler.h"
#include "RE/N/NiColor.h"
#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPoint3.h"
#include "RE/S/SimpleAnimationGraphManagerHolder.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSFadeNode;
	class BSLightingShaderProperty;
	class NiAVObject;
	class NiControllerManager;
	class NiControllerSequence;

	struct ImageSpaceBaseData;

	// menuDepth = 8
	// flags = kDisablePauseMenu | kAllowSaving | kDontHideCursorWhenTopmost
	// context = kNone
	class MistMenu :
#ifndef SKYRIM_CROSS_VR
		public IMenu,                              // 00
		public SimpleAnimationGraphManagerHolder,  // 30, 40
		public MenuEventHandler                    // 48, 58
#else
		public IMenu                            // 00
#endif
	{
	public:
		inline static constexpr auto      RTTI = RTTI_MistMenu;
		inline static constexpr auto      VTABLE = VTABLE_MistMenu;
		constexpr static std::string_view MENU_NAME = "Mist Menu";

		struct Colors
		{
			enum Color
			{
				kXNeg,
				kXPos,
				kYNeg,
				kYPos,
				kZNeg,
				kZPos,

				kTotal
			};
		};

#pragma pack(push, 4)
		// VR offsets are +0x20
		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                                    \
	std::uint32_t                   unk0A0;                /* 0A0 */                            \
	std::uint32_t                   unk0A4;                /* 0A4 */                            \
	std::uint64_t                   unk0A8;                /* 0A8 */                            \
	NiPointer<NiNode>               mistModel;             /* 0B0 */                            \
	ModelDBHandle                   mistModelDBHandle;     /* 0B8 */                            \
	ModelDBHandle                   loadScreenModelHandle; /* 0C0 */                            \
	NiPointer<BSFadeNode>           cameraPath;            /* 0C8 - parent of cameraPathNode */ \
	NiPointer<NiNode>               cameraPathNode;        /* 0D0 */                            \
	NiPointer<NiControllerSequence> cameraPathSequence;    /* 0D8 */                            \
	NiPointer<NiControllerManager>  cameraPathController;  /* 0E0 */                            \
	BSLightingShaderProperty*       logoShaderProperty;    /* 0E8 - default logo only */        \
	NiPointer<BSFadeNode>           loadScreenModel;       /* 0F0 */                            \
	ImageSpaceBaseData*             originalImageSpace;    /* 0F8 - imagespacedata? */          \
	float                           cameraFOV;             /* 100 */                            \
	float                           angleZ;                /* 104 */                            \
	float                           unk108;                /* 108 */                            \
	float                           unk10C;                /* 10C */                            \
	NiMatrix3                       cameraRotate;          /* 110 */

			RUNTIME_DATA_CONTENT
		};
#pragma pack(pop)
		static_assert(sizeof(RUNTIME_DATA) == 0x94);

		struct FLAG_DATA
		{
#define FLAG_DATA_CONTENT                                            \
	bool         showMist;            /* 134 */                      \
	bool         showLoadScreen;      /* 135 */                      \
	std::uint8_t unk136;              /* 136 */                      \
	std::uint8_t unk137;              /* 137 */                      \
	std::uint8_t unk138;              /* 138 - initCameraPath? */    \
	std::uint8_t unk139;              /* 139 - cameraPath related */ \
	bool         leftButtonHeldDown;  /* 13A */                      \
	bool         rightButtonHeldDown; /* 13B */

			FLAG_DATA_CONTENT
		};
		static_assert(sizeof(FLAG_DATA) == 0x8);

		// VR-only tail: model loads async (SE/AE sync), so SetupLoadScreenModel3D stashes the transform here until AdvanceMovie can replay InitLoadScreen3D.
		struct VR_RUNTIME_DATA
		{
#define VR_RUNTIME_DATA_CONTENT                                                           \
	NiPointer<NiNode> loadScreen3DModelNode;   /* 158 */                                  \
	NiPointer<NiNode> loadScreen3DSceneNode;   /* 160 */                                  \
	bool              deferredSetupNeeded;     /* 168 */                                  \
	std::uint8_t      pad169[0x3];             /* 169 */                                  \
	float             stashedModelScale;       /* 16C */                                  \
	NiPoint3          stashedRotateOffset;     /* 170 */                                  \
	NiPoint3          stashedTranslateOffset;  /* 17C */                                  \
	NiPoint3          unk188;                  /* 188 - ctor-zeroed; no consumer found */ \
	NiPoint3          unk194;                  /* 194 - ctor-zeroed; no consumer found */ \
	bool              cameraPathActive;        /* 1A0 */                                  \
	bool              loadScreenModelReady;    /* 1A1 */                                  \
	bool              loadScreen3DInitialized; /* 1A2 */                                  \
	bool              suppressPostDisplay;     /* 1A3 */                                  \
	bool              cameraSequenceEnabled;   /* 1A4 */                                  \
	bool              resetCameraTimer;        /* 1A5 */                                  \
	bool              leftButtonHeldDown;      /* 1A6 */                                  \
	bool              rightButtonHeldDown;     /* 1A7 */

			VR_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(VR_RUNTIME_DATA) == 0x50);

		~MistMenu() override;  // 00

		// override (IMenu)
		UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                         // 04
		void               AdvanceMovie(float a_interval, std::uint32_t a_currentTime) override;  // 05
		void               PostDisplay() override;                                                // 06

		// override (MenuEventHandler)
#ifndef SKYRIM_CROSS_VR
		bool CanProcess(InputEvent* a_event) override;  // 01
#endif
#ifdef EXCLUSIVE_SKYRIM_VR
		bool ProcessThumbstick(ThumbstickEvent* a_event) override;  // 06
		bool ProcessMouseMove(MouseMoveEvent* a_event) override;    // 07
		bool ProcessButton(ButtonEvent* a_event) override;          // 08
#endif

#ifndef SKYRIM_CROSS_VR
		RUNTIME_CAST_ACCESSOR(SimpleAnimationGraphManagerHolder, AsSimpleAnimationGraphManagerHolder, 0x30, 0x40);
		RUNTIME_CAST_ACCESSOR(MenuEventHandler, AsMenuEventHandler, 0x48, 0x58);
#endif

		SE_ONLY_POINTER_ACCESSOR(NiColor, GetAmbientColors, 0x58);  // NiColor[Colors::kTotal]
		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0xA0, 0xC0);
		RUNTIME_DATA_ACCESSOR_EX(FLAG_DATA, GetFlagData, 0x134, 0x1A0);

		// Returns nullptr on SE/AE; uses absolute VR offset so it works in cross-VR builds too.
		[[nodiscard]] inline VR_RUNTIME_DATA* GetVRRuntimeData() noexcept
		{
			if SKYRIM_REL_VR_CONSTEXPR (REL::Module::IsVR()) {
				return &REL::RelocateMember<VR_RUNTIME_DATA>(this, 0, 0x158);
			}
			return nullptr;
		}

		[[nodiscard]] inline const VR_RUNTIME_DATA* GetVRRuntimeData() const noexcept
		{
			if SKYRIM_REL_VR_CONSTEXPR (REL::Module::IsVR()) {
				return &REL::RelocateMember<VR_RUNTIME_DATA>(this, 0, 0x158);
			}
			return nullptr;
		}

		[[nodiscard]] static MistMenu* GetSingleton()
		{
			static REL::Relocation<MistMenu**> singleton{ RELOCATION_ID(519827, 406370) };
			return *singleton;
		}

		// members
#if defined(EXCLUSIVE_SKYRIM_VR)
		std::uint8_t vrMenuScene[0x58];  // 068 - VRMenuScene
		RUNTIME_DATA_CONTENT;            // 0C0
		std::uint32_t pad154;            // 154
		VR_RUNTIME_DATA_CONTENT;         // 158
#elif defined(EXCLUSIVE_SKYRIM_FLAT)
		NiColor ambientColors[Colors::kTotal];  // 058
		RUNTIME_DATA_CONTENT;                   // 0A0
		FLAG_DATA_CONTENT;                      // 134
		std::uint32_t pad13C;                   // 13C
#endif
	};
	STATIC_ASSERT_SIZE(MistMenu, 0x140, 0x140, 0x1A8, 0x30);
}
#undef RUNTIME_DATA_CONTENT
#undef FLAG_DATA_CONTENT
#undef VR_RUNTIME_DATA_CONTENT
