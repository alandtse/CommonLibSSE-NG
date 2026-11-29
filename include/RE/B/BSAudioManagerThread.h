#pragma once

#include "RE/B/BSThread.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSAudioManagerThread : public BSThread
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSAudioManagerThread;
		inline static constexpr auto VTABLE = VTABLE_BSAudioManagerThread;

		~BSAudioManagerThread() override;  // 00

		// override (BSThread)
		std::uint32_t ThreadProc() override;  // 01

		struct AUDIO_THREAD_RUNTIME_DATA
		{
#define AUDIO_THREAD_RUNTIME_DATA_CONTENT \
	void*         semaphore1; /* 00 */    \
	void*         semaphore2; /* 08 */    \
	bool          unk60;      /* 10 */    \
	bool          unk61;      /* 11 */    \
	std::byte     pad62[2];   /* 12 */    \
	std::uint32_t sleepTime;  /* 14 */

			AUDIO_THREAD_RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(AUDIO_THREAD_RUNTIME_DATA) == 0x18);

		RUNTIME_DATA_ACCESSOR_EX(AUDIO_THREAD_RUNTIME_DATA, GetAudioThreadRuntimeData, 0x50, 0x58);

		// members
#ifndef SKYRIM_CROSS_VR
		AUDIO_THREAD_RUNTIME_DATA_CONTENT;  // 50, 58
#endif
	};
	STATIC_ASSERT_SIZE(BSAudioManagerThread, 0x68, 0x68, 0x70, 0x50, 0x68);
}
#undef AUDIO_THREAD_RUNTIME_DATA_CONTENT
