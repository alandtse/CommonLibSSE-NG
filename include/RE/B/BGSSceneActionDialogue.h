#pragma once

#include "RE/B/BGSSceneAction.h"

namespace RE
{
	class TESTopic;

	class BGSSceneActionDialogue : public BGSSceneAction
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSSceneActionDialogue;
		inline static constexpr auto VTABLE = VTABLE_BGSSceneActionDialogue;
		inline static constexpr auto TYPE = Type::kDialogue;

		~BGSSceneActionDialogue() override;  // 00

		// override (BGSSceneAction)
		bool          LoadSceneAction(TESFile* a_mod) override;                     // 01
		void          InitItem(BGSScene* a_scene) override;                         // 02
		void          Unk_03(void) override;                                        // 03
		bool          Loops() const override;                                       // 05 - { return (flags >> 16) & 1; }
		bool          FacesTarget() const override;                                 // 06 - { return (flags >> 15) & 1; }
		Type          GetType() const override;                                     // 07 - { return kDialogue; }
		void          LoadBuffer(void* a_arg1, BGSLoadGameBuffer* a_buf) override;  // 09
		void          SaveBuffer(BGSSaveFormBuffer* a_buf) override;                // 0A
		void          ClearActiveFlags() override;                                  // 0B
		void          Unk_0C(BGSScene* a_scene) override;                           // 0C
		EmotionType   GetEmotionType() const override;                              // 0E - { return emotionType; }
		std::uint32_t GetEmotionValue() const override;                             // 0F - { return emotionValue; }
		void          StartAction(BGSScene* a_scene) override;                      // 10
		void          EndAction(BGSScene* a_scene) override;                        // 11
		void          Update(BGSScene* a_scene) override;                           // 13

		// members
		TESTopic*     topic;             // 20 - DATA
		std::int32_t  headtrackActorID;  // 28 - HTID
		float         loopingMax;        // 2C - DMAX
		float         loopingMin;        // 30 - DMIN
		std::uint32_t unk34;             // 34
		EmotionType   emotionType;       // 38 - DEMO
		std::uint32_t emotionValue;      // 3C - DEMA
	};
	static_assert(sizeof(BGSSceneActionDialogue) == 0x40);
}
