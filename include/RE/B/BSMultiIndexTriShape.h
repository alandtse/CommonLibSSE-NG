#pragma once

#include "RE/B/BSTriShape.h"
#include "RE/N/NiColor.h"
#include "RE/N/NiSmartPointer.h"
#include <DirectXMath.h>

#include "REL/RuntimeDataAccessors.h"
#include "REX/W32/D3D.h"

namespace RE
{
	namespace BSGraphics
	{
		class IndexBuffer;
	}

	class BSShaderProperty;

	class BSMultiIndexTriShape : public BSTriShape
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSMultiIndexTriShape;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSMultiIndexTriShape;
		inline static constexpr auto VTABLE = VTABLE_BSMultiIndexTriShape;

		struct MULTI_INDEX_TRISHAPE_RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                              \
	BSGraphics::IndexBuffer* altIndexBuffer;     /* 00 */ \
	std::uint32_t            altPrimCount;       /* 08 */ \
	REX::W32::XMFLOAT4X4     materialProjection; /* 0C */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(MULTI_INDEX_TRISHAPE_RUNTIME_DATA) == 0x50);

		struct MULTI_INDEX_TRISHAPE_MATERIAL_DATA
		{
#define MATERIAL_DATA_CONTENT                                      \
	NiPointer<BSShaderProperty> additionalShaderProperty; /* 00 */ \
	std::uint8_t                useAdditionalTriList;     /* 08 */ \
	std::uint8_t                pad1B9;                   /* 09 */ \
	std::uint16_t               pad1BA;                   /* 0A */ \
	NiColorA                    materialParams;           /* 0C */ \
	float                       materialScale;            /* 1C */ \
	float                       normalDampener;           /* 20 */ \
	std::uint32_t               unk1D4;                   /* 24 */

			MATERIAL_DATA_CONTENT
		};
		static_assert(sizeof(MULTI_INDEX_TRISHAPE_MATERIAL_DATA) == 0x28);

		~BSMultiIndexTriShape() override;  // 00

		// override (BSGeometry)
		const NiRTTI* GetRTTI() const override;                           // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;  // 17
#if defined(EXCLUSIVE_SKYRIM_FLAT)
		// Compatibility between VR and non-VR breaks beyond this point.
		BSMultiIndexTriShape* AsMultiIndexTriShape() override;  // 35 - { return this; }
#endif

		RUNTIME_DATA_ACCESSOR_EX(MULTI_INDEX_TRISHAPE_RUNTIME_DATA, GetMultiIndexTrishapeRuntimeData, 0x160, 0x1A0);
		RUNTIME_DATA_ACCESSOR_EX(MULTI_INDEX_TRISHAPE_MATERIAL_DATA, GetMultiIndexTrishapeMaterialData, 0x1B0, 0x230);
		// second projection matrix passed to the lighting shader on VR
		VR_ONLY_POINTER_ACCESSOR(REX::W32::XMFLOAT4X4, GetVRMaterialProjection, 0x1EC);
		// members
#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;  // 160, 1A0
#	ifdef EXCLUSIVE_SKYRIM_VR
		REX::W32::XMFLOAT4X4 vrMaterialProjection;  // 1EC
#	endif
		std::uint32_t pad1AC;   // 1AC, 22C
		MATERIAL_DATA_CONTENT;  // 1B0, 230
#endif
	};
	STATIC_ASSERT_SIZE(BSMultiIndexTriShape, 0x1D8, 0x1D8, 0x258, 0x110, 0x1D8);
}
#undef RUNTIME_DATA_CONTENT
#undef MATERIAL_DATA_CONTENT
