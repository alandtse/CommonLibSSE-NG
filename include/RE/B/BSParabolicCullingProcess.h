#pragma once

#include "RE/B/BSCullingProcess.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSShaderAccumulator;

	class BSParabolicCullingProcess : public BSCullingProcess
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSParabolicCullingProcess;
		inline static constexpr auto VTABLE = VTABLE_BSParabolicCullingProcess;

		// override (BSCullingProcess)
		const NiRTTI* GetRTTI() const override;  // 00

		~BSParabolicCullingProcess() override;  // 15

		virtual void Process1(NiAVObject* a_object, std::int32_t a_arg2) override;                                    // 16
		virtual void Process2(const NiCamera* a_camera, NiAVObject* a_scene, NiVisibleArray* a_visibleSet) override;  // 17
		virtual void AppendNonAccum(BSGeometry& a_geometry, std::int32_t a_alphaGroupIndex) override;                 // 19
#ifndef SKYRIM_CROSS_VR
		virtual bool               TestBaseVisibility1(BSMultiBound& a_bound) override;      // 1A
		virtual bool               TestBaseVisibility2(BSOcclusionPlane& a_bound) override;  // 1B
		[[nodiscard]] virtual bool TestBaseVisibility3(const NiBound& a_bound) override;     // 1C
#endif

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT NiPointer<NiCamera> lightCamera; /* 30228, VR 30240 */
			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x8);

		struct VR_RUNTIME_DATA
		{
#define VR_RUNTIME_DATA_CONTENT         \
	NiPoint3 unk30228; /* 30228 - 00 */ \
	NiPoint3 unk30234; /* 30234 - 0C */
			VR_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(VR_RUNTIME_DATA) == 0x18);

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x30228, 0x30240);
		VR_ONLY_POINTER_ACCESSOR(VR_RUNTIME_DATA, GetVRRuntimeData, 0x30228);

		// members
		float                          unk301F8;                   // 301F8
		NiPointer<BSShaderAccumulator> backHemisphereAccumulator;  // 30200
		NiPlane                        equatorialPlane;            // 30208
		NiPoint3                       lightPosition;              // 30218
		float                          lightRadius;                // 30224
#if defined(EXCLUSIVE_SKYRIM_VR)
		VR_RUNTIME_DATA_CONTENT  // 30228
#endif
#ifndef SKYRIM_CROSS_VR
			RUNTIME_DATA_CONTENT  // 30228, VR 30240
#endif
	};
	STATIC_ASSERT_SIZE(BSParabolicCullingProcess, 0x30230, 0x30230, 0x30248, 0x30228, 0x30230);
}
#undef RUNTIME_DATA_CONTENT
#undef VR_RUNTIME_DATA_CONTENT
