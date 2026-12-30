#pragma once

#include "RE/N/NiTriBasedGeomData.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class NiTriStripsData : public NiTriBasedGeomData
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiTriStripsData;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiTriStripsData;
		inline static constexpr auto VTABLE = VTABLE_NiTriStripsData;

		~NiTriStripsData() override;  // 00

		// override (NiTriBasedGeomData)
		const NiRTTI*               GetRTTI() const override;                                                                                                                                     // 02
		void                        LoadBinary(NiStream& a_stream) override;                                                                                                                      // 18
		void                        LinkObject(NiStream& a_stream) override;                                                                                                                      // 19
		bool                        RegisterStreamables(NiStream& a_stream) override;                                                                                                             // 1A
		void                        SaveBinary(NiStream& a_stream) override;                                                                                                                      // 1B
		bool                        IsEqual(NiObject* a_object) override;                                                                                                                         // 1C
		[[nodiscard]] std::uint32_t GetBlockAllocationSize() const override;                                                                                                                      // 21
		NiTriStripsData*            AsTriStripsData() override;                                                                                                                                   // 27 - { return this; }
		void                        CalculateNormals() override;                                                                                                                                  // 29
		void                        GetTriangleIndices(std::uint16_t a_triangle, std::uint16_t& a_i0, std::uint16_t& a_i1, std::uint16_t& a_i2) const override;                                   // 2C
		void                        GetStripData(std::uint16_t& a_strips, const std::uint16_t*& a_stripLengths, const std::uint16_t*& a_triList, std::uint32_t& a_triListLength) const override;  // 2D

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT              \
	std::uint16_t  numStrips;    /* 00 */ \
	std::uint16_t* stripLengths; /* 08 */ \
	std::uint16_t* stripLists;   /* 10 */

			RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x18);

		RUNTIME_DATA_ACCESSOR(RUNTIME_DATA, 0x70, 0x88);

#ifndef SKYRIM_CROSS_VR
		RUNTIME_DATA_CONTENT;  // 70, 88
#endif
	};
	STATIC_ASSERT_SIZE(NiTriStripsData, 0x88, 0x88, 0xA0, 0x28);
}
#undef RUNTIME_DATA_CONTENT
