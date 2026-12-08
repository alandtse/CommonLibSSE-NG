#pragma once

#include "RE/B/BSParticleShaderObjectEmitter.h"

namespace RE
{
	class BSParticleShaderRayEmitter : public BSParticleShaderObjectEmitter
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSParticleShaderRayEmitter;
		inline static constexpr auto VTABLE = VTABLE_BSParticleShaderRayEmitter;

		~BSParticleShaderRayEmitter() override;  // 00

		// override (BSParticleShaderObjectEmitter)
		bool Generate(bool a_arg1, NiPoint3& a_arg2, NiPoint3& a_arg3) override;                                                                                // 03
		void CollectObjects(NiAVObject* a_targetRoot, std::uint16_t a_depthLimit, std::uint16_t a_arg3, bool a_nodeFilterFunc(const BSFixedString&)) override;  // 04

		// members
		std::uint64_t unkEE0;  // EE0
		float         extent;  // EE8
		std::uint32_t padEEC;  // EEC
	};
	static_assert(sizeof(BSParticleShaderRayEmitter) == 0xEF0);
}
