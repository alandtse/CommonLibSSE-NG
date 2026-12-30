#pragma once

#include "RE/F/FormTypes.h"
#include "RE/T/TESBoundObject.h"
#include "RE/T/TESModelTextureSwap.h"
#include "REL/RuntimeDataAccessors.h"

namespace RE
{
	class BSValueNode;

	struct ADDON_DATA
	{
	public:
		enum class Flag
		{
			kNone = 0,
			kMasterParticleSystem = 1 << 0,
			kAlwaysLoaded = 1 << 1
		};

		// members
		std::uint16_t                     masterParticleCap;  // 0
		REX::TEnumSet<Flag, std::uint8_t> flags;              // 2
		std::uint8_t                      pad3;               // 3
	};
	static_assert(sizeof(ADDON_DATA) == 0x4);

	class BGSAddonNode :
		public TESBoundObject,      // 00
		public TESModelTextureSwap  // 30
	{
	public:
		inline static constexpr auto RTTI = RTTI_BGSAddonNode;
		inline static constexpr auto VTABLE = VTABLE_BGSAddonNode;
		inline static constexpr auto FORMTYPE = FormType::AddonNode;

		struct RecordFlags
		{
			enum RecordFlag : std::uint32_t
			{
				kDeleted = 1 << 5,
				kIgnored = 1 << 12
			};
		};

		~BGSAddonNode() override;  // 00

		// override (TESBoundObject)
		void InitializeData() override;      // 04
		bool Load(TESFile* a_mod) override;  // 06
		void InitItemImpl() override;        // 13

		// Creates the master particle system for this record if the manager has none, otherwise flags a_node.
		void EnsureMasterParticleSystem(BSValueNode* a_node)
		{
			using func_t = decltype(&BGSAddonNode::EnsureMasterParticleSystem);
			static REL::Relocation<func_t> func{ RELOCATION_ID(16470, 16817) };
			return func(this, a_node);
		}

		// members
		std::uint32_t           index;  // 68 - DATA
		std::uint32_t           pad6C;  // 6C
		BGSSoundDescriptorForm* sound;  // 70 - SNAM
		ADDON_DATA              data;   // 78 - DNAM
		std::uint32_t           pad7C;  // 7C
	};
	static_assert(sizeof(BGSAddonNode) == 0x80);
}
