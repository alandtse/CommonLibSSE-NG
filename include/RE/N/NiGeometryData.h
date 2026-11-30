#pragma once

#include "RE/N/NiBound.h"
#include "RE/N/NiObject.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class NiAdditionalGeometryData;
	class NiColorA;
	class NiPoint2;
	class NiPoint3;
	class NiTriShapeData;
	class NiTriStripsData;

	class NiGeometryData : public NiObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiGeometryData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiGeometryData;
		inline static constexpr auto VTABLE = VTABLE_NiGeometryData;

		enum class DataFlag
		{
			kNone = 0x0000,
			kNDL = 1 << 12,
			kMax = 1 << 13,
			kATI = kNDL | kMax,
		};

		enum class DirtyFlag
		{
			kVertex = 1 << 0,
			kNormal = 1 << 1,
			kColor = 1 << 2,
			kTexture = 1 << 3,

			kMutable = 0,
			kStatic = 1 << 14,
			kVolatile = 1 << 15
		};

		enum class KeepFlag
		{
			kXYZ = 1 << 0,
			kNorm = 1 << 1,
			kColor = 1 << 2,
			kUV = 1 << 3,
			kIndices = 1 << 4,
			kBonedata = 1 << 5,

			kAll = kXYZ | kNorm | kColor | kUV | kIndices | kBonedata
		};

		enum class CompressFlag
		{
			kNorm = 1 << 0,
			kColor = 1 << 1,
			kUV = 1 << 2,
			kWeight = 1 << 3,
			kPosition = 1 << 4,

			kAll = kNorm | kColor | kUV | kWeight | kPosition
		};

		struct GEOMETRY_DATA_RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                               \
	NiPoint3*                                 vertex;             /* 00 */ \
	NiPoint3*                                 normal;             /* 08 */ \
	NiColorA*                                 color;              /* 10 */ \
	NiPoint2*                                 texture;            /* 18 */ \
	std::uint32_t                             unk48;              /* 20 */ \
	std::uint32_t                             unk4C;              /* 24 */ \
	std::uint32_t                             unk50;              /* 28 */ \
	std::uint32_t                             unk54;              /* 2C */ \
	NiPointer<NiAdditionalGeometryData>       additionalGeomData; /* 30 */ \
	REX::TEnumSet<KeepFlag, std::uint8_t>     keepFlags;          /* 38 */ \
	REX::TEnumSet<CompressFlag, std::uint8_t> compressFlags;      /* 39 */ \
	std::uint8_t                              unk62;              /* 3A */ \
	std::uint8_t                              unk63;              /* 3B */ \
	std::uint8_t                              unk64;              /* 3C */ \
	std::uint8_t                              unk65;              /* 3D */ \
	bool                                      hasGeoData;         /* 3E */ \
	std::uint8_t                              unk67;              /* 3F */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(GEOMETRY_DATA_RUNTIME_DATA) == 0x40);

		~NiGeometryData() override;  // 00

		// override (NiObject)
		const NiRTTI* GetRTTI() const override;                          // 02
		void          LoadBinary(NiStream& a_stream) override;           // 18
		void          LinkObject(NiStream& a_stream) override;           // 19
		bool          RegisterStreamables(NiStream& a_stream) override;  // 1A
		void          SaveBinary(NiStream& a_stream) override;           // 1B
		bool          IsEqual(NiObject* a_object) override;              // 1C

		// add
		virtual void                        SetActiveVertexCount(std::uint16_t a_count);  // 25 - { return; }
		[[nodiscard]] virtual std::uint16_t GetActiveVertexCount() const;                 // 26 - { return vertices; }
		virtual NiTriStripsData*            AsTriStripsData();                            // 27 - { return 0; }
		virtual NiTriShapeData*             AsTriShapeData();                             // 28 - { return 0; }
		virtual void                        Unk_29(void) = 0;                             // 29

		RUNTIME_DATA_ACCESSOR_EX(GEOMETRY_DATA_RUNTIME_DATA, GetGeometryDataRuntimeData, 0x28, 0x40);

		// members
		std::uint16_t                           vertices;    // 10
		std::uint16_t                           id;          // 12
		REX::TEnumSet<DirtyFlag, std::uint16_t> dirtyFlags;  // 14
		REX::TEnumSet<DataFlag, std::uint16_t>  dataFlags;   // 16
		NiBound                                 bound;       // 18
#ifndef SKYRIM_CROSS_VR
#	ifdef EXCLUSIVE_SKYRIM_VR
		NiPoint3 unkVr28;  // 28 - VR inserts a box after bound (compare BSGeometry::VR_MODEL_BOUND_BOX)
		NiPoint3 unkVr34;  // 34
#	endif
		RUNTIME_DATA_CONTENT;  // 28, 40
#endif
	};
	STATIC_ASSERT_SIZE(NiGeometryData, 0x68, 0x68, 0x80, 0x28);
}
#undef RUNTIME_DATA_CONTENT
