#pragma once

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTSingleton.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class InterfaceStrings : public BSTSingletonSDM<InterfaceStrings>
	{
	public:
		static InterfaceStrings* GetSingleton();

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                       \
	BSFixedString creationClubMenu;        /* 198 - "Creation Club Menu */         \
	BSFixedString titleSequenceMenu;       /* 1A0 - "TitleSequence Menu */         \
	BSFixedString consoleNativeUIMenu;     /* 1A8 - "Console Native UI Menu */     \
	BSFixedString kinectMenu;              /* 1B0 - "Kinect Menu */                \
	BSFixedString loadWaitSpinner;         /* 1B8 - "LoadWaitSpinner */            \
	BSFixedString streamingInstallMenu;    /* 1C0 - "StreamingInstallMenu */       \
	BSFixedString textWidget;              /* 1C8 - "TextWidget */                 \
	BSFixedString buttonBarWidget;         /* 1D0 - "ButtonBarWidget */            \
	BSFixedString graphWidget;             /* 1D8 - "GraphWidget */                \
	BSFixedString textureWidget;           /* 1E0 - "TextureWidget */              \
	BSFixedString uiMenuOK;                /* 1E8 - "UIMenuOK */                   \
	BSFixedString uiMenuCancel;            /* 1F0 - "UIMenuCancel */               \
	BSFixedString showText;                /* 1F8 - "Show Text */                  \
	BSFixedString hideText;                /* 200 - "Hide Text */                  \
	BSFixedString showList;                /* 208 - "Show List */                  \
	BSFixedString voiceReady;              /* 210 - "Voice Ready */                \
	BSFixedString dmfoStr;                 /* 218 - "DMFOStr */                    \
	BSFixedString showJournal;             /* 220 - "Show Journal */               \
	BSFixedString journalSettingsSaved;    /* 228 - "Journal Settings Saved */     \
	BSFixedString closeMenu;               /* 230 - "CloseMenu */                  \
	BSFixedString closingAllMenus;         /* 238 - "Closing All Menus */          \
	BSFixedString refreshMenu;             /* 240 - "RefreshMenu */                \
	BSFixedString cancelLoading;           /* 248 - "CancelLoading */              \
	BSFixedString menuTextureDegradeEvent; /* 250 - "Menu Texture Degrade Event */ \
	BSFixedString diamondMarker;           /* 258 - "<img src='DiamondMarker' width='10' height='15' align='baseline' vspace='5 */

			RUNTIME_DATA_CONTENT
		};

		// AE before loginMenu; read on 1.6.640
		struct AE640_RUNTIME_DATA
		{
			BSFixedString creationClubMenu;         // 198 - "Creation Club Menu
			BSFixedString marketplaceMenu;          // 1A0 - "Marketplace Menu
			BSFixedString titleSequenceMenu;        // 1A8 - "TitleSequence Menu
			BSFixedString consoleNativeUIMenu;      // 1B0 - "Console Native UI Menu
			BSFixedString kinectMenu;               // 1B8 - "Kinect Menu
			BSFixedString loadWaitSpinner;          // 1C0 - "LoadWaitSpinner
			BSFixedString streamingInstallMenu;     // 1C8 - "StreamingInstallMenu
			BSFixedString textWidget;               // 1D0 - "TextWidget
			BSFixedString buttonBarWidget;          // 1D8 - "ButtonBarWidget
			BSFixedString graphWidget;              // 1E0 - "GraphWidget
			BSFixedString textureWidget;            // 1E8 - "TextureWidget
			BSFixedString uiMenuOK;                 // 1F0 - "UIMenuOK
			BSFixedString uiMenuCancel;             // 1F8 - "UIMenuCancel
			BSFixedString showText;                 // 200 - "Show Text
			BSFixedString hideText;                 // 208 - "Hide Text
			BSFixedString showList;                 // 210 - "Show List
			BSFixedString voiceReady;               // 218 - "Voice Ready
			BSFixedString dmfoStr;                  // 220 - "DMFOStr
			BSFixedString showJournal;              // 228 - "Show Journal
			BSFixedString journalSettingsSaved;     // 230 - "Journal Settings Saved
			BSFixedString closeMenu;                // 238 - "CloseMenu
			BSFixedString closingAllMenus;          // 240 - "Closing All Menus
			BSFixedString refreshMenu;              // 248 - "RefreshMenu
			BSFixedString cancelLoading;            // 250 - "CancelLoading
			BSFixedString userSettingsLoaded;       // 258 - "UserSettingsLoaded
			BSFixedString activityStarted;          // 260 - "ActivityStarted
			BSFixedString menuTextureDegradeEvent;  // 268 - "Menu Texture Degrade Event
			BSFixedString diamondMarker;            // 270 - "<img src='DiamondMarker' width='10' height='15' align='baseline' vspace='5
		};
		static_assert(sizeof(AE640_RUNTIME_DATA) == 0xE0);

		// 1.6.1130 and later
		struct AE_RUNTIME_DATA
		{
// Offsets bumped for loginMenu addition
#define AE_RUNTIME_DATA_CONTENT                                                    \
	BSFixedString creationClubMenu;        /* 198 - "Creation Club Menu */         \
	BSFixedString loginMenu;               /* 1A0 - "Login Menu" */                \
	BSFixedString marketplaceMenu;         /* 1A8 - "Marketplace Menu */           \
	BSFixedString titleSequenceMenu;       /* 1B0 - "TitleSequence Menu */         \
	BSFixedString consoleNativeUIMenu;     /* 1B8 - "Console Native UI Menu */     \
	BSFixedString kinectMenu;              /* 1C0 - "Kinect Menu */                \
	BSFixedString loadWaitSpinner;         /* 1C8 - "LoadWaitSpinner */            \
	BSFixedString streamingInstallMenu;    /* 1D0 - "StreamingInstallMenu */       \
	BSFixedString textWidget;              /* 1D8 - "TextWidget */                 \
	BSFixedString buttonBarWidget;         /* 1E0 - "ButtonBarWidget */            \
	BSFixedString graphWidget;             /* 1E8 - "GraphWidget */                \
	BSFixedString textureWidget;           /* 1F0 - "TextureWidget */              \
	BSFixedString uiMenuOK;                /* 1F8 - "UIMenuOK */                   \
	BSFixedString uiMenuCancel;            /* 200 - "UIMenuCancel */               \
	BSFixedString showText;                /* 208 - "Show Text */                  \
	BSFixedString hideText;                /* 210 - "Hide Text */                  \
	BSFixedString showList;                /* 218 - "Show List */                  \
	BSFixedString voiceReady;              /* 220 - "Voice Ready */                \
	BSFixedString dmfoStr;                 /* 228 - "DMFOStr */                    \
	BSFixedString showJournal;             /* 230 - "Show Journal */               \
	BSFixedString journalSettingsSaved;    /* 238 - "Journal Settings Saved */     \
	BSFixedString closeMenu;               /* 240 - "CloseMenu */                  \
	BSFixedString closingAllMenus;         /* 248 - "Closing All Menus */          \
	BSFixedString refreshMenu;             /* 250 - "RefreshMenu */                \
	BSFixedString cancelLoading;           /* 258 - "CancelLoading */              \
	BSFixedString userSettingsLoaded;      /* 260 - "UserSettingsLoaded */         \
	BSFixedString activityStarted;         /* 268 - "ActivityStarted */            \
	BSFixedString menuTextureDegradeEvent; /* 270 - "Menu Texture Degrade Event */ \
	BSFixedString diamondMarker;           /* 278 - "<img src='DiamondMarker' width='10' height='15' align='baseline' vspace='5 */
			AE_RUNTIME_DATA_CONTENT
		};

		struct VR_RUNTIME_DATA
		{
#define VR_RUNTIME_DATA_CONTENT                                                                                                    \
	BSFixedString titleSequenceMenu;       /* 198 - "TitleSequence Menu */                                                         \
	BSFixedString consoleNativeUIMenu;     /* 1A0 - "Console Native UI Menu */                                                     \
	BSFixedString kinectMenu;              /* 1A8 - "Kinect Menu */                                                                \
	BSFixedString loadWaitSpinner;         /* 1B0 - "LoadWaitSpinner */                                                            \
	BSFixedString streamingInstallMenu;    /* 1B8 - "StreamingInstallMenu */                                                       \
	BSFixedString textWidget;              /* 1C0 - "TextWidget */                                                                 \
	BSFixedString buttonBarWidget;         /* 1C8 - "ButtonBarWidget */                                                            \
	BSFixedString graphWidget;             /* 1D0 - "GraphWidget */                                                                \
	BSFixedString textureWidget;           /* 1D8 - "TextureWidget */                                                              \
	BSFixedString uiMenuOK;                /* 1E0 - "UIMenuOK */                                                                   \
	BSFixedString uiMenuCancel;            /* 1E8 - "UIMenuCancel */                                                               \
	BSFixedString showText;                /* 1F0 - "Show Text */                                                                  \
	BSFixedString hideText;                /* 1F8 - "Hide Text */                                                                  \
	BSFixedString showList;                /* 200 - "Show List */                                                                  \
	BSFixedString voiceReady;              /* 208 - "Voice Ready */                                                                \
	BSFixedString dmfoStr;                 /* 210 - "DMFOStr */                                                                    \
	BSFixedString showJournal;             /* 218 - "Show Journal */                                                               \
	BSFixedString journalSettingsSaved;    /* 220 - "Journal Settings Saved */                                                     \
	BSFixedString closeMenu;               /* 228 - "CloseMenu */                                                                  \
	BSFixedString closingAllMenus;         /* 230 - "Closing All Menus */                                                          \
	BSFixedString refreshMenu;             /* 238 - "RefreshMenu */                                                                \
	BSFixedString cancelLoading;           /* 240 - "CancelLoading */                                                              \
	BSFixedString menuTextureDegradeEvent; /* 248 - "Menu Texture Degrade Event */                                                 \
	BSFixedString diamondMarker;           /* 250 - "<img src='DiamondMarker' width='10' height='15' align='baseline' vspace='5 */ \
	BSFixedString wsEnemyMeters;           /* 258 - "WSEnemyMeters */                                                              \
	BSFixedString wsActivateRollover;      /* 260 - "WSActivateRollover */                                                         \
	BSFixedString wsDebugOverlay;          /* 268 - "WSDebugOverlay */                                                             \
	BSFixedString statsMenuSkillRing;      /* 270 - "StatsMenuSkillRing */                                                         \
	BSFixedString statsMenuPerks;          /* 278 - "StatsMenuPerks */                                                             \
	BSFixedString mapMarkerText3D;         /* 280 - "MapMarkerText3D */                                                            \
	BSFixedString calibrationOptionMenu;   /* 288 - "CalibrationOptionMenu */
			VR_RUNTIME_DATA_CONTENT
		};

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x198, 0x198);
		RUNTIME_DATA_ACCESSOR_EX(AE_RUNTIME_DATA, GetAERuntimeData, 0x198, 0x198);
		RUNTIME_DATA_ACCESSOR_EX(VR_RUNTIME_DATA, GetVRRuntimeData, 0x198, 0x198);

		// nullptr outside AE 1.6.640 up to 1.6.1130
		[[nodiscard]] inline AE640_RUNTIME_DATA* GetAE640RuntimeData() noexcept
		{
			if (!REL::Module::IsAtLeast(SKSE::RUNTIME_SSE_1_6_640) || REL::Module::IsAtLeast(SKSE::RUNTIME_SSE_1_6_1130)) {
				return nullptr;
			}
			return &REL::RelocateMember<AE640_RUNTIME_DATA>(this, 0x198);
		}

		[[nodiscard]] inline const AE640_RUNTIME_DATA* GetAE640RuntimeData() const noexcept
		{
			return const_cast<InterfaceStrings*>(this)->GetAE640RuntimeData();
		}
		// members
		std::uint8_t  pad001;                  // 001
		std::uint16_t pad002;                  // 002
		std::uint32_t pad004;                  // 004
		BSFixedString faderData;               // 008 - "FaderData"
		BSFixedString hudData;                 // 010 - "HUDData"
		BSFixedString hudCamData;              // 018 - "HUDCamData"
		BSFixedString floatingQuestMarkers;    // 020 - "FloatingQuestMarkers"
		BSFixedString consoleData;             // 028 - "ConsoleData"
		BSFixedString quantityData;            // 030 - "QuantityData"
		BSFixedString messageBoxData;          // 038 - "MessageBoxData"
		BSFixedString bsUIScaleformData;       // 040 - "BSUIScaleformData"
		BSFixedString bsUIMessageData;         // 048 - "BSUIMessageData"
		BSFixedString bsUIAnalogData;          // 050 - "BSUIAnalogData"
		BSFixedString inventoryUpdateData;     // 058 - "InventoryUpdateData"
		BSFixedString refHandleUIData;         // 060 - "RefHandleUIData"
		BSFixedString tesFormUIData;           // 068 - "TESFormUIData"
		BSFixedString loadingMenuData;         // 070 - "LoadingMenuData"
		BSFixedString kinectStateData;         // 078 - "KinectStateChangeData"
		BSFixedString kinectUserEventData;     // 080 - "KinectUserEventData"
		BSFixedString inventoryMenu;           // 088 - "InventoryMenu"
		BSFixedString console;                 // 090 - "Console"
		BSFixedString dialogueMenu;            // 098 - "Dialogue Menu"
		BSFixedString hudMenu;                 // 0A0 - "HUD Menu"
		BSFixedString mainMenu;                // 0A8 - "Main Menu"
		BSFixedString messageBoxMenu;          // 0B0 - "MessageBoxMenu"
		BSFixedString cursorMenu;              // 0B8 - "Cursor Menu"
		BSFixedString faderMenu;               // 0C0 - "Fader Menu"
		BSFixedString magicMenu;               // 0C8 - "MagicMenu"
		BSFixedString topMenu;                 // 0D0 - "Top Menu"
		BSFixedString overlayMenu;             // 0D8 - "Overlay Menu"
		BSFixedString overlayInteractionMenu;  // 0E0 - "Overlay Interaction Menu"
		BSFixedString loadingMenu;             // 0E8 - "Loading Menu"
		BSFixedString tweenMenu;               // 0F0 - "TweenMenu"
		BSFixedString barterMenu;              // 0F8 - "BarterMenu"
		BSFixedString giftMenu;                // 100 - "GiftMenu"
		BSFixedString debugTextMenu;           // 108 - "Debug Text Menu"
		BSFixedString mapMenu;                 // 110 - "MapMenu"
		BSFixedString lockpickingMenu;         // 118 - "Lockpicking Menu"
		BSFixedString quantityMenu;            // 120 - "Quantity Menu"
		BSFixedString statsMenu;               // 128 - "StatsMenu"
		BSFixedString containerMenu;           // 130 - "ContainerMenu"
		BSFixedString sleepWaitMenu;           // 138 - "Sleep/Wait Menu"
		BSFixedString levelUpMenu;             // 140 - "LevelUp Menu"
		BSFixedString journalMenu;             // 148 - "Journal Menu"
		BSFixedString bookMenu;                // 150 - "Book Menu"
		BSFixedString favoritesMenu;           // 158 - "FavoritesMenu"
		BSFixedString raceSexMenu;             // 160 - "RaceSex Menu"
		BSFixedString craftingMenu;            // 168 - "Crafting Menu"
		BSFixedString trainingMenu;            // 170 - "Training Menu"
		BSFixedString mistMenu;                // 178 - "Mist Menu"
		BSFixedString tutorialMenu;            // 180 - "Tutorial Menu"
		BSFixedString creditsMenu;             // 188 - "Credits Menu"
		BSFixedString modManagerMenu;          // 190 - "Mod Manager Menu"
#if defined(EXCLUSIVE_SKYRIM_SE)
		RUNTIME_DATA_CONTENT;
#elif defined(EXCLUSIVE_SKYRIM_VR)
		VR_RUNTIME_DATA_CONTENT;
#endif
	};
#if defined(EXCLUSIVE_SKYRIM_SE)
	static_assert(sizeof(InterfaceStrings) == 0x260);
#elif defined(EXCLUSIVE_SKYRIM_VR)
	static_assert(sizeof(InterfaceStrings) == 0x290);
#else
	static_assert(sizeof(InterfaceStrings) == 0x198);
#endif
}
#undef RUNTIME_DATA_CONTENT
#undef AE_RUNTIME_DATA_CONTENT
#undef VR_RUNTIME_DATA_CONTENT
