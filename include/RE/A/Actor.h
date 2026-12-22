#pragma once

#include "RE/A/AIProcess.h"
#include "RE/A/AITimeStamp.h"
#include "RE/A/ActiveEffect.h"
#include "RE/A/ActorLOSLocation.h"
#include "RE/A/ActorState.h"
#include "RE/A/ActorValueOwner.h"
#include "RE/A/ActorValues.h"
#include "RE/B/BGSAttackData.h"
#include "RE/B/BGSBipedObjectForm.h"
#include "RE/B/BGSEntryPointPerkEntry.h"
#include "RE/B/BSPointerHandle.h"
#include "RE/B/BSPointerHandleSmartPointer.h"
#include "RE/B/BSSimpleList.h"
#include "RE/B/BSString.h"
#include "RE/B/BSTArray.h"
#include "RE/B/BSTEvent.h"
#include "RE/B/BSTSmartPointer.h"
#include "RE/B/BSTTuple.h"
#include "RE/D/DetectionPriorities.h"
#include "RE/E/EmotionTypes.h"
#include "RE/F/FormTypes.h"
#include "RE/I/IPostAnimationChannelUpdateFunctor.h"
#include "RE/M/MagicSystem.h"
#include "RE/M/MagicTarget.h"
#include "RE/N/NiMatrix3.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/T/TESNPC.h"
#include "RE/T/TESObjectREFR.h"

#include "REL/RuntimeDataAccessors.h"
#include "REX/W32/BASE.h"

namespace RE
{
	class NiAVObject;
	class NiNode;
	enum class FIGHT_REACTION;

	class ActorMagicCaster;
	class ActorMover;
	class IMovementParameters;
	class AIProcess;
	class bhkCharacterController;
	class bhkCharacterMoveFinishEvent;
	class BipedAnim;
	class BSTransformDeltaEvent;
	class CFilter;
	class CombatController;
	class CombatGroup;
	class ExtraDataList;
	class InventoryEntryData;
	class MovementControllerNPC;
	class MovementMessageActorCollision;
	class NiRefObject;
	class PackageLocation;
	class PerkEntryVisitor;
	class TESWorldSpace;
	class TrespassPackage;
	struct ActorMotionFeedbackData;
	struct ActorMotionFeedbackOutput;
	struct HighProcessData;
	struct MiddleHighProcessData;

	enum class SKILL_ACTION
	{
		kNormalUse = 0,
		kPowerAttack,
		kBash,
		kLockpickSuccess,
		kLockpickBroken
	};

	enum class ACTOR_CRITICAL_STAGE
	{
		kNone = 0,
		kGooStart = 1,
		kGooEnd = 2,
		kDisintegrateStart = 3,
		kDisintegrateEnd = 4,

		kTotal
	};

	struct Modifiers
	{
	public:
		// members
		float modifiers[ACTOR_VALUE_MODIFIERS::kTotal];  // 0
	};
	static_assert(sizeof(Modifiers) == 0xC);

	struct ActorValueStorage
	{
	public:
		template <class T>
		struct LocalMap
		{
		public:
			T* operator[](ActorValue a_actorValue)
			{
				return GetAt(static_cast<char>(a_actorValue));
			}

			const T* operator[](ActorValue a_actorValue) const
			{
				return GetAt(static_cast<char>(a_actorValue));
			}

			// members
			BSFixedString actorValues;  // 00
			T*            entries;      // 08

		private:
			[[nodiscard]] T* GetAt(char a_actorValue) const
			{
				// keys are stored as (actorValue + 1) so that 0 can terminate the
				// C-string; see SetBaseValue/GetBaseValue in the game binary.
				const auto key = static_cast<char>(a_actorValue + 1);
				auto       akVals = actorValues.data();
				if (akVals && entries) {
					std::uint32_t idx = 0;
					while (akVals[idx] != '\0') {
						if (akVals[idx] == key) {
							break;
						}
						++idx;
					}

					if (akVals[idx] != '\0') {
						return std::addressof(entries[idx]);
					}
				}
				return 0;
			}
		};
		static_assert(sizeof(LocalMap<float>) == 0x10);

		// members
		LocalMap<float>     baseValues;  // 00
		LocalMap<Modifiers> modifiers;   // 10
	};
	static_assert(sizeof(ActorValueStorage) == 0x20);

	NiSmartPointer(Actor);

