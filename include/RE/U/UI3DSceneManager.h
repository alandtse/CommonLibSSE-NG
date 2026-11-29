#pragma once

#include "RE/B/BSAtomic.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTSingleton.h"
#include "RE/I/InterfaceLightSchemes.h"
#include "RE/N/NiColor.h"
#include "RE/N/NiFrustum.h"
#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPoint3.h"
#include "RE/N/NiSmartPointer.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSCullingProcess;
	class BSLight;
	class BSShaderAccumulator;
	class NiAVObject;
	class NiCamera;
	class NiNode;
	class ShadowSceneNode;
	class TESImageSpaceModifier;

	class MenuLight
	{
	public:
		// members
		NiColor            color;         // 00
		NiPoint3           translate;     // 0C
		float              radius;        // 18
		float              fade;          // 1C
		bool               castsShadows;  // 20
		NiPointer<BSLight> light;         // 28
		MenuLight*         last;          // 30
	};
	static_assert(sizeof(MenuLight) == 0x38);

	class UI3DSceneManager : public BSTSingletonSDM<UI3DSceneManager>
	{
	public:
		static UI3DSceneManager* GetSingleton();

		void AttachChild(NiAVObject* a_obj);
		// VR keeps two node lists; a_vrSecondaryList selects the second one and is ignored on SE/AE
		void AttachChild(NiAVObject* a_obj, INTERFACE_LIGHT_SCHEME a_scheme, bool a_vrSecondaryList = false);
		void DetachChild(NiAVObject* a_obj, bool a_vrSecondaryList = false);
		void SetCameraFOV(float a_fov);
		void SetCameraRotate(const NiMatrix3& a_rotate);
		void SetCameraPosition(const NiPoint3& a_pos);

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                      \
	NiPointer<NiCamera> camera;          /* 00 */ \
	mutable BSSpinLock  lock;            /* 08 */ \
	ShadowSceneNode*    shadowSceneNode; /* 10 */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x18);

		struct SCHEME_DATA
		{
#define SCHEME_DATA_CONTENT                                                 \
	BSTArray<MenuLight*>                       menuLights;         /* 00 */ \
	INTERFACE_LIGHT_SCHEME                     currentlightScheme; /* 18 */ \
	std::uint32_t                              pad94;              /* 1C */ \
	BSTArray<INTERFACE_LIGHT_SCHEME>           lightSchemes;       /* 20 */ \
	BSTArray<NiPointer<TESImageSpaceModifier>> imageSpaceMods;     /* 38 */ \
	NiPoint3                                   cachedCameraPos;    /* 50 */ \
	NiMatrix3                                  cachedCameraRot;    /* 5C */ \
	NiFrustum                                  viewFrustum;        /* 80 */

			SCHEME_DATA_CONTENT
		};
		static_assert(sizeof(SCHEME_DATA) == 0xA0);

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x20, 0x28);
		RUNTIME_DATA_ACCESSOR_EX(SCHEME_DATA, GetSchemeData, 0x78, 0x70);
		// 8 entries on SE/AE
		SE_ONLY_POINTER_ACCESSOR(NiPointer<NiNode>, GetMenuObjects, 0x38);
		// two lists of 3 entries on VR
		VR_ONLY_POINTER_ACCESSOR(NiPointer<NiNode>, GetVRMenuObjects, 0x40);
		VR_ONLY_POINTER_ACCESSOR(NiPointer<NiNode>, GetVRSecondaryMenuObjects, 0x58);

		// members
		std::uint8_t                   pad01;           // 01
		std::uint16_t                  pad02;           // 02
		std::uint32_t                  pad04;           // 04
		BSCullingProcess*              cullingProcess;  // 08
		NiPointer<BSShaderAccumulator> unk10;           // 10
		NiPointer<BSShaderAccumulator> unk18;           // 18
#if defined(EXCLUSIVE_SKYRIM_VR)
		void* unkVr20;                                // 20
		RUNTIME_DATA_CONTENT;                         // 28
		NiPointer<NiNode> menuObjects[3];             // 40
		NiPointer<NiNode> vrSecondaryMenuObjects[3];  // 58
		SCHEME_DATA_CONTENT;                          // 70
		NiPointer<NiNode> unkVr110;                   // 110
#elif !defined(ENABLE_SKYRIM_VR)
		RUNTIME_DATA_CONTENT;              // 20
		NiPointer<NiNode> menuObjects[8];  // 38
		SCHEME_DATA_CONTENT;               // 78
#endif
	};
	STATIC_ASSERT_SIZE(UI3DSceneManager, 0x118, 0x118, 0x118, 0x20);
}
#undef RUNTIME_DATA_CONTENT
#undef SCHEME_DATA_CONTENT
