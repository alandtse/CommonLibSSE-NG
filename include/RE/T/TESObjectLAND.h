#pragma once

#include "RE/B/BSTriShape.h"
#include "RE/F/FormTypes.h"
#include "RE/H/hkpMoppCode.h"
#include "RE/N/NiPoint2.h"
#include "RE/N/NiSmartPointer.h"
#include "RE/T/TESChildCell.h"
#include "RE/T/TESForm.h"

namespace RE
{
	class NiNode;
	class QueuedFile;

	struct OBJ_LAND
	{
	public:
		enum class Flag
		{
			kNone = 0,
			kVertexNormals_HeightMap = 1 << 0,
			kVertexColors = 1 << 1,
			kLayers = 1 << 2,
			kLoaded = 1 << 3,
			kMPCD = 1 << 10
		};

		// members
		REX::TEnumSet<Flag, std::uint32_t> flags;  // 0
	};
	static_assert(sizeof(OBJ_LAND) == 0x4);

	struct CHAR_NORM
	{
	public:
		// members
		std::int8_t x;  // 0
		std::int8_t y;  // 1
		std::int8_t z;  // 2
	};
	static_assert(sizeof(CHAR_NORM) == 0x3);

	class TESObjectLAND :
		public TESForm,      // 00
		public TESChildCell  // 20
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESObjectLAND;
		inline static constexpr auto VTABLE = VTABLE_TESObjectLAND;
		inline static constexpr auto FORMTYPE = FormType::Land;

		struct RecordFlags
		{
			enum RecordFlag : std::uint32_t
			{
				kDeleted = 1 << 5,
				kIgnored = 1 << 12,
				kCompressed = 1 << 18
			};
		};

		struct LoadedLandData
		{
		public:
			// members
			NiNode*               mesh[4];              // 0000
			float                 heights[4][289];      // 0020
			std::uint8_t          percents[4][289][6];  // 1230
			std::uint8_t          colors[4][289][3];    // 2D48
			CHAR_NORM             normals[4][289];      // 3AD4
			NiPointer<BSTriShape> geom[4];              // 4860
			NiPointer<BSTriShape> border;               // 4880
			NiPoint2              heightExtents;        // 4888
			TESLandTexture*       defQuadTextures[4];   // 4890
			TESLandTexture*       quadTextures[4][6];   // 48B0
			hkpMoppCode           moppCode;             // 4970
			std::uint64_t         unk49B0;              // 49B0
			std::int32_t          cellX;                // 49B8
			std::int32_t          cellY;                // 49BC
			float                 baseHeight;           // 49C0 - heights are relative to it
			std::uint32_t         pad49C4;              // 49C4
			LoadedLandData*       next;                 // 49C8
		};
		static_assert(sizeof(LoadedLandData) == 0x49D0);
		static_assert(offsetof(LoadedLandData, baseHeight) == 0x49C0);

		~TESObjectLAND() override;  // 00

		// override (TESForm)
		bool     Load(TESFile* a_mod) override;                                                                      // 06 - { return true; }
		TESForm* CreateDuplicateForm(bool a_createEditorID, NiTPointerMap<TESForm*, TESForm*>* a_copyMap) override;  // 09
		void     SetAltered(bool a_set) override;                                                                    // 24
		bool     BelongsInGroup(FORM* a_form, bool a_allowParentGroups, bool a_currentOnly) override;                // 30
		void     CreateGroupData(FORM* a_form, FORM_GROUP* a_group) override;                                        // 31

		// override (TESChildCell)
		[[nodiscard]] TESObjectCELL* GetSaveParentCell() override;  // 01 - { return parentCell; }

