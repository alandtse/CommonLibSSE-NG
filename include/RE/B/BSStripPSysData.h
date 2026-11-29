#pragma once

#include "RE/N/NiColor.h"
#include "RE/N/NiPSysData.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	struct StripPointData
	{
	public:
		// members
		RE::NiPoint3  ptCenter;               // 00
		RE::NiPoint3  verts[4];               // 0C
		RE::NiPoint3  lastverts[4];           // 3C
		RE::NiPoint3  directionVector;        // 6C
		RE::NiPoint3  tangentSideVectors[2];  // 78
		std::uint64_t unk90;                  // 90
		std::uint32_t unk98;                  // 98
		RE::NiColorA  pointColor;             // 9c
		float         pointSize;              // AC
		float         pointRadius;            // B0
		float         ptCreationTime;         // B4
	};
	static_assert(sizeof(StripPointData) == 0xB8);

	struct StripData
	{
	public:
		// members
		StripPointData* ptRingBuffer;    // 00
		std::uint32_t   pointCount;      // 08
		std::uint32_t   segmentCount;    // 0C
		int             ptCapacity;      // 10
		int             headIndex;       // 14
		int             tailIndex;       // 18
		float           lastUpdateTime;  // 1C
		double          lastPtUpdate;    // 20
	};
	static_assert(sizeof(StripData) == 0x28);

	class BSStripPSysData : NiPSysData
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSStripPSysData;
		inline static constexpr auto VTABLE = VTABLE_BSStripPSysData;

		~BSStripPSysData() override;  // 00

		// override (NiPSysData)
		const NiRTTI* GetRTTI() const override;                                // 02
		NiObject*     CreateClone(NiCloningProcess& a_cloning) override;       // 17
		void          LoadBinary(NiStream& a_stream) override;                 // 18
		void          LinkObject(NiStream& a_stream) override;                 // 19
		bool          RegisterStreamables(NiStream& a_stream) override;        // 1A
		void          SaveBinary(NiStream& a_stream) override;                 // 1B
		bool          IsEqual(NiObject* a_object) override;                    // 1C
		void          RemoveParticle(std::uint16_t a_particleCount) override;  // 27

		struct STRIP_PSYS_RUNTIME_DATA
		{
#define STRIP_PSYS_RUNTIME_DATA_CONTENT \
	StripData* stripData;     /* 00 */  \
	float      unkB0;         /* 08 */  \
	float      unkB4;         /* 0C */  \
	float      pointLifetime; /* 10 */  \
	short      maxPointCount; /* 14 */  \
	bool       doZPrepass;    /* 16 */

			STRIP_PSYS_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(STRIP_PSYS_RUNTIME_DATA) == 0x18);

		RUNTIME_DATA_ACCESSOR_EX(STRIP_PSYS_RUNTIME_DATA, GetStripPSysRuntimeData, 0xA8, 0xC0);

		// members
#ifndef SKYRIM_CROSS_VR
		STRIP_PSYS_RUNTIME_DATA_CONTENT;  // A8, C0
#endif
	};
	STATIC_ASSERT_SIZE(BSStripPSysData, 0xC0, 0xC0, 0xD8, 0x28);
}
#undef STRIP_PSYS_RUNTIME_DATA_CONTENT
