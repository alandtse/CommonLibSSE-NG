#pragma once

#include "RE/B/BSParticleShaderObjectEmitter.h"
#include "RE/N/NiTArray.h"

namespace RE
{
	class BSParticleShaderCollisionEmitter : public BSParticleShaderObjectEmitter
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSParticleShaderCollisionEmitter;
		inline static constexpr auto VTABLE = VTABLE_BSParticleShaderCollisionEmitter;

		~BSParticleShaderCollisionEmitter() override;  // 00

		// override (BSParticleShaderObjectEmitter)
		bool          Generate(bool a_arg1, NiPoint3& a_arg2, NiPoint3& a_arg3) override;                                                                                // 03
		void          CollectObjects(NiAVObject* a_targetRoot, std::uint16_t a_depthLimit, std::uint16_t a_arg3, bool a_nodeFilterFunc(const BSFixedString&)) override;  // 04
		std::uint32_t GetObjectCount() override;                                                                                                                         // 05
		NiAVObject*   GetObjectAt(std::size_t a_index) override;                                                                                                         // 06

		// members
		NiTObjectArray<NiPointer<NiAVObject>> objects;  // EE0
	};
	static_assert(sizeof(BSParticleShaderCollisionEmitter) == 0xEF8);
}