		bool LoadVertices(bool a_load3D, bool a_createHavokData)
		{
			using func_t = decltype(&TESObjectLAND::LoadVertices);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18331, 18747) };
			return func(this, a_load3D, a_createHavokData);
		}

		TESLandTexture* GetLandTexture(const NiPoint3* a_position)
		{
			using func_t = TESLandTexture*(TESObjectLAND*, const NiPoint3*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18310, 18714) };
			return func(this, a_position);
		}

		float GetLandFade()
		{
			using func_t = float(TESObjectLAND*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18329, 18745) };
			return func(this);
		}

		void SetLandFade(float a_fade)
		{
			using func_t = void(TESObjectLAND*, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18330, 18746) };
			func(this, a_fade);
		}

		void UpdateDistantTextureBlend()
		{
			using func_t = void(TESObjectLAND*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18366, 18789) };
			func(this);
		}

		static BSTriShape* BuildQuadTriShape(LoadedLandData* a_data, std::uint32_t a_quad)
		{
			using func_t = BSTriShape*(LoadedLandData*, std::uint32_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18380, 18806) };
			return func(a_data, a_quad);
		}

		BSTriShape* RebuildQuadMeshes(std::uint8_t a_quad)
		{
			using func_t = BSTriShape*(TESObjectLAND*, std::uint8_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18369, 18792) };
			return func(this, a_quad);
		}

		NiPoint3* GetCellCenter(NiPoint3* a_center)
		{
			using func_t = NiPoint3*(TESObjectLAND*, NiPoint3*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18362, 18785) };
			return func(this, a_center);
		}

		std::uint32_t FindFreeQuadTextureLayer(std::uint8_t a_quad)
		{
			using func_t = std::uint32_t(TESObjectLAND*, std::uint8_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18313, 18720) };
			return func(this, a_quad);
		}

		float GetQuadTextureOpacity(std::uint8_t a_quad, std::uint16_t a_vertex, std::uint16_t a_layer)
		{
			using func_t = float(TESObjectLAND*, std::uint8_t, std::uint16_t, std::uint16_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18315, 18724) };
			return func(this, a_quad, a_vertex, a_layer);
		}

		void SetQuadTextureOpacity(std::uint8_t a_quad, std::uint16_t a_vertex, std::uint16_t a_layer, float a_opacity)
		{
			using func_t = void(TESObjectLAND*, std::uint8_t, std::uint16_t, std::uint16_t, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18316, 18725) };
			func(this, a_quad, a_vertex, a_layer, a_opacity);
		}

		float GetQuadTextureCoverage(std::uint8_t a_quad, std::uint16_t a_layer)
		{
			using func_t = float(TESObjectLAND*, std::uint8_t, std::uint16_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18323, 18732) };
			return func(this, a_quad, a_layer);
		}

		void PaintQuadTexture(std::uint8_t a_quad, std::uint16_t a_vertex, TESLandTexture* a_texture, float a_opacity)
		{
			using func_t = void(TESObjectLAND*, std::uint8_t, std::uint16_t, TESLandTexture*, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18320, 18729) };
			func(this, a_quad, a_vertex, a_texture, a_opacity);
		}

		void PaintVertexTexture(std::uint8_t a_quad, std::uint16_t a_vertex, TESLandTexture* a_texture, float a_opacity)
		{
			using func_t = void(TESObjectLAND*, std::uint8_t, std::uint16_t, TESLandTexture*, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18321, 18730) };
			func(this, a_quad, a_vertex, a_texture, a_opacity);
		}

		void SwapBaseQuadTexture(std::uint8_t a_quad, std::uint16_t a_layer)
		{
			using func_t = void(TESObjectLAND*, std::uint8_t, std::uint16_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18319, 18728) };
			func(this, a_quad, a_layer);
		}

		void RemoveQuadTexture(std::uint8_t a_quad, std::uint16_t a_layer)
		{
			using func_t = void(TESObjectLAND*, std::uint8_t, std::uint16_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18318, 18727) };
			func(this, a_quad, a_layer);
		}

		bool RemoveQuadTexturesBelowCoverage(std::uint8_t a_quad, float a_threshold)
		{
			using func_t = bool(TESObjectLAND*, std::uint8_t, float);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18322, 18731) };
			return func(this, a_quad, a_threshold);
		}

		void CleanupQuadTextures()
		{
			using func_t = void(TESObjectLAND*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18317, 18726) };
			func(this);
		}

		static void RemoveQuadTextureLayer(std::uint8_t a_quad, std::uint16_t a_layer, LoadedLandData* a_data)
		{
			using func_t = void(std::uint8_t, std::uint16_t, LoadedLandData*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18381, 18807) };
			func(a_quad, a_layer, a_data);
		}

		static void MergeQuadBlendWeights(TESLandTexture* a_baseTexture, TESLandTexture** a_layers, std::uint8_t* a_weights)
		{
			using func_t = void(TESLandTexture*, TESLandTexture**, std::uint8_t*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18367, 18790) };
			func(a_baseTexture, a_layers, a_weights);
		}

		bool AllocateLoadedData()
		{
			using func_t = bool(TESObjectLAND*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18365, 18788) };
			return func(this);
		}

		bool UnloadLoadedData()
		{
			using func_t = bool(TESObjectLAND*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18333, 18749) };
			return func(this);
		}

		static LoadedLandData* AcquireLoadedLandData()
		{
			using func_t = LoadedLandData*();
			static REL::Relocation<func_t> func{ RELOCATION_ID(18376, 18802) };
			return func();
		}

		static void ReleaseLoadedLandData(LoadedLandData* a_data)
		{
			using func_t = void(LoadedLandData*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18377, 18803) };
			func(a_data);
		}

		void GetNiPointHeight(std::int32_t a_quad, std::int32_t a_vertex, NiPoint3* a_out)
		{
			using func_t = void(TESObjectLAND*, std::int32_t, std::int32_t, NiPoint3*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18370, 18793) };
			func(this, a_quad, a_vertex, a_out);
		}

		float GetQuadMinHeight(std::int32_t a_quad)
		{
			using func_t = float(TESObjectLAND*, std::int32_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18346, 18765) };
			return func(this, a_quad);
		}

		NiPoint2* GetQuadHeightExtents(NiPoint2* a_out, std::int32_t a_quad)
		{
			using func_t = NiPoint2*(TESObjectLAND*, NiPoint2*, std::int32_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(18347, 18766) };
			return func(this, a_out, a_quad);
		}

		static void InitializeStatics()
		{
			using func_t = void();
			static REL::Relocation<func_t> func{ RELOCATION_ID(18363, 18786) };
			func();
		}

		static void DestroyStatics()
		{
			using func_t = void();
			static REL::Relocation<func_t> func{ RELOCATION_ID(18364, 18787) };
			func();
		}

		// members
		OBJ_LAND              data;            // 28 - DATA
		std::uint32_t         pad2C;           // 2C
		TESObjectCELL*        parentCell;      // 30
		NiPointer<QueuedFile> queuedTextures;  // 38
		LoadedLandData*       loadedData;      // 40
	};
	static_assert(sizeof(TESObjectLAND) == 0x48);
}
