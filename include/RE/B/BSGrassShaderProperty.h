#pragma once

#include "RE/B/BSLightingShaderProperty.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSGrassShaderProperty : public BSLightingShaderProperty
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSGrassShaderProperty;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSGrassShaderProperty;
		inline static constexpr auto VTABLE = VTABLE_BSGrassShaderProperty;

		virtual ~BSGrassShaderProperty();  // 00

		// override (BSLightingShaderProperty)
		const NiRTTI*    GetRTTI() const override;                                                                                                          // 02
		NiObject*        CreateClone(NiCloningProcess& a_cloning) override;                                                                                 // 17
		void             LoadBinary(NiStream& a_stream) override;                                                                                           // 18
		void             LinkObject(NiStream& a_stream) override;                                                                                           // 19
		bool             RegisterStreamables(NiStream& a_stream) override;                                                                                  // 1A
		void             SaveBinary(NiStream& a_stream) override;                                                                                           // 1B
		bool             IsEqual(NiObject* a_object) override;                                                                                              // 1C
		bool             SetupGeometry(BSGeometry* a_geometry) override;                                                                                    // 27
		RenderPassArray* GetRenderPasses(BSGeometry* a_geometry, std::uint32_t a_arg2, BSShaderAccumulator* a_accumulator) override;                        // 2A
		RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* a_geometry, std::uint32_t a_renderMode, BSShaderAccumulator* a_accumulator) override;  // 2B
		BSRenderPass*    GetRenderDepthPass(BSGeometry* a_geometry) override;                                                                               // 2F
		std::int32_t     QShader() override;                                                                                                                // 35

		// add
		BSGraphics::TextureAddressMode QClampMode();                                         // 3F
		void                           SetClampMode(BSGraphics::TextureAddressMode a_mode);  // 40

		struct GRASS_RUNTIME_DATA
		{
#define GRASS_RUNTIME_DATA_CONTENT                             \
	BSTArray<float>                fadeAlphas;        /* 00 */ \
	std::uint64_t                  unk178;            /* 18 */ \
	BSGraphics::TextureAddressMode clampMode;         /* 20 */ \
	float                          wavePeriod;        /* 24 */ \
	std::uint32_t                  windTimer;         /* 28 */ \
	std::uint32_t                  unk18C;            /* 2C */ \
	BSRenderPass*                  grassDepthPass;    /* 30 */ \
	BSShaderPropertyLightData      grassLightData;    /* 38 */ \
	RenderPassArray                grassShadowPasses; /* 60 */

			GRASS_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(GRASS_RUNTIME_DATA) == 0x70);

		RUNTIME_DATA_ACCESSOR_EX(GRASS_RUNTIME_DATA, GetGrassRuntimeData, 0x160, 0x178);

		// members
#ifndef SKYRIM_CROSS_VR
		GRASS_RUNTIME_DATA_CONTENT;  // 160, 178
#endif
	};
	STATIC_ASSERT_SIZE(BSGrassShaderProperty, 0x1D0, 0x1D0, 0x1E8, 0x160);
}
#undef GRASS_RUNTIME_DATA_CONTENT