	class Actor :
		public TESObjectREFR,                              // 000
		public MagicTarget,                                // 098, 0A0
		public ActorValueOwner,                            // 0B0, 0B8
		public ActorState,                                 // 0B8, 0C0
		public BSTEventSink<BSTransformDeltaEvent>,        // 0C8, 0D0
		public BSTEventSink<bhkCharacterMoveFinishEvent>,  // 0D0, 0D8
		public IPostAnimationChannelUpdateFunctor          // 0D8, 0E0
	{
	private:
		using EntryPoint = BGSEntryPointPerkEntry::EntryPoint;

	public:
		inline static constexpr auto RTTI = RTTI_Actor;
		inline static constexpr auto VTABLE = VTABLE_Actor;
		inline static constexpr auto FORMTYPE = FormType::ActorCharacter;

		struct SlotTypes
		{
			enum
			{
				kLeftHand = 0,
				kRightHand,
				kUnknown,
				kPowerOrShout,

				kTotal
			};
		};

		enum class BOOL_BITS
		{
			kNone = 0,
			kDelayUpdateScenegraph = 1 << 0,
			kProcessMe = 1 << 1,
			kMurderAlarm = 1 << 2,
			kHasSceneExtra = 1 << 3,
			kHeadingFixed = 1 << 4,
			kSpeakingDone = 1 << 5,
			kIgnoreChangeAnimationCall = 1 << 6,
			kSoundFileDone = 1 << 7,
			kVoiceFileDone = 1 << 8,
			kInTempChangeList = 1 << 9,
			kDoNotRunSayToCallback = 1 << 10,
			kDead = 1 << 11,
			kForceGreetingPlayer = 1 << 12,
			kForceUpdateQuestTarget = 1 << 13,
			kSearchingInCombat = 1 << 14,
			kAttackOnNextTheft = 1 << 15,
			kEvpBuffered = 1 << 16,
			kResetAI = 1 << 17,
			kInWater = 1 << 18,
			kSwimming = 1 << 19,
			kVoicePausedByScript = 1 << 20,
			kWasInFrustrum = 1 << 21,
			kShouldRotateToTrack = 1 << 22,
			kSetOnDeath = 1 << 23,
			kDoNotPadVoice = 1 << 24,
			kFootIKInRange = 1 << 25,
			kPlayerTeammate = 1 << 26,
			kGivePlayerXP = 1 << 27,
			kSoundCallbackSuccess = 1 << 28,
			kUseEmotion = 1 << 29,
			kGuard = 1 << 30,
			kParalyzed = 1 << 31
		};

		enum class BOOL_FLAGS
		{
			kNone = 0,
			kScenePackage = 1 << 0,
			kIsAMount = 1 << 1,
			kMountPointClear = 1 << 2,
			kGettingOnOffMount = 1 << 3,
			kInRandomScene = 1 << 4,
			kNoBleedoutRecovery = 1 << 5,
			kInBleedoutAnimation = 1 << 6,
			kCanDoFavor = 1 << 7,
			kShouldAnimGraphUpdate = 1 << 8,
			kCanSpeakToEssentialDown = 1 << 9,
			kBribedByPlayer = 1 << 10,
			kAngryWithPlayer = 1 << 11,
			kIsTrespassing = 1 << 12,
			kCanSpeak = 1 << 13,
			kIsInKillMove = 1 << 14,
			kAttackOnSight = 1 << 15,
			kIsCommandedActor = 1 << 16,
			kForceOneAnimgraphUpdate = 1 << 17,
			kEssential = 1 << 18,
			kProtected = 1 << 19,
			kAttackingDisabled = 1 << 20,
			kCastingDisabled = 1 << 21,
			kSceneHeadTrackRotation = 1 << 22,
			kForceIncMinBoneUpdate = 1 << 23,
			kCrimeSearch = 1 << 24,
			kMovingIntoLoadedArea = 1 << 25,
			kDoNotShowOnStealthMeter = 1 << 26,
			kMovementBlocked = 1 << 27,
			kAllowInstantFurniturePopInPlayerCell = 1 << 28,
			kForceAnimGraphUpdate = 1 << 29,
			kCheckAddEffectDualCast = 1 << 30,
			kUnderwater = 1 << 31
		};

		struct ChangeFlags
		{
			enum ChangeFlag : std::uint32_t
			{
				kLifeState = 1 << 10,
				kPackageExtraData = 1 << 11,
				kMerchantContainer = 1 << 12,
				kDismemberedLimbs = 1 << 17,
				kLeveledActor = 1 << 18,
				kDispModifiers = 1 << 19,
				kTempModifiers = 1 << 20,
				kDamageModifiers = 1 << 21,
				kOverrideModifiers = 1 << 22,
				kPermanentModifiers = 1 << 23,
			};
		};

		struct RecordFlags
		{
			enum RecordFlag : std::uint32_t
			{
				kDeleted = 1 << 5,
				kStartsDead = 1 << 9,
				kPersistent = 1 << 10,
				kInitiallyDisabled = 1 << 11,
				kIgnored = 1 << 12,
				kNoAIAcquire = 1 << 25,
				kDontHavokSettle = 1 << 29
			};
		};

		class ForEachSpellVisitor
		{
		public:
			inline static constexpr auto RTTI = RTTI_Actor__ForEachSpellVisitor;
			inline static constexpr auto VTABLE = VTABLE_Actor__ForEachSpellVisitor;

			virtual ~ForEachSpellVisitor() = default;  // 00

			// add
			virtual BSContainer::ForEachResult Visit(SpellItem* a_spell) = 0;  // 01
		};

		~Actor() override;  // 000

		// override (TESObjectREFR)
		void                                 SaveGame(BGSSaveFormBuffer* a_buf) override;                                                                                                                                                                          // 00E
		void                                 LoadGame(BGSLoadFormBuffer* a_buf) override;                                                                                                                                                                          // 00F
		void                                 InitLoadGame(BGSLoadFormBuffer* a_buf) override;                                                                                                                                                                      // 010
		void                                 FinishLoadGame(BGSLoadFormBuffer* a_buf) override;                                                                                                                                                                    // 011
		void                                 Revert(BGSLoadFormBuffer* a_buf) override;                                                                                                                                                                            // 012
		void                                 InitItemImpl() override;                                                                                                                                                                                              // 013
		void                                 SetDelete(bool a_set) override;                                                                                                                                                                                       // 023
		void                                 Predestroy() override;                                                                                                                                                                                                // 03B
		[[nodiscard]] BGSLocation*           GetEditorLocation1() const override;                                                                                                                                                                                  // 03C - { return editorLocation; }
		[[nodiscard]] bool                   GetEditorLocation2(NiPoint3& a_outPos, NiPoint3& a_outRot, TESForm*& a_outWorldOrCell, TESObjectCELL* a_fallback) override;                                                                                           // 03D
		void                                 ForceEditorLocation(BGSLocation* a_location) override;                                                                                                                                                                // 03E - { editorLocation = a_location; }
		void                                 Update3DPosition(bool a_warp) override;                                                                                                                                                                               // 03F
		void                                 UpdateSoundCallBack(bool a_endSceneAction) override;                                                                                                                                                                  // 040
		bool                                 SetDialogueWithPlayer(bool a_flag, bool a_forceGreet, TESTopicInfo* a_topic) override;                                                                                                                                // 041
		[[nodiscard]] BGSAnimationSequencer* GetSequencer(void) const override;                                                                                                                                                                                    // 045 - { return currentProcess->high->animSequencer; }
		[[nodiscard]] bool                   HasKeywordHelper(const BGSKeyword* a_keyword) const override;                                                                                                                                                         // 048
		[[nodiscard]] TESPackage*            CheckForCurrentAliasPackage() override;                                                                                                                                                                               // 049 - { return 0; }
		[[nodiscard]] BGSScene*              GetCurrentScene() const override;                                                                                                                                                                                     // 04A
		void                                 SetCurrentScene(BGSScene* a_scene) override;                                                                                                                                                                          // 04B
		bool                                 UpdateInDialogue(DialogueResponse* a_response, bool a_unused) override;                                                                                                                                               // 04C
		[[nodiscard]] BGSDialogueBranch*     GetExclusiveBranch() const override;                                                                                                                                                                                  // 04D - { return exclusiveBranch; }
		void                                 SetExclusiveBranch(BGSDialogueBranch* a_branch) override;                                                                                                                                                             // 04E - { exclusiveBranch = a_arg1; }
		void                                 StopCurrentDialogue(void) override;                                                                                                                                                                                   // 04F
		[[nodiscard]] NiPoint3               GetStartingAngle() const override;                                                                                                                                                                                    // 052
		[[nodiscard]] NiPoint3               GetStartingLocation() const override;                                                                                                                                                                                 // 053
		ObjectRefHandle                      RemoveItem(TESBoundObject* a_item, std::int32_t a_count, ITEM_REMOVE_REASON a_reason, ExtraDataList* a_extraList, TESObjectREFR* a_moveToRef, const NiPoint3* a_dropLoc = 0, const NiPoint3* a_rotate = 0) override;  // 056
		bool                                 AddWornItem(TESBoundObject* a_item, std::int32_t a_count, bool a_forceEquip, std::uint32_t a_arg4, std::uint32_t a_arg5) override;                                                                                    // 057
		void                                 DoTrap1(TrapData& a_data) override;                                                                                                                                                                                   // 058
		void                                 DoTrap2(TrapEntry* a_trap, TargetEntry* a_target) override;                                                                                                                                                           // 059
		void                                 AddObjectToContainer(TESBoundObject* a_object, ExtraDataList* a_extraList, std::int32_t a_count, TESObjectREFR* a_fromRefr) override;                                                                                 // 05A
		[[nodiscard]] NiPoint3               GetLookingAtLocation() const override;                                                                                                                                                                                // 05B
		[[nodiscard]] MagicCaster*           GetMagicCaster(MagicSystem::CastingSource a_source) override;                                                                                                                                                         // 05C
		[[nodiscard]] MagicTarget*           GetMagicTarget() override;                                                                                                                                                                                            // 05D - { return static_cast<MagicTarget*>(this); }
		[[nodiscard]] bool                   IsChild() const override;                                                                                                                                                                                             // 05E - { return false; }
		BSFaceGenAnimationData*              GetFaceGenAnimationData() override;                                                                                                                                                                                   // 063
		bool                                 DetachHavok(NiAVObject* a_obj3D) override;                                                                                                                                                                            // 065
		void                                 InitHavok() override;                                                                                                                                                                                                 // 066
		void                                 Unk_67(void) override;                                                                                                                                                                                                // 067 - related to vampire lord cape
		void                                 Unk_68(void) override;                                                                                                                                                                                                // 068 - verlet physics
		void                                 Unk_69(void) override;                                                                                                                                                                                                // 069 - verlet physics
		NiAVObject*                          Load3D(bool a_arg1) override;                                                                                                                                                                                         // 06A
		void                                 Set3D(NiAVObject* a_object, bool a_queue3DTasks = true) override;                                                                                                                                                     // 06C
		bool                                 PopulateGraphProjectsToLoad(NiNode* a_root, BSScrapArray<BSStaticStringT<260>>& a_projects) const override;                                                                                                           // 072
		[[nodiscard]] NiPoint3               GetBoundMin() const override;                                                                                                                                                                                         // 073
		[[nodiscard]] NiPoint3               GetBoundMax() const override;                                                                                                                                                                                         // 074
		std::uint32_t                        GetEquippedWeaponTypeValue() override;                                                                                                                                                                                // 075
		bool                                 RefreshEquippedHandItems(NiAVObject* a_root) override;                                                                                                                                                                // 078
		void                                 ModifyAnimationUpdateData(BSAnimationUpdateData& a_data) override;                                                                                                                                                    // 079
		bool                                 ShouldSaveAnimationOnUnloading() const override;                                                                                                                                                                      // 07A - { return false; }
		bool                                 ShouldSaveAnimationOnSaving() const override;                                                                                                                                                                         // 07B
		bool                                 ShouldPerformRevert() const override;                                                                                                                                                                                 // 07C
		void                                 UpdateAnimation(float a_delta) override;                                                                                                                                                                              // 07D
		// VR inserts extra vtable entries relative to SE/AE past this point, so a single
		// compile-time ordinal can't address all three runtimes; each function below resolves
		// its real per-runtime slot via RelocateVirtual instead.
		SKYRIM_REL_VR_VIRTUAL void               RemoveWeapon(BIPED_OBJECT equipIndex);                        // SE/AE 0x82, VR 0x83
		SKYRIM_REL_VR_VIRTUAL void               SetObjectReference(TESBoundObject* a_object);                 // SE/AE 0x84, VR 0x85
		SKYRIM_REL_VR_VIRTUAL void               MoveHavok(bool a_forceRec);                                   // SE/AE 0x85, VR 0x86
		SKYRIM_REL_VR_VIRTUAL void               GetLinearVelocity(NiPoint3& a_velocity) const;                // SE/AE 0x86, VR 0x87
		SKYRIM_REL_VR_VIRTUAL void               SetActionComplete(bool a_set);                                // SE/AE 0x87, VR 0x88
		SKYRIM_REL_VR_VIRTUAL void               Disable();                                                    // SE/AE 0x89, VR 0x8A
		SKYRIM_REL_VR_VIRTUAL void               ResetInventory(bool a_leveledOnly);                           // SE/AE 0x8A, VR 0x8B
		SKYRIM_REL_VR_VIRTUAL NiNode*            GetFireNode();                                                // SE/AE 0x8B, VR 0x8C
		SKYRIM_REL_VR_VIRTUAL void               SetFireNode(NiNode* a_fireNode);                              // SE/AE 0x8C, VR 0x8D
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool OnAddCellPerformQueueReference(TESObjectCELL& a_cell) const;  // SE/AE 0x90, VR 0x91
		SKYRIM_REL_VR_VIRTUAL void               DoMoveToHigh();                                               // SE/AE 0x91, VR 0x92
		SKYRIM_REL_VR_VIRTUAL void               TryMoveToMiddleLow();                                         // SE/AE 0x92, VR 0x93
		SKYRIM_REL_VR_VIRTUAL bool               TryChangeSkyCellActorsProcessLevel();                         // SE/AE 0x93, VR 0x94
		SKYRIM_REL_VR_VIRTUAL void               TryUpdateActorLastSeenTime();                                 // SE/AE 0x95, VR 0x96
#ifndef SKYRIM_CROSS_VR
		void Unk_96(void) override;  // SE/AE 0x96, VR 0x97
#endif
		SKYRIM_REL_VR_VIRTUAL void                   SetParentCell(TESObjectCELL* a_cell);                                                                            // SE/AE 0x98, VR 0x99
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool     IsDead(bool a_notEssential = true) const;                                                                        // SE/AE 0x99, VR 0x9A
		SKYRIM_REL_VR_VIRTUAL bool                   ProcessInWater(hkpCollidable* a_collidable, float a_waterHeight, float a_deltaTime);                             // SE/AE 0x9C, VR 0x9D
		SKYRIM_REL_VR_VIRTUAL bool                   ApplyCurrent(float a_velocityTime, const hkVector4& a_velocity);                                                 // SE/AE 0x9D, VR 0x9E
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL TESAmmo* GetCurrentAmmo() const;                                                                                          // SE/AE 0x9E, VR 0x9F
		SKYRIM_REL_VR_VIRTUAL void                   UnequipItem(std::uint64_t a_arg1, TESBoundObject* a_object, std::uint32_t a_count, ExtraDataList* a_extraList);  // SE/AE 0xA1, VR 0xA2

		// override (BSTEventSink<BSAnimationGraphEvent>)
		BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent* a_event, BSTEventSource<BSAnimationGraphEvent>* a_dispatcher) override;  // 01

