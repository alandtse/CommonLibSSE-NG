#pragma once

#include "RE/E/EmotionTypes.h"

namespace RE
{
	class BGSLoadGameBuffer;
	class BGSSaveFormBuffer;
	class BGSScene;
	class TESFile;
	class TESObjectREFR;
	class TESPackage;

	class BGSSceneAction
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSSceneAction;
		inline static constexpr auto VTABLE = VTABLE_BGSSceneAction;

		enum class Type
		{
			kDialogue = 0,
			kPackage = 1,
			kTimer = 2
		};

		enum class Flag
		{
			kNone = 0,
			kFaceTarget = 1 << 15,
			kLooping = 1 << 16,
			kHeadTrackPlayer = 1 << 17
		};

		virtual ~BGSSceneAction();  // 00

		// add
		virtual bool                        LoadSceneAction(TESFile* a_mod);                                         // 01
		virtual void                        InitItem(BGSScene* a_scene);                                             // 02
		virtual void                        Unk_03(void);                                                            // 03 - { return; }
		virtual void                        ClearFlags();                                                            // 04 - { flags = kNone; }
		[[nodiscard]] virtual bool          Loops() const;                                                           // 05 - { return false; }
		[[nodiscard]] virtual bool          FacesTarget() const;                                                     // 06 - { return true; }
		[[nodiscard]] virtual Type          GetType() const = 0;                                                     // 07
		virtual bool                        Unk_08(BGSScene* a_scene, TESPackage* a_package, TESObjectREFR* a_ref);  // 08 - { return 0; }
		virtual void                        LoadBuffer(void* a_arg1, BGSLoadGameBuffer* a_buf);                      // 09
		virtual void                        SaveBuffer(BGSSaveFormBuffer* a_buf);                                    // 0A
		virtual void                        ClearActiveFlags();                                                      // 0B - { unk14 &= 0xFC; }
		virtual void                        Unk_0C(BGSScene* a_scene);                                               // 0C - { return; }
		virtual void                        ResetActionData(BGSScene* a_scene);                                      // 0D
		[[nodiscard]] virtual EmotionType   GetEmotionType() const;                                                  // 0E - { return kNeutral; }
		[[nodiscard]] virtual std::uint32_t GetEmotionValue() const;                                                 // 0F - { return 0; }
		virtual void                        StartAction(BGSScene* a_scene);                                          // 10 - { unk14 |= 1; }
		virtual void                        EndAction(BGSScene* a_scene);                                            // 11
		virtual void                        Unk_12(BGSScene* a_scene);                                               // 12 - { return; }
		virtual void                        Update(BGSScene* a_scene);                                               // 13 - { return; }

		// members
		std::uint32_t                      actorID;     // 08 - ALID
		std::uint16_t                      startPhase;  // 0C - SNAM
		std::uint16_t                      endPhase;    // 0E - ENAM
		REX::TEnumSet<Flag, std::uint32_t> flags;       // 10
		std::uint8_t                       unk14;       // 14
		std::uint8_t                       unk15;       // 15
		std::uint16_t                      unk16;       // 16
		std::uint32_t                      index;       // 18 - INAM
		std::uint32_t                      unk1C;       // 1C
	};
	static_assert(sizeof(BGSSceneAction) == 0x20);
}
