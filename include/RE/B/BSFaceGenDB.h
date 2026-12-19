#pragma once

#include "RE/B/BSFixedString.h"
#include "RE/B/BSTArray.h"

namespace RE
{
	class NiAVObject;

	namespace BSFaceGenDB::TRI::DBTraits
	{
		struct MorphVertex
		{
		public:
			std::int16_t x;  // 0
			std::int16_t y;  // 2
			std::int16_t z;  // 4
		};
		static_assert(sizeof(MorphVertex) == 0x6);

		struct MorphData
		{
		public:
			void ApplyToBaseData(NiAVObject* a_object, float a_weight);
			void ApplyToGeometry(NiAVObject* a_object, float a_weight);

			// members
			BSFixedString         morphName;      // 00
			std::uint8_t          type;           // 08 - 0
			std::uint8_t          pad09;          // 09
			std::uint16_t         pad0A;          // 0A
			std::uint32_t         pad0C;          // 0C
			BSTArray<MorphVertex> diffData;       // 10 - diffVertexNum deltas, then runByteNum signed run bytes
			float                 baseDiff;       // 28 - scale applied to each delta
			std::uint32_t         diffVertexNum;  // 2C
			std::uint32_t         baseVertexNum;  // 30
			std::uint32_t         runByteNum;     // 34 - a negative run byte skips 4*n vertices, a positive one applies 4*n deltas
		};
		static_assert(sizeof(MorphData) == 0x38);

		struct StatMorphData
		{
		public:
			void ApplyToBaseData(NiAVObject* a_object, float a_weight);
			void ApplyToGeometry(NiAVObject* a_object, float a_weight);

			// members
			BSFixedString           morphName;      // 00
			std::uint8_t            type;           // 08 - 1
			std::uint8_t            pad09;          // 09
			std::uint16_t           pad0A;          // 0A
			std::uint32_t           pad0C;          // 0C
			std::uint32_t           vertexStart;    // 10 - first target vertex in the base morph data
			std::uint32_t           pad14;          // 14
			BSTArray<std::uint32_t> vertexIndices;  // 18 - mesh vertex moved toward each target
		};
		static_assert(sizeof(StatMorphData) == 0x30);
	}
}