		// override (IAnimationGraphManagerHolder)
		bool          NotifyAnimationGraph(const BSFixedString& a_eventName) override;                                                                              // 01
		bool          GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_out) const override;                                                 // 02
		bool          SetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& a_in) override;                                                        // 03
		bool          ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph>& a_out) override;                                                                // 05
		void          Unk_06(void) override;                                                                                                                        // 06
		void          Unk_07(void) override;                                                                                                                        // 07
		bool          SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& a_animGraph) override;                                                        // 08
		bool          CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel>>& animGraphChannels) override;                                  // 0A
		void          PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& a_animGraphMgr) override;                                           // 0B
		void          Unk_0C(void) override;                                                                                                                        // 0C
		void          PostChangeAnimationManager(const BSTSmartPointer<BShkbAnimationGraph>& a_arg1, const BSTSmartPointer<BShkbAnimationGraph>& a_arg2) override;  // 0D
		void          Unk_0E(void) override;                                                                                                                        // 0E
		std::uint32_t GetGraphVariableCacheSize() const override;                                                                                                   // 0F
		bool          GetGraphVariableImpl1(const BSFixedString& a_variableName, float& a_out) const override;                                                      // 10
		bool          GetGraphVariableImpl2(const BSFixedString& a_variableName, std::int32_t& a_out) const override;                                               // 11
		bool          GetGraphVariableImpl3(const BSFixedString& a_variableName, bool& a_out) const override;                                                       // 12

		// override (MagicTarget)
		bool                 AddTarget(AddTargetData& a_targetData) override;                  // 001
		[[nodiscard]] Actor* GetTargetStatsObject() override;                                  // 002 - { return this; }
		[[nodiscard]] bool   MagicTargetIsActor() const override;                              // 003 - { return true; }
		bool                 IsInvulnerable() override;                                        // 004
		void                 InvalidateCommandedActorEffect(ActiveEffect* a_effect) override;  // 005
		bool                 CanAddActiveEffect() override;                                    // 006
#if defined(EXCLUSIVE_SKYRIM_FLAT)
		[[nodiscard]] BSSimpleList<ActiveEffect*>* GetActiveEffectList() override;  // 007
#else
		void* GetActiveEffectListNative() override;  // 007
#endif
		void  EffectAdded(ActiveEffect* a_effect) override;                                                  // 008
		void  EffectRemoved(ActiveEffect* a_effect) override;                                                // 009
		float CheckResistance(MagicItem* a_magicItem, Effect* a_effect, TESBoundObject* a_object) override;  // 00A
		bool  CheckAbsorb(Actor* a_actor, MagicItem* a_magicItem, const Effect* a_effect) override;          // 00B

		// override (ActorValueOwner)
		float GetActorValue(ActorValue a_akValue) const override;                                            // 01
		float GetPermanentActorValue(ActorValue a_akValue) const override;                                   // 02
		float GetBaseActorValue(ActorValue a_akValue) const override;                                        // 03
		void  SetBaseActorValue(ActorValue a_akValue, float a_value) override;                               // 04
		void  ModBaseActorValue(ActorValue a_akValue, float a_value) override;                               // 05
		void  ModActorValue(ACTOR_VALUE_MODIFIER a_modifier, ActorValue a_akValue, float a_value) override;  // 06

		// override (ActorState)
		std::uint32_t              DoGetNumericID() override;                                                                     // 01
		void                       DoGetPathingLocation(BSPathingLocation& a_retLocation) override;                               // 02
		void                       DoGetLocation(NiPoint3& a_retLocation) override;                                               // 03
		void                       DoGetEulerAngles(NiPoint3& a_retAngles) override;                                              // 04
		float                      DoGetMovementSpeed() override;                                                                 // 05
		float                      DoGetRotationSpeed() override;                                                                 // 06
		void                       DoGetMovementRotation(NiPoint3& a_retMovementRotation) override;                               // 07
		bool                       DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& a_retMaxSpeeds) override;                           // 08
		float                      DoGetMovementRadius() override;                                                                // 09
		float                      DoGetMovementWidth() override;                                                                 // 0A
		float                      DoGetMovementLength() override;                                                                // 0B
		float                      DoGetMovementHeight() override;                                                                // 0C
		float                      DoGetLookingHeight() override;                                                                 // 0D
		bool                       DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters>& a_parameters) override;  // 0E
		const IMovementParameters& DoGetDefaultMovementParameters() override;                                                     // 0F
		bool                       DoGetIdleThresholds(Movement::IdleThresholds& a_unk) override;                                 // 10
		hkpCharacterStateType      DoGetCharacterState() override;                                                                // 11
		bool                       DoGetMountedByPlayer() override;                                                               // 12
		bool                       DoGetUseVelocityObstacles() override;                                                          // 13
		bool                       SetWeaponMagicDrawn(bool a_drawn) override;                                                    // 15

		// override (BSTEventSink<BSTransformDeltaEvent>)
		BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent* a_event, BSTEventSource<BSTransformDeltaEvent>* a_eventSource) override;  // 01

		// override (BSTEventSink<bhkCharacterMoveFinishEvent>)
		BSEventNotifyControl ProcessEvent(const bhkCharacterMoveFinishEvent* a_event, BSTEventSource<bhkCharacterMoveFinishEvent>* a_eventSource) override;  // 01

		// override (IPostAnimationChannelUpdateFunctor)
		void Unk_01(void) override;  // 01

		// add
		SKYRIM_REL_VR_VIRTUAL void                FreeRequestedModels(void);                                             // 0A2
		SKYRIM_REL_VR_VIRTUAL void                PlayPickUpSound(TESBoundObject* a_object, bool a_pickup, bool a_use);  // 0A3
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float GetHeading(bool a_ignoreRaceSettings) const;                           // 0A4
#if defined(EXCLUSIVE_SKYRIM_VR)
		virtual void ModifyRotationZ(float a_delta);  // 0A6 - VR only
#elif defined(SKYRIM_CROSS_VR)
		// Virtual on VR only (real slot 0xA6); a no-op elsewhere.
		void ModifyRotationZ(float a_delta)
		{
			if (REL::Module::IsVR()) {
				REL::RelocateVirtual<decltype(&Actor::ModifyRotationZ)>(0, 0xA6, this, a_delta);
			}
		}
