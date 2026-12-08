#pragma once

#include "RE/B/BSShader.h"

namespace RE
{
	class BSParticleShader : public BSShader
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSParticleShader;
		inline static constexpr auto VTABLE = VTABLE_BSParticleShader;

		static BSParticleShader* GetSingleton()
		{
			static REL::Relocation<BSParticleShader**> singleton{ RELOCATION_ID(528370, 415316) };
			return *singleton;
		}

		~BSParticleShader() override;  // 00

		// override (BSShader)
		bool SetupTechnique(std::uint32_t a_technique) override;                                  // 02
		void RestoreTechnique(std::uint32_t a_technique) override;                                // 03
		void SetupGeometry(BSRenderPass* a_currentPass, std::uint32_t a_flags) override;          // 06
		void RestoreGeometry(BSRenderPass* a_currentPass, std::uint32_t a_renderFlags) override;  // 07
	};
	static_assert(sizeof(BSParticleShader) == 0x90);
}
