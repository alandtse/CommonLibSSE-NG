#pragma once

#include "RE/B/BSParticleShaderObjectEmitter.h"
#include "RE/B/BSTArray.h"

namespace RE
{
	class BSGeometry;

	class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSParticleShaderGeometryEmitter;
		inline static constexpr auto VTABLE = VTABLE_BSParticleShaderGeometryEmitter;

		struct GeometryEntry
		{
		public:
			// members
			NiPointer<BSGeometry> geometry;     // 00
			std::uint8_t          unk08[0x18];  // 08
		};
		static_assert(sizeof(GeometryEntry) == 0x20);

		~BSParticleShaderGeometryEmitter() override;  // 00

		// override (BSParticleShaderObjectEmitter)
		bool          Generate(bool a_arg1, NiPoint3& a_arg2, NiPoint3& a_arg3) override;                                                                                // 03
		void          CollectObjects(NiAVObject* a_targetRoot, std::uint16_t a_depthLimit, std::uint16_t a_arg3, bool a_nodeFilterFunc(const BSFixedString&)) override;  // 04
		std::uint32_t GetObjectCount() override;                                                                                                                         // 05
		NiAVObject*   GetObjectAt(std::size_t a_index) override;                                                                                                         // 06

		// members
		BSTArray<GeometryEntry> geometries;  // EE0
	};
	static_assert(sizeof(BSParticleShaderGeometryEmitter) == 0xEF8);
}