#endif
		SKYRIM_REL_VR_VIRTUAL void SetAvoidanceDisabled(bool a_set);                                                                                                                                                                      // 0A5 - { return; }
		SKYRIM_REL_VR_VIRTUAL void DrawWeaponMagicHands(bool a_draw);                                                                                                                                                                     // 0A6
		SKYRIM_REL_VR_VIRTUAL bool DetachCharController();                                                                                                                                                                                // 0A7
		SKYRIM_REL_VR_VIRTUAL bool RemoveCharController();                                                                                                                                                                                // 0A8
		SKYRIM_REL_VR_VIRTUAL void SetPosition(const NiPoint3& a_pos, bool a_updateCharController);                                                                                                                                       // 0A9
		SKYRIM_REL_VR_VIRTUAL void KillDying();                                                                                                                                                                                           // 0AA
		SKYRIM_REL_VR_VIRTUAL void Resurrect(bool a_resetInventory, bool a_attach3D);                                                                                                                                                     // 0AB
		SKYRIM_REL_VR_VIRTUAL bool PutActorOnMountQuick();                                                                                                                                                                                // 0AC
		SKYRIM_REL_VR_VIRTUAL void Update(float a_delta);                                                                                                                                                                                 // 0AD
		SKYRIM_REL_VR_VIRTUAL void UpdateNoAI(float a_delta);                                                                                                                                                                             // 0AE - { return UpdateActor3DPosition(); }
		SKYRIM_REL_VR_VIRTUAL void UpdateCharacterControllerSimulationSettings(bhkCharacterController& a_controller);                                                                                                                     // 0AF
		SKYRIM_REL_VR_VIRTUAL void PotentiallyFixRagdollState();                                                                                                                                                                          // 0B0
		SKYRIM_REL_VR_VIRTUAL void UpdateNonRenderSafe(float a_delta);                                                                                                                                                                    // 0B1
		SKYRIM_REL_VR_VIRTUAL void OnItemEquipped(bool a_playAnim);                                                                                                                                                                       // 0B2
		SKYRIM_REL_VR_VIRTUAL bool Unk_B3(void);                                                                                                                                                                                          // 0B3 - { return 1; }
		SKYRIM_REL_VR_VIRTUAL void Unk_B4(void);                                                                                                                                                                                          // 0B4
		SKYRIM_REL_VR_VIRTUAL void SetCrimeGoldValue(TESFaction* a_faction, bool a_violent, std::uint32_t a_amount);                                                                                                                      // 0B5
		SKYRIM_REL_VR_VIRTUAL std::int32_t  ModCrimeGoldValue(TESFaction* a_faction, bool a_violent, std::int32_t a_amount);                                                                                                              // 0B6
		SKYRIM_REL_VR_VIRTUAL void          RemoveCrimeGoldValue(TESFaction* a_faction, bool a_violent, std::int32_t a_amount);                                                                                                           // 0B7
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL std::uint32_t GetCrimeGoldValue(const TESFaction* a_faction) const;                                                                                                                           // 0B8
		SKYRIM_REL_VR_VIRTUAL void                        GoToPrison(TESFaction* a_faction, bool a_removeInventory, bool a_realJail);                                                                                                     // 0B9 - { return; }
		SKYRIM_REL_VR_VIRTUAL void                        ServePrisonTime();                                                                                                                                                              // 0BA - { return; }
		SKYRIM_REL_VR_VIRTUAL void                        PayFine(TESFaction* a_faction, bool a_goToJail, bool a_removeStolenItems);                                                                                                      // 0BB - { return; }
		SKYRIM_REL_VR_VIRTUAL bool                        GetCannibal();                                                                                                                                                                  // 0BC - { return false; }
		SKYRIM_REL_VR_VIRTUAL void                        SetCannibal(bool a_set);                                                                                                                                                        // 0BD - { return; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool          GetVampireFeed();                                                                                                                                                               // 0BE - { return false; }
		SKYRIM_REL_VR_VIRTUAL void                        SetVampireFeed(bool a_set);                                                                                                                                                     // 0BF - { return; }
		SKYRIM_REL_VR_VIRTUAL void                        InitiateVampireFeedPackage(Actor* a_target, TESObjectREFR* a_furniture);                                                                                                        // 0C0 - { return; }
		SKYRIM_REL_VR_VIRTUAL void                        InitiateCannibalPackage(Actor* a_target);                                                                                                                                       // 0C1 - { return; }
		SKYRIM_REL_VR_VIRTUAL void                        GetEyeVector(NiPoint3& a_origin, NiPoint3& a_direction, bool a_includeCameraOffset);                                                                                            // 0C2
		SKYRIM_REL_VR_VIRTUAL void                        SetRefraction(bool a_enable, float a_refraction);                                                                                                                               // 0C3
		SKYRIM_REL_VR_VIRTUAL void                        Unk_C4(void);                                                                                                                                                                   // 0C4 - { return; }
		SKYRIM_REL_VR_VIRTUAL void                        Unk_C5(void);                                                                                                                                                                   // 0C5 - { return 1; }
		SKYRIM_REL_VR_VIRTUAL std::int32_t            Unk_C6(void);                                                                                                                                                                       // 0C6
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float     GetAcrobatics() const;                                                                                                                                                              // 0C7 - { return 1.0; }
		SKYRIM_REL_VR_VIRTUAL bhkCharacterController* Move(float a_arg2, const NiPoint3& a_position);                                                                                                                                     // 0C8
		SKYRIM_REL_VR_VIRTUAL void                    Unk_C9(void);                                                                                                                                                                       // 0C9
		SKYRIM_REL_VR_VIRTUAL void                    OnArmorActorValueChanged();                                                                                                                                                         // 0CA - { return; }
		SKYRIM_REL_VR_VIRTUAL ObjectRefHandle         DropObject(const TESBoundObject* a_object, ExtraDataList* a_extraList, std::int32_t a_count, const NiPoint3* a_dropLoc = 0, const NiPoint3* a_rotate = 0);                          // 0CB
		SKYRIM_REL_VR_VIRTUAL void                    PickUpObject(TESObjectREFR* a_object, std::int32_t a_count, bool a_arg3 = false, bool a_playSound = true);                                                                          // 0CC
		SKYRIM_REL_VR_VIRTUAL void                    AttachArrow(const BSTSmartPointer<BipedAnim>& a_biped);                                                                                                                             // 0CD
		SKYRIM_REL_VR_VIRTUAL void                    DetachArrow(const BSTSmartPointer<BipedAnim>& a_biped);                                                                                                                             // 0CE
		SKYRIM_REL_VR_VIRTUAL bool                    AddShout(TESShout* a_shout);                                                                                                                                                        // 0CF
		SKYRIM_REL_VR_VIRTUAL void                    UnlockWord(TESWordOfPower* a_power);                                                                                                                                                // 0D0 - { return; }
		SKYRIM_REL_VR_VIRTUAL bool                    Unk_D1(void* a_arg1);                                                                                                                                                               // 0D1
		SKYRIM_REL_VR_VIRTUAL std::uint32_t              UseAmmo(std::uint32_t a_shotCount);                                                                                                                                              // 0D2
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         CalculateCachedOwnerIsInCombatantFaction() const;                                                                                                                                // 0D3
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL CombatGroup* GetCombatGroup() const;                                                                                                                                                          // 0D4
		SKYRIM_REL_VR_VIRTUAL void                       SetCombatGroup(CombatGroup* a_group);                                                                                                                                            // 0D5
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         CheckValidTarget(TESObjectREFR& a_target);                                                                                                                                       // 0D6
		SKYRIM_REL_VR_VIRTUAL bool                       InitiateTresPassPackage(TrespassPackage* a_trespassPackage);                                                                                                                     // 0D7 - { return 0; }
		SKYRIM_REL_VR_VIRTUAL bool                       InitiateDialogue(Actor* a_target, PackageLocation* a_loc1, PackageLocation* a_loc2);                                                                                             // 0D8
		SKYRIM_REL_VR_VIRTUAL void                       SetSize(float a_size);                                                                                                                                                           // 0D9
		SKYRIM_REL_VR_VIRTUAL void                       EndDialogue();                                                                                                                                                                   // 0DA
		SKYRIM_REL_VR_VIRTUAL Actor*                     SetUpTalkingActivatorActor(Actor* a_target, Actor*& a_activator);                                                                                                                // 0DB
		SKYRIM_REL_VR_VIRTUAL void                       InitiateSpectator(Actor* a_target);                                                                                                                                              // 0DC - { return; }
		SKYRIM_REL_VR_VIRTUAL void                       InitiateFlee(TESObjectREFR* a_fleeRef, bool a_runOnce, bool a_knows, bool a_combatMode, TESObjectCELL* a_cell, TESObjectREFR* a_ref, float a_fleeFromDist, float a_fleeToDist);  // 0DD
		SKYRIM_REL_VR_VIRTUAL void                       InitiateGetUpPackage();                                                                                                                                                          // 0DE
		SKYRIM_REL_VR_VIRTUAL void                       PutCreatedPackage(TESPackage* a_package, bool a_tempPackage, bool a_createdPackage, bool a_allowFromFurniture);                                                                  // 0DF
		SKYRIM_REL_VR_VIRTUAL void                       UpdateAlpha();                                                                                                                                                                   // 0E0
		SKYRIM_REL_VR_VIRTUAL void                       SetAlpha(float a_alpha = 1.0);                                                                                                                                                   // 0E1
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float        GetAlpha();                                                                                                                                                                      // 0E2
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         IsInCombat() const;                                                                                                                                                              // 0E3
		SKYRIM_REL_VR_VIRTUAL void                       UpdateCombat();                                                                                                                                                                  // 0E4
		SKYRIM_REL_VR_VIRTUAL void                       StopCombat();                                                                                                                                                                    // 0E5
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float        CalcArmorRating();                                                                                                                                                               // 0E6 - { return 0.0; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float        GetArmorBaseFactorSum();                                                                                                                                                         // 0E7 - { return 0.0; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL std::int32_t CalcUnarmedDamage();                                                                                                                                                             // 0E8 - { return 0; }
		SKYRIM_REL_VR_VIRTUAL void                       Unk_E9(void);                                                                                                                                                                    // 0E9 - { return 0; }
		SKYRIM_REL_VR_VIRTUAL void                       Unk_EA(void);                                                                                                                                                                    // 0EA - { return 0; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float        GetRunSpeed();                                                                                                                                                                   // 0EB
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float        GetJogSpeed();                                                                                                                                                                   // 0EC
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float        GetFastWalkSpeed();                                                                                                                                                              // 0ED
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float        GetWalkSpeed();                                                                                                                                                                  // 0EE
		SKYRIM_REL_VR_VIRTUAL void                       WeaponSwingCallBack();                                                                                                                                                           // 0EF
		SKYRIM_REL_VR_VIRTUAL void                       SetActorStartingPosition();                                                                                                                                                      // 0F0
		SKYRIM_REL_VR_VIRTUAL bool                       MoveToHigh();                                                                                                                                                                    // 0F1
		SKYRIM_REL_VR_VIRTUAL bool                       MovetoLow();                                                                                                                                                                     // 0F2
		SKYRIM_REL_VR_VIRTUAL bool                       MovetoMiddleLow();                                                                                                                                                               // 0F3
		SKYRIM_REL_VR_VIRTUAL bool                       MoveToMiddleHigh();                                                                                                                                                              // 0F4
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         HasBeenAttacked() const;                                                                                                                                                         // 0F5
		SKYRIM_REL_VR_VIRTUAL void                       SetBeenAttacked(bool a_set);                                                                                                                                                     // 0F6
		SKYRIM_REL_VR_VIRTUAL void                       UseSkill(ActorValue a_av, float a_points, TESForm* a_advanceObject = nullptr, SKILL_ACTION a_advanceAction = SKILL_ACTION::kNormalUse);                                          // 0F7 - { return; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         IsAtPoint(const NiPoint3& a_point, float a_radius, bool a_expandRadius, bool a_alwaysTestHeight);                                                                                // 0F8
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         IsInFaction(const TESFaction* faction) const;                                                                                                                                    // 0F9
		SKYRIM_REL_VR_VIRTUAL void                       ForEachPerk(PerkEntryVisitor& a_visitor) const;                                                                                                                                  // 0FA
		SKYRIM_REL_VR_VIRTUAL void                       AddPerk(BGSPerk* a_perk, std::uint32_t a_rank = 0);                                                                                                                              // 0FB - { return; }
		SKYRIM_REL_VR_VIRTUAL void                       RemovePerk(BGSPerk* a_perk);                                                                                                                                                     // 0FC - { return; }
		SKYRIM_REL_VR_VIRTUAL void                       ApplyTemporaryPerk(BGSPerk* a_perk);                                                                                                                                             // 0FD - { return; }
		SKYRIM_REL_VR_VIRTUAL void                       RemoveTemporaryPerk(BGSPerk* a_perk);                                                                                                                                            // 0FE - { return; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         HasPerkEntries(EntryPoint a_entryType) const;                                                                                                                                    // 0FF / VR 101
		SKYRIM_REL_VR_VIRTUAL void                       ForEachPerkEntry(EntryPoint a_entryType, PerkEntryVisitor& a_visitor) const;                                                                                                     // 100 / VR 102
		SKYRIM_REL_VR_VIRTUAL void                       ApplyPerksFromBase();                                                                                                                                                            // 101 / VR 103
		SKYRIM_REL_VR_VIRTUAL void                       StartPowerAttackCoolDown();                                                                                                                                                      // 102 / VR 104 - { return; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         IsPowerAttackCoolingDown() const;                                                                                                                                                // 103 / VR 105 - { return false; }
		SKYRIM_REL_VR_VIRTUAL void                       HandleHealthDamage(Actor* a_attacker, float a_damage);                                                                                                                           // 104
		SKYRIM_REL_VR_VIRTUAL void                       Unk_105(void);                                                                                                                                                                   // 105
		SKYRIM_REL_VR_VIRTUAL void                       Unk_106(void);                                                                                                                                                                   // 106 - { return; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool         QSpeakingDone() const;                                                                                                                                                           // 107 - { return ~(unk0E0 >> 5) & 1; }
		SKYRIM_REL_VR_VIRTUAL void                       SetSpeakingDone(bool a_set);                                                                                                                                                     // 108
		SKYRIM_REL_VR_VIRTUAL void                       CreateMovementController();                                                                                                                                                      // 109
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL EmotionType  GetEmotionType();                                                                                                                                                                // 10A - { return unk16C; }
		SKYRIM_REL_VR_VIRTUAL void                       SetEmotionType(EmotionType a_emotionType);                                                                                                                                       // 10B - { unk16C = a_arg1; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL std::uint32_t GetEmotionValue();                                                                                                                                                              // 10C - { return unk170; }
		SKYRIM_REL_VR_VIRTUAL void                        SetEmotionValue(std::uint32_t a_emotionValue);                                                                                                                                  // 10D - { unk170 = a_arg1; }
		SKYRIM_REL_VR_VIRTUAL void                        KillImpl(Actor* a_attacker, float a_damage, bool a_sendEvent, bool a_ragdollInstant);                                                                                           // 10E
		SKYRIM_REL_VR_VIRTUAL bool                        DrinkPotion(AlchemyItem* a_potion, ExtraDataList* a_extralist);                                                                                                                 // 10F
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool          CheckCast(MagicItem* a_spell, bool a_dualCast, MagicSystem::CannotCastReason* a_reason);                                                                                        // 110
		SKYRIM_REL_VR_VIRTUAL void                        CheckTempModifiers();                                                                                                                                                           // 111 - { return; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL std::int32_t         GetCurrentShoutLevel();                                                                                                                                                  // 112 - return -1 on error
		SKYRIM_REL_VR_VIRTUAL void                               SetLastRiddenMount(ActorHandle a_mount);                                                                                                                                 // 113 - { return; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL ActorHandle          QLastRiddenMount() const;                                                                                                                                                // 114 - { return {}; }
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool                 CalculateCachedOwnerIsUndead() const;                                                                                                                                    // 115
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool                 CalculateCachedOwnerIsNPC() const;                                                                                                                                       // 116
		SKYRIM_REL_VR_VIRTUAL void                               Unk_117(NiPoint3& a_origin);                                                                                                                                             // 117 - { return; }
		SKYRIM_REL_VR_VIRTUAL void                               InitValues();                                                                                                                                                            // 118
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL const BSFixedString& GetResponseString() const;                                                                                                                                               // 119 - { return "ActorResponse"; }
		SKYRIM_REL_VR_VIRTUAL void                               ModifyMovementData(float a_delta, NiPoint3& a_arg3, NiPoint3& a_arg4);                                                                                                   // 11A
		SKYRIM_REL_VR_VIRTUAL void                               UpdateCombatControllerSettings();                                                                                                                                        // 11B
		SKYRIM_REL_VR_VIRTUAL void                               UpdateFadeSettings(bhkCharacterController* a_controller);                                                                                                                // 11C
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL bool                 ComputeMotionFeedbackSpeedAndDirection(const ActorMotionFeedbackData& a_data, float a_delta, ActorMotionFeedbackOutput& a_output);                                       // 11D
		SKYRIM_REL_VR_VIRTUAL bool                               UpdateFeedbackGraphSpeedAndDirection(const ActorMotionFeedbackOutput& a_output);                                                                                         // 11E
		SKYRIM_REL_VR_VIRTUAL void                               UpdateActor3DPosition();                                                                                                                                                 // 11F
		SKYRIM_REL_VR_VIRTUAL void                               PrecacheData();                                                                                                                                                          // 120
		SKYRIM_REL_VR_VIRTUAL void                               WornArmorChanged(TESBoundObject* a_item);                                                                                                                                // 121
		SKYRIM_REL_VR_VIRTUAL void                               ProcessTracking(float a_delta, NiAVObject* a_obj3D);                                                                                                                     // 122
		SKYRIM_REL_VR_VIRTUAL void                               Unk_123(void);                                                                                                                                                           // 123
		SKYRIM_REL_VR_VIRTUAL void                               CreateActorMover();                                                                                                                                                      // 124
		SKYRIM_REL_VR_VIRTUAL void                               DestroyActorMover();                                                                                                                                                     // 125
		SKYRIM_REL_VR_VIRTUAL bool                               ShouldRespondToActorCollision(const MovementMessageActorCollision& a_msg, const ActorHandlePtr& a_target);                                                               // 126
		[[nodiscard]] SKYRIM_REL_VR_VIRTUAL float                CheckClampDamageModifier(ActorValue a_av, float a_delta);                                                                                                                // 127

		static NiPointer<Actor> LookupByHandle(RefHandle a_refHandle);
		static bool             LookupByHandle(RefHandle a_refHandle, NiPointer<Actor>& a_refrOut);

		bool AddAnimationGraphEventSink(BSTEventSink<BSAnimationGraphEvent>* a_sink) const;
		void AddCastPower(SpellItem* a_power);
		void AddDeathItems();
		bool AddSpell(SpellItem* a_spell);
		void AddToFaction(TESFaction* a_faction, std::int8_t a_rank);
		void AddWornOutfit(BGSOutfit* a_outfit, bool a_forceUpdate);
		// Decrements sleepSeconds by the iSecondsToSleepPerUpdate GMST, finishing the wait/sleep once
		// exhausted; call it in a loop to fast-forward one without going through SleepWaitMenu at all.
		void                             AdvanceSleepWaitTick();
		void                             AllowBleedoutDialogue(bool a_canTalk);
		void                             AllowPCDialogue(bool a_talk);
		void                             CastPermanentMagic(bool a_wornItemEnchantments, bool a_baseSpells, bool a_raceSpells, bool a_everyActorAbility);
		[[nodiscard]] ACTOR_LOS_LOCATION CalculateLOS(Actor* a_target, float a_viewCone);
		[[nodiscard]] NiAVObject*        CalculateLOS(const NiPoint3& a_targetPosition, const NiPoint3& a_rayHitPosition, float a_viewCone);
		[[nodiscard]] NiPoint3           CalculateLOSLocation(ACTOR_LOS_LOCATION a_location);
		[[nodiscard]] bool               CanAttackActor(Actor* a_actor);
		[[nodiscard]] bool               CanFly() const;
		[[nodiscard]] bool               CanFlyHere() const;
		[[nodiscard]] bool               CanNavigateToPosition(const NiPoint3& a_start, NiPoint3& a_end, float a_speed = 2.0f, float a_distance = 64.0f) const;  // CombatUtilities::CheckStraightPath; a_end is in/out
		[[nodiscard]] bool               CanOfferServices() const;
		[[nodiscard]] bool               CanPickpocket() const;
		// On false, shows the matching vanilla HUD message itself; a_bed selects "sleep" wording + bed-ownership checks, nullptr for plain "wait".
		[[nodiscard]] bool                                                        CanSleepWait(TESObjectREFR* a_bed = nullptr) const;
		[[nodiscard]] bool                                                        CanTalkToPlayer() const;
		[[nodiscard]] bool                                                        CanUseIdle(TESIdleForm* a_idle) const;
		void                                                                      ChangeHeadPart(BGSHeadPart* a_oldPart, BGSHeadPart* a_newPart);
		void                                                                      ClearArrested();
		void                                                                      ClearDeathState();
		void                                                                      ClearExpressionOverride();
		inline void                                                               ClearExtraArrows() { RemoveExtraArrows3D(); }
		[[nodiscard]] ActorHandle                                                 CreateRefHandle();
		bool                                                                      Decapitate();
		void                                                                      DeselectSpell(SpellItem* a_spell);
		void                                                                      DispelAlteredStates(RE::EffectArchetype a_exception);
		void                                                                      DispelWornItemEnchantments();
		void                                                                      DoReset3D(bool a_updateWeight);
		bool                                                                      DoDamage(float a_healthDamage, Actor* a_source, bool a_dontAdjustDifficulty);
		void                                                                      EnableAI(bool a_enable);
		void                                                                      EndInterruptPackage(bool a_skipDialogue);
		void                                                                      EvaluatePackage(bool a_immediate = false, bool a_resetAI = false);
		[[nodiscard]] bool                                                        FightsInWater() const;
		[[nodiscard]] TESNPC*                                                     GetActorBase();
		[[nodiscard]] const TESNPC*                                               GetActorBase() const;
		[[nodiscard]] float                                                       GetActorValueMax(ActorValue a_value) const;
		[[nodiscard]] float                                                       GetActorValueModifier(ACTOR_VALUE_MODIFIER a_modifier, ActorValue a_value) const;
		[[nodiscard]] float                                                       GetAimAngle() const;
		[[nodiscard]] float                                                       GetAimHeading() const;
		[[nodiscard]] float                                                       GetAttackChance(Actor* a_targ, RE::BGSAttackData* a_atkData) const;
		float                                                                     GetAttackReach() const;
		[[nodiscard]] InventoryEntryData*                                         GetAttackingWeapon();
		[[nodiscard]] const InventoryEntryData*                                   GetAttackingWeapon() const;
		float                                                                     GetBoundRadius() const;
		[[nodiscard]] bhkCharacterController*                                     GetCharController() const;
		void                                                                      GetCollisionFilterInfo(CFilter& a_outCollisionFilterInfo);
		[[nodiscard]] NiPointer<Actor>                                            GetCommandingActor() const;
		bool                                                                      GetControllingActor(NiPointer<Actor>& a_out);
		[[nodiscard]] TESFaction*                                                 GetCrimeFaction();
		[[nodiscard]] const TESFaction*                                           GetCrimeFaction() const;
		[[nodiscard]] TESPackage*                                                 GetCurrentPackage();
		[[nodiscard]] const TESPackage*                                           GetCurrentPackage() const;
		[[nodiscard]] TESShout*                                                   GetCurrentShout();
		[[nodiscard]] const TESShout*                                             GetCurrentShout() const;
		[[nodiscard]] InventoryEntryData*                                         GetEquippedEntryData(bool a_leftHand) const;
		[[nodiscard]] TESForm*                                                    GetEquippedObject(bool a_leftHand) const;
		[[nodiscard]] TESForm*                                                    GetEquippedObjectInSlot(const BGSEquipSlot* slot) const;
		[[nodiscard]] float                                                       GetEquippedWeight();
		[[nodiscard]] std::int32_t                                                GetFactionRank(TESFaction* a_faction, bool a_isPlayer);
		[[nodiscard]] FIGHT_REACTION                                              GetFactionReaction(Actor* a_other) const;
		[[nodiscard]] std::int32_t                                                GetGoldAmount(bool a_noInit = false);
		[[nodiscard]] ActorHandle                                                 GetHandle();
		[[nodiscard]] NiAVObject*                                                 GetHeadPartObject(BGSHeadPart::HeadPartType a_type);
		[[nodiscard]] float                                                       GetHeight();
		[[nodiscard]] HighProcessData*                                            GetHighProcess() const;
		[[nodiscard]] Actor*                                                      GetKiller() const;
		[[nodiscard]] std::uint16_t                                               GetLevel() const;
		[[nodiscard]] MiddleHighProcessData*                                      GetMiddleHighProcess() const;
		[[nodiscard]] bool                                                        GetMount(NiPointer<Actor>& a_outMount);
		[[nodiscard]] bool                                                        GetMountedBy(NiPointer<Actor>& a_outRider);
		[[nodiscard]] double                                                      GetMoveDirectionRelativeToFacing();
		[[nodiscard]] ObjectRefHandle                                             GetOccupiedFurniture() const;
		[[nodiscard]] bool                                                        GetPlayerControls() const;
		[[nodiscard]] PROCESS_TYPE                                                GetProcessLevel() const;
		[[nodiscard]] TESRace*                                                    GetRace() const;
		[[nodiscard]] float                                                       GetReach() const;
		[[nodiscard]] float                                                       GetRegenDelay(ActorValue a_actorValue) const;
		[[nodiscard]] float                                                       GetSubmergedLevel(float a_zPos, RE::TESObjectCELL* a_cell);
		[[nodiscard]] TESObjectARMO*                                              GetSkin() const;
		[[nodiscard]] TESObjectARMO*                                              GetSkin(BGSBipedObjectForm::BipedObjectSlot a_slot, bool a_noInit = false);
		[[nodiscard]] SOUL_LEVEL                                                  GetSoulSize() const;
		[[nodiscard]] TESNPC*                                                     GetTemplateBase();
		[[nodiscard]] float                                                       GetTotalCarryWeight();
		[[nodiscard]] float                                                       GetTrackedDamage() const;
		[[nodiscard]] TESFaction*                                                 GetVendorFaction();
		[[nodiscard]] const TESFaction*                                           GetVendorFaction() const;
		[[nodiscard]] float                                                       GetVoiceRecoveryTime();
		[[nodiscard]] float                                                       GetWarmthRating() const;
		[[nodiscard]] TESObjectARMO*                                              GetWornArmor(BGSBipedObjectForm::BipedObjectSlot a_slot, bool a_noInit = false);
		[[nodiscard]] TESObjectARMO*                                              GetWornArmor(FormID a_formID, bool a_noInit = false);
		[[nodiscard]] bool                                                        HasKeyword(const BGSKeyword* a_keyword) const;
		[[nodiscard]] bool                                                        HasLineOfSight(TESObjectREFR* a_ref, bool& a_arg2);
		[[nodiscard]] bool                                                        HasMagicEffectWithKeyword(RE::BGSKeyword* a_kywd);
		[[nodiscard]] bool                                                        HasOutfitItems(BGSOutfit* a_outfit);
		[[nodiscard]] bool                                                        HasPerk(BGSPerk* a_perk) const;
		[[nodiscard]] bool                                                        HasShout(TESShout* a_shout) const;
		[[nodiscard]] bool                                                        HasSpell(SpellItem* a_spell) const;
		void                                                                      InitiateDoNothingPackage();
		void                                                                      InterruptCast(bool a_restoreMagicka) const;
		[[nodiscard]] bool                                                        IsAttacking() const;
		[[nodiscard]] bool                                                        IsAIEnabled() const;
		[[nodiscard]] bool                                                        IsAlarmed() const;
		[[nodiscard]] bool                                                        IsAMount() const;
		[[nodiscard]] bool                                                        IsAngryWithPlayer() const { return GetActorRuntimeData().boolFlags.all(BOOL_FLAGS::kAngryWithPlayer); };
		[[nodiscard]] bool                                                        IsAnimationDriven() const;
		[[nodiscard]] bool                                                        IsAllowRotation() const;
		[[nodiscard]] bool                                                        IsBeingRidden() const;
		[[nodiscard]] bool                                                        IsBlocking() const;
		[[nodiscard]] bool                                                        IsCasting(MagicItem* a_spell) const;
		[[nodiscard]] bool                                                        IsCombatTarget(Actor* a_other) const;
		[[nodiscard]] bool                                                        IsCommandedActor() const;
		[[nodiscard]] bool                                                        IsCurrentShout(SpellItem* a_power);
		[[nodiscard]] bool                                                        IsDoingFavor() const;
		[[nodiscard]] bool                                                        IsDualCasting() const;
		[[nodiscard]] bool                                                        IsEssential() const;
		[[nodiscard]] bool                                                        IsEssentialDown() const;
		[[nodiscard]] bool                                                        IsFactionInCrimeGroup(const TESFaction* a_faction) const;
		[[nodiscard]] bool                                                        IsGhost() const;
		[[nodiscard]] bool                                                        IsGuard() const;
		[[nodiscard]] bool                                                        IsHostileToActor(Actor* a_actor);
		[[nodiscard]] bool                                                        IsInBleedout() const;
		[[nodiscard]] bool                                                        IsInCastPowerList(SpellItem* a_power);
		[[nodiscard]] bool                                                        IsInJumpState() const;
		[[nodiscard]] constexpr bool                                              IsInKillMove() const noexcept { return GetActorRuntimeData().boolFlags.all(BOOL_FLAGS::kIsInKillMove); }
		[[nodiscard]] bool                                                        IsInMidair() const;
		[[nodiscard]] bool                                                        IsInRagdollState() const;
		[[deprecated("use TESObjectREFR::IsLeveledCreature")]] [[nodiscard]] bool IsLeveled() const { return IsLeveledCreature(); }
		[[nodiscard]] bool                                                        IsLimbGone(std::uint32_t a_limb);
		[[nodiscard]] bool                                                        IsMovementAnimationDriven() const;
		[[nodiscard]] bool                                                        IsMoving() const;
		[[nodiscard]] bool                                                        IsOnMount() const;
		[[nodiscard]] bool                                                        IsOnWaterTriangle() const;
		[[nodiscard]] bool                                                        IsOverEncumbered() const;
		[[nodiscard]] bool                                                        IsPathing() const;
		[[nodiscard]] bool                                                        IsPlayerTeammate() const;
		[[nodiscard]] bool                                                        IsPowerAttacking() const;
		[[nodiscard]] bool                                                        IsProtected() const;
		[[nodiscard]] bool                                                        IsRotationAllowed() const;
		[[nodiscard]] bool                                                        IsRunning() const;
		[[nodiscard]] bool                                                        IsSneaking() const;
		[[nodiscard]] bool                                                        IsStaggering() const;
		[[nodiscard]] bool                                                        IsSummoned() const noexcept;
		[[nodiscard]] bool                                                        IsSummonedByPlayer() const noexcept;
		[[nodiscard]] bool                                                        IsTrespassing() const;
		void                                                                      KillImmediate();
		[[nodiscard]] constexpr bool                                              NotShowOnStealthMeter() const noexcept { return GetActorRuntimeData().boolFlags.any(BOOL_FLAGS::kDoNotShowOnStealthMeter); }
		void                                                                      PlayASound(BSSoundHandle& a_result, FormID a_formID, bool a_unk03, std::uint32_t a_flags);
		void                                                                      ProcessVATSAttack(MagicCaster* a_caster, bool a_hasTargetAnim, TESObjectREFR* a_target, bool a_leftHand);
		void                                                                      RemoveAnimationGraphEventSink(BSTEventSink<BSAnimationGraphEvent>* a_sink) const;
		void                                                                      RemoveCastScroll(SpellItem* a_spell, MagicSystem::CastingSource a_source);
		void                                                                      RefreshEquippedActorValueCharge(TESForm* a_object, ExtraDataList* a_extraList, bool a_isLeft);
		void                                                                      RemoveExtraArrows3D();
		void                                                                      RemoveFromFaction(TESFaction* a_faction);
		void                                                                      RemoveOutfitItems(BGSOutfit* a_outfit);
		bool                                                                      RemoveSpell(SpellItem* a_spell);
		[[nodiscard]] std::int32_t                                                RequestDetectionLevel(Actor* a_target, DETECTION_PRIORITY a_priority = DETECTION_PRIORITY::kNormal);
		[[nodiscard]] std::int32_t                                                RequestLOS(Actor* a_target, float a_viewCone = 2.f * std::numbers::pi);
		bool                                                                      SetDefaultOutfit(BGSOutfit* a_outfit, bool a_update3D);
		void                                                                      SetHeading(float a_angle);  // SetRotationZ
		void                                                                      SetLifeState(ACTOR_LIFE_STATE a_lifeState);
		void                                                                      SetPlayerControls(bool a_enable);
		void                                                                      SetLooking(float a_angle);  // SetRotationX
		bool                                                                      SetSleepOutfit(BGSOutfit* a_outfit, bool a_update3D);
		void                                                                      Stagger(float a_staggerMult, Actor* a_aggressor);
		bool                                                                      StartCombat(Actor* a_target, CombatGroup* a_combatGroup = nullptr);
		// Does not check whether resting is currently allowed -- callers must gate that themselves.
		void                       StartSleeping(std::int32_t a_hours);
		void                       StealAlarm(TESObjectREFR* a_ref, TESForm* a_object, std::int32_t a_num, std::int32_t a_total, TESForm* a_owner, bool a_allowWarning);
		void                       StopAlarmOnActor();
		void                       StopInteractingQuick(bool a_unk02);
		void                       StopMoving(float a_delta);
		void                       SwitchRace(TESRace* a_race, bool a_player);
		void                       TrespassAlarm(TESObjectREFR* a_ref, TESForm* a_ownership, std::int32_t a_crime);
		void                       UpdateArmorAbility(TESForm* a_armor, ExtraDataList* a_extraData);
		void                       UpdateAwakeSound(NiAVObject* a_obj3D);
		void                       Update3DModel();
		void                       UpdateHairColor();
		[[nodiscard]] bool         UpdateNavPos(const NiPoint3& a_start, NiPoint3& a_end, float a_speed, float a_distance) const;  // same function as CanNavigateToPosition; only a_end is written
		void                       UpdateRegenDelay(ActorValue a_actorValue, float a_regenDelay);
		void                       UpdateSkinColor();
		void                       UpdateVoiceTimer(bool a_forceEnd);
		void                       VisitArmorAddon(TESObjectARMO* a_armor, TESObjectARMA* a_arma, std::function<void(bool a_firstPerson, NiAVObject& a_obj)> a_visitor);
		bool                       VisitFactions(std::function<bool(TESFaction* a_faction, std::int8_t a_rank)> a_visitor);
		void                       VisitSpells(ForEachSpellVisitor& a_visitor);
		[[nodiscard]] std::uint8_t WhoIsCasting();
		bool                       WouldBeStealing(const TESObjectREFR* a_target) const;

		// deprecated
		[[deprecated("Use HasKeywordByEditorID instead")]] bool HasKeywordString(std::string_view a_formEditorID) const
		{
			return HasKeywordByEditorID(a_formEditorID);
		}

		struct ACTOR_RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                                        \
	REX::TEnumSet<BOOL_BITS, std::uint32_t>            boolBits;                          /* 0E0 */ \
	float                                              updateTargetTimer;                 /* 0E4 */ \
	REX::TEnumSet<ACTOR_CRITICAL_STAGE, std::uint32_t> criticalStage;                     /* 0E8 */ \
	std::uint32_t                                      pad0EC;                            /* 0EC */ \
	AIProcess*                                         currentProcess;                    /* 0F0 */ \
	ObjectRefHandle                                    dialogueItemTarget;                /* 0F8 */ \
	ActorHandle                                        currentCombatTarget;               /* 0FC */ \
	ActorHandle                                        myKiller;                          /* 100 */ \
	float                                              checkMyDeadBodyTimer;              /* 104 */ \
	float                                              voiceTimer;                        /* 108 */ \
	float                                              underWaterTimer;                   /* 10C */ \
	std::int32_t                                       thiefCrimeStamp;                   /* 110 */ \
	std::int32_t                                       actionValue;                       /* 114 */ \
	float                                              timerOnAction;                     /* 118 */ \
	std::uint32_t                                      unk11C;                            /* 11C */ \
	NiPoint3                                           editorLocCoord;                    /* 120 */ \
	float                                              editorLocRot;                      /* 12C */ \
	TESForm*                                           editorLocForm;                     /* 130 */ \
	BGSLocation*                                       editorLocation;                    /* 138 */ \
	ActorMover*                                        actorMover;                        /* 140 */ \
	BSTSmartPointer<MovementControllerNPC>             movementController;                /* 148 */ \
	TESPackage*                                        unk150;                            /* 150 */ \
	CombatController*                                  combatController;                  /* 158 */ \
	TESFaction*                                        vendorFaction;                     /* 160 */ \
	AITimeStamp                                        calculateVendorFactionTimer;       /* 168 */ \
	EmotionType                                        emotionType;                       /* 16C */ \
	std::uint32_t                                      emotionValue;                      /* 170 */ \
	std::uint32_t                                      unk174;                            /* 174 */ \
	std::uint32_t                                      unk178;                            /* 178 */ \
	std::uint32_t                                      intimidateBribeDayStamp;           /* 17C */ \
	std::uint64_t                                      unk180;                            /* 180 */ \
	BSTSmallArray<SpellItem*>                          addedSpells;                       /* 188 */ \
	ActorMagicCaster*                                  magicCasters[SlotTypes::kTotal];   /* 1A0 */ \
	MagicItem*                                         selectedSpells[SlotTypes::kTotal]; /* 1C0 */ \
	TESForm*                                           selectedPower;                     /* 1E0 */ \
	std::uint32_t                                      unk1E8;                            /* 1E8 */ \
	std::uint32_t                                      pad1EC;                            /* 1EC */ \
	TESRace*                                           race;                              /* 1F0 */ \
	float                                              equippedWeight;                    /* 1F8 */ \
	REX::TEnumSet<BOOL_FLAGS, std::uint32_t>           boolFlags;                         /* 1FC */ \
	ActorValueStorage                                  avStorage;                         /* 200 */ \
	BGSDialogueBranch*                                 exclusiveBranch;                   /* 220 */ \
	Modifiers                                          healthModifiers;                   /* 228 */ \
	Modifiers                                          magickaModifiers;                  /* 234 */ \
	Modifiers                                          staminaModifiers;                  /* 240 */ \
	Modifiers                                          voicePointsModifiers;              /* 24C */ \
	float                                              lastUpdate;                        /* 258 */ \
	std::uint32_t                                      lastSeenTime;                      /* 25C */ \
	BSTSmartPointer<BipedAnim>                         biped;                             /* 260 */ \
	float                                              armorRating;                       /* 268 */ \
	float                                              armorBaseFactorSum;                /* 26C */ \
	std::int8_t                                        soundCallBackSet;                  /* 270 */ \
	std::uint8_t                                       unk271;                            /* 271 */ \
	std::uint8_t                                       unk272;                            /* 272 */ \
	std::uint8_t                                       unk273;                            /* 273 */ \
	std::uint32_t                                      unk274;                            /* 274 */ \
	std::uint64_t                                      unk278;                            /* 278 */ \
	std::uint64_t                                      unk280;                            /* 280 */ \
	REX::W32::CRITICAL_SECTION                         unk288;                            /* 288 - havok related */

			RUNTIME_DATA_CONTENT
		};

		RUNTIME_DATA_ACCESSOR_VERSIONED_EX(ACTOR_RUNTIME_DATA, GetActorRuntimeData, SKSE::RUNTIME_SSE_1_6_629, 0xE0, 0xE8);
		RUNTIME_CAST_ACCESSOR_VERSIONED(MagicTarget, AsMagicTarget, SKSE::RUNTIME_SSE_1_6_629, 0x98, 0xA0);
		RUNTIME_CAST_ACCESSOR_VERSIONED(ActorValueOwner, AsActorValueOwner, SKSE::RUNTIME_SSE_1_6_629, 0xB0, 0xB8);
		RUNTIME_CAST_ACCESSOR_VERSIONED(ActorState, AsActorState, SKSE::RUNTIME_SSE_1_6_629, 0xB8, 0xC0);
		RUNTIME_CAST_ACCESSOR_VERSIONED(BSTEventSink<BSTransformDeltaEvent>, AsBSTransformDeltaEventSink, SKSE::RUNTIME_SSE_1_6_629, 0xC8, 0xD0);
		RUNTIME_CAST_ACCESSOR_VERSIONED(BSTEventSink<bhkCharacterMoveFinishEvent>, AsCharacterMoveFinishEventSink, SKSE::RUNTIME_SSE_1_6_629, 0xD0, 0xD8);
		RUNTIME_CAST_ACCESSOR_VERSIONED(IPostAnimationChannelUpdateFunctor, AsIPostAnimationChannelUpdateFunctor, SKSE::RUNTIME_SSE_1_6_629, 0xD8, 0xE0);

		float CalcArmorAdjustedHealth(float a_factor)
		{
			using func_t = float(Actor*, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37605, 38558) };
			return func(this, a_factor);
		}
		bool WouldAttackKill(Actor* a_target)
		{
			using func_t = bool(Actor*, Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37606, 38559) };
			return func(this, a_target);
		}
		void UpdateControllerNotPushableFlag()
		{
			using func_t = void(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37631, 38584) };
			func(this);
		}
		void TriggerBlockAnticipateAction(Actor* a_other)
		{
			using func_t = void(Actor*, Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37632, 38585) };
			func(this, a_other);
		}
		bool IsAttackStateActive()
		{
			using func_t = bool(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37638, 38591) };
			return func(this);
		}
		void ApplyAttackStaminaCost(bool a_leftHand, bool a_flag)
		{
			using func_t = void(Actor*, bool, bool);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37650, 38603) };
			func(this, a_leftHand, a_flag);
		}
		Actor* GetAttackTargetRef()
		{
			using func_t = Actor*(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37655, 38608) };
			return func(this);
		}
		Actor* FindAttackTargetInReach(float a_reach, BGSAttackData* a_attackData)
		{
			using func_t = Actor*(Actor*, float, BGSAttackData*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(46011, 47272) };
			return func(this, a_reach, a_attackData);
		}

		void RequestFlyTakeOff()
		{
			using func_t = void(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36762, 37778) };
			func(this);
		}
		bool IsTakeOffPathRequestActive()
		{
			using func_t = bool(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36763, 37779) };
			return func(this);
		}
		bool CanDualCast()
		{
			using func_t = bool(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37816, 38765) };
			return func(this);
		}
		void GetCarryWeightInfo(float* a_outActorValue1F, float* a_outTotalCarryWeight)
		{
			using func_t = void(Actor*, float*, float*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(39362, 40434) };
			func(this, a_outActorValue1F, a_outTotalCarryWeight);
		}

		void InitPathRequest(void* a_request, void* a_location, float a_unkFloat, void* a_unk)
		{
			using func_t = void(Actor*, void*, void*, float, void*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36803, 37819) };
			func(this, a_request, a_location, a_unkFloat, a_unk);
		}
		bool SetFlyState(std::uint32_t a_flyState)
		{
			using func_t = bool(Actor*, std::uint32_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36922, 37947) };
			return func(this, a_flyState);
		}

		std::int32_t WarpToRecord(void* a_record)
		{
			using func_t = std::int32_t(Actor*, void*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36853, 37877) };
			return func(this, a_record);
		}

		void SubmitPathRequestToLocation(void* a_request, NiPoint3* a_position, TESObjectCELL* a_cell, TESWorldSpace* a_worldSpace, float a_unkFloat, void* a_unk)
		{
			using func_t = void(Actor*, void*, NiPoint3*, TESObjectCELL*, TESWorldSpace*, float, void*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36804, 37820) };
			func(this, a_request, a_position, a_cell, a_worldSpace, a_unkFloat, a_unk);
		}

		std::int32_t StartPathToReference(TESObjectREFR* a_target, float a_walkRunPercent)
		{
			using func_t = std::int32_t(Actor*, TESObjectREFR*, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36869, 37893) };
			return func(this, a_target, a_walkRunPercent);
		}

		void KeepOffsetFromActor(std::uint32_t* a_targetHandle, float* a_offset, float* a_angleOffset, float a_catchUpRadius, float a_followRadius)
		{
			using func_t = void(Actor*, std::uint32_t*, float*, float*, float, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36870, 37894) };
			func(this, a_targetHandle, a_offset, a_angleOffset, a_catchUpRadius, a_followRadius);
		}
		void BuildMovementParametersNormalSpeed(IMovementParameters** a_out)
		{
			using func_t = void(Actor*, IMovementParameters**);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36806, 37822) };
			func(this, a_out);
		}
		void BuildMovementParameters(IMovementParameters** a_out)
		{
			using func_t = void(Actor*, IMovementParameters**);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36807, 37823) };
			func(this, a_out);
		}

		void RefreshCombatOnProcessChange(std::uint32_t a_arg1, std::int32_t a_arg2)
		{
			using func_t = void(Actor*, std::uint32_t, std::int32_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(37614, 38567) };
			func(this, a_arg1, a_arg2);
		}

		bool GetPathLookAheadPoint(float a_minDistance, float a_maxDistance, float a_lookAheadTime, NiPoint3* a_outPoint)
		{
			using func_t = bool(Actor*, float, float, float, NiPoint3*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36835, 37851) };
			return func(this, a_minDistance, a_maxDistance, a_lookAheadTime, a_outPoint);
		}

		bool IsFallingFast()
		{
			using func_t = bool(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36260, 37244) };
			return func(this);
		}

		EmotionType GetCurrentSceneEmotion(std::uint32_t& a_emotionValue)
		{
			using func_t = EmotionType(Actor*, std::uint32_t&);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36265, 37249) };
			return func(this, a_emotionValue);
		}

		void UpdateLightingProperty(NiAVObject* a_object)
		{
			using func_t = void(Actor*, NiAVObject*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36215, 37195) };
			func(this, a_object);
		}

		bool IsTalking()
		{
			using func_t = bool(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36277, 37266) };
			return func(this);
		}

		void UpdateMovement(float a_delta)
		{
			using func_t = void(Actor*, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36359, 37350) };
			func(this, a_delta);
		}

		bool ShouldUseTorch()
		{
			using func_t = bool(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36566, 37567) };
			return func(this);
		}

		std::uint32_t GetOccupiedFurnitureAnimType()
		{
			using func_t = std::uint32_t(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36720, 37732) };
			return func(this);
		}

		void UpdateSprinting()
		{
			using func_t = void(Actor*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(36994, 38022) };
			func(this);
		}

		// members
#if defined(EXCLUSIVE_SKYRIM_SE) || defined(EXCLUSIVE_SKYRIM_VR) || defined(EXCLUSIVE_SKYRIM_AE)
		RUNTIME_DATA_CONTENT  // inlined for single-runtime builds; multi-runtime uses GetActorRuntimeData()
#endif

			private :
			void
					CalculateCurrentVendorFaction() const;
		float       CalcEquippedWeight();
		TESFaction* GetCrimeFactionImpl() const;
	};
	STATIC_ASSERT_SIZE(Actor, 0x2B0, 0x2B8, 0x2B0, 0xB8 + sizeof(ExtraDataList), 0xD8);
}
#undef RUNTIME_DATA_CONTENT
