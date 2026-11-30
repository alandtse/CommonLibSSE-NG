#pragma once

#include "RE/B/BSSoundHandle.h"
#include "RE/T/TESWeather.h"

namespace RE
{
	class SkySound
	{
	public:
		bool TryResetTimer(std::uint32_t a_delayMS)
		{
			using func_t = decltype(&SkySound::TryResetTimer);
			static REL::Relocation<func_t> func{ RELOCATION_ID(25673, 26216) };
			return func(this, a_delayMS);
		}

		void Update(float a_volume)
		{
			using func_t = decltype(&SkySound::Update);
			static REL::Relocation<func_t> func{ RELOCATION_ID(25674, 26217) };
			func(this, a_volume);
		}

		// members
		BSSoundHandle                                       sound;        // 00
		std::uint32_t                                       pad0C;        // 0C
		TESWeather*                                         weather;      // 10
		REX::TEnumSet<TESWeather::SoundType, std::uint32_t> type;         // 18
		FormID                                              soundFormID;  // 1C
		std::uint32_t                                       nextTick;     // 20 - GetTickCount deadline in the low 31 bits
		std::uint32_t                                       pad24;        // 24
	};
	static_assert(sizeof(SkySound) == 0x28);
}
