#pragma once

#include "RE/B/BSTArray.h"
#include "RE/B/BSTempEffect.h"
#include "RE/N/NiColor.h"
#include "RE/N/NiFrustumPlanes.h"
#include "RE/N/NiMatrix3.h"
#include "RE/N/NiSmartPointer.h"
#include "REL/RuntimeDataAccessors.h"
#include "REX/W32/D3D11.h"

namespace RE
{
	class BGSDecalNode;
	class BGSTextureSet;
	class BSTriShape;
	class NiAVObject;

	namespace BSGraphics
	{
		struct OcclusionQuery
		{
			REX::W32::ID3D11Query* query;
		};
		static_assert(sizeof(OcclusionQuery) == 0x8);
	}

	class BSTempEffectSimpleDecal : public BSTempEffect
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSTempEffectSimpleDecal;
		inline static constexpr auto Ni_RTTI = NiRTTI_BSTempEffectSimpleDecal;
		inline static constexpr auto VTABLE = VTABLE_BSTempEffectSimpleDecal;
		inline static constexpr auto TYPE = TEMP_EFFECT_TYPE::kDecal;

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                            \
	NiPoint3                origin1;         /* 000 */                  \
	NiPoint3                direction1;      /* 00C */                  \
	NiPoint3                origin2;         /* 018 - copy? */          \
	NiPoint3                direction2;      /* 024 - copy? */          \
	NiFrustumPlanes         planes;          /* 030 */                  \
	std::uint64_t           unk108;          /* 0A0 */                  \
	std::uint64_t           unk110;          /* 0A8 */                  \
	std::uint64_t           unk118;          /* 0B0 */                  \
	std::uint64_t           unk120;          /* 0B8 */                  \
	std::uint64_t           unk128;          /* 0C0 */                  \
	std::uint64_t           unk130;          /* 0C8 */                  \
	std::uint64_t           unk138;          /* 0D0 */                  \
	std::uint64_t           unk140;          /* 0D8 */                  \
	std::uint64_t           unk148;          /* 0E0 */                  \
	std::uint64_t           unk150;          /* 0E8 */                  \
	BSTArray<void*>         unk158;          /* 0F0 - triangle data? */ \
	NiPointer<BGSDecalNode> decalNode;       /* 108 */                  \
	NiPointer<BSTriShape>   avShape;         /* 110 */                  \
	float                   unk180;          /* 118 */                  \
	NiMatrix3               emitterRotation; /* 11C */                  \
	std::uint32_t           unk1A8;          /* 140 */                  \
	float                   width;           /* 144 */                  \
	float                   height;          /* 148 */                  \
	float                   depth;           /* 14C */                  \
	std::uint8_t            subTextureIndex; /* 150 */                  \
	bool                    parallaxOcc;     /* 151 */                  \
	std::uint8_t            unk1BA;          /* 152 */                  \
	std::uint8_t            unk1BB;          /* 153 */                  \
	float                   parallaxScale;   /* 154 */                  \
	std::uint8_t            parallaxPasses;  /* 158 */                  \
	bool                    alphaBlending;   /* 159 */                  \
	bool                    enableBlending;  /* 15A */                  \
	std::uint8_t            unk1C3;          /* 15B */                  \
	float                   shininess;       /* 15C */                  \
	NiColor                 color;           /* 160 */                  \
	bool                    unk1D4;          /* 16C */                  \
	bool                    twoSided;        /* 16D */                  \
	bool                    unk1D6;          /* 16E */                  \
	std::uint8_t            unk1D7;          /* 16F */                  \
	std::uint32_t           unk1D8;          /* 170 */                  \
	std::uint32_t           unk1DC;          /* 174 */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x178);

		~BSTempEffectSimpleDecal() override;  // 00

		// override (BSTempEffect)
		const NiRTTI*             GetRTTI() const override;       // 02
		void                      Initialize() override;          // 25
		void                      Attach() override;              // 26
		bool                      Update(float a_arg1) override;  // 28
		[[nodiscard]] NiAVObject* Get3D() const override;         // 29

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x68, 0x80);

		// members
		std::uint8_t                unk30;           // 030
		std::uint8_t                unk31;           // 031
		bool                        unk32;           // 032
		std::uint16_t               unk36;           // 036
		BSGraphics::OcclusionQuery* occlusionQuery;  // 038
		std::uint32_t               unk40;           // 040
		std::uint32_t               unk44;           // 044
		NiPointer<BSGeometry>       effect3D;        // 048
		std::uint32_t               state;           // 050
		bool                        permanent;       // 054
		std::uint8_t                unk55;           // 055
		bool                        unk56;           // 056
		std::uint8_t                unk57;           // 057
		BGSTextureSet*              textureSet;      // 058
		BGSTextureSet*              textureSet2;     // 060
#ifndef SKYRIM_CROSS_VR
#	ifdef EXCLUSIVE_SKYRIM_VR
		BSTArray<void*> unkVr68;  // 068
#	endif
		RUNTIME_DATA_CONTENT;  // 068, 080
#endif
	};
	STATIC_ASSERT_SIZE(BSTempEffectSimpleDecal, 0x1E0, 0x1E0, 0x1F8, 0x68);
#undef RUNTIME_DATA_CONTENT
};
