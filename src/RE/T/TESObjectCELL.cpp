#include "RE/T/TESObjectCELL.h"

#include "RE/B/BGSEncounterZone.h"
#include "RE/B/BGSKeyword.h"
#include "RE/B/BGSLocation.h"
#include "RE/E/ExtraNorthRotation.h"
#include "RE/F/FormTraits.h"
#include "RE/N/NavMesh.h"
#include "RE/N/NiMath.h"
#include "RE/T/TESFaction.h"
#include "RE/T/TESNPC.h"
#include "RE/T/TESRegionList.h"
#include "RE/T/TESWorldSpace.h"

namespace RE
{
	std::uint32_t NavMeshArray::AddNavMesh(BSTSmartPointer<NavMesh> a_navMesh)
	{
		using func_t = decltype(&NavMeshArray::AddNavMesh);
		static REL::Relocation<func_t> func{ RELOCATION_ID(13752, 19314) };
		return func(this, a_navMesh);
	}

	void NavMeshArray::RemoveNavMesh(BSTSmartPointer<NavMesh> a_navMesh)
	{
		using func_t = decltype(&NavMeshArray::RemoveNavMesh);
		static REL::Relocation<func_t> func{ RELOCATION_ID(29497, 30348) };
		return func(this, std::move(a_navMesh));
	}

	void NavMeshArray::RemoveNavMeshAt(std::uint32_t a_index)
	{
		using func_t = decltype(&NavMeshArray::RemoveNavMeshAt);
		static REL::Relocation<func_t> func{ RELOCATION_ID(29499, 30350) };
		return func(this, a_index);
	}

	BSTSmartPointer<NavMesh> NavMeshArray::FindNavMesh(FormID a_formID)
	{
		// Not bound as returning by value: REL's hidden-return path never destroys its
		// temporary, which would leak the engine's reference.
		using func_t = void(NavMeshArray*, BSTSmartPointer<NavMesh>*, FormID);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18926, 19341) };
		BSTSmartPointer<NavMesh>       result;
		func(this, std::addressof(result), a_formID);
		return result;
	}

	void TESObjectCELL::ForEachReference(std::function<BSContainer::ForEachResult(TESObjectREFR*)> a_callback) const
	{
		auto&           runtimeData = GetRuntimeData();
		BSSpinLockGuard locker(runtimeData.spinLock);
		for (const auto& ref : runtimeData.references) {
			if (ref && a_callback(ref.get()) == BSContainer::ForEachResult::kStop) {
				break;
			}
		}
	}

	void TESObjectCELL::ForEachReferenceInRange(const NiPoint3& a_origin, float a_radius, std::function<BSContainer::ForEachResult(TESObjectREFR*)> a_callback) const
	{
		const float squaredRadius = a_radius * a_radius;
		ForEachReference([&](TESObjectREFR* ref) {
			const auto distance = a_origin.GetSquaredDistance(ref->GetPosition());
			return distance <= squaredRadius ?
			           a_callback(ref) :
			           BSContainer::ForEachResult::kContinue;
		});
	}

	TESNPC* TESObjectCELL::GetActorOwner()
	{
		auto owner = GetOwner();
		return owner && owner->Is(FormType::NPC) ? static_cast<TESNPC*>(owner) : nullptr;
	}

	std::vector<Actor*> TESObjectCELL::GetAllActorsInCell()
	{
		std::vector<Actor*> result{};

		ForEachReference([&](TESObjectREFR* a_ref) {
			if (const auto actor = a_ref->As<Actor>()) {
				result.push_back(actor);
			}
			return BSContainer::ForEachResult::kContinue;
		});
		return result;
	}

	bhkWorld* TESObjectCELL::GetbhkWorld() const
	{
		using func_t = decltype(&TESObjectCELL::GetbhkWorld);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18536, 18995) };
		return func(this);
	}

	EXTERIOR_DATA* TESObjectCELL::GetCoordinates()
	{
		return IsExteriorCell() ? GetRuntimeData().cellData.exterior : nullptr;
	}

	TESFaction* TESObjectCELL::GetFactionOwner()
	{
		auto owner = GetOwner();
		return owner && owner->Is(FormType::Faction) ? static_cast<TESFaction*>(owner) : nullptr;
	}

	TESObjectLAND* TESObjectCELL::GetLand() const
	{
		using func_t = decltype(&TESObjectCELL::GetLand);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18513, 18970) };
		return func(this);
	}

	INTERIOR_DATA* TESObjectCELL::GetLighting()
	{
		return IsInteriorCell() ? GetRuntimeData().cellData.interior : nullptr;
	}

	BGSLocation* TESObjectCELL::GetLocation() const
	{
		using func_t = decltype(&TESObjectCELL::GetLocation);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18474, 18905) };
		return func(this);
	}

	float TESObjectCELL::GetNorthRotation()
	{
		if (IsExteriorCell()) {
			return GetRuntimeData().worldSpace->northRotation;
		} else {
			auto xNorth = extraList.GetByType<ExtraNorthRotation>();
			return xNorth ? xNorth->northRot : static_cast<float>(0.0);
		}
	}

	TESForm* TESObjectCELL::GetOwner()
	{
		auto& runtimeData = GetRuntimeData();
		auto  owner = extraList.GetOwner();
		if (owner) {
			return owner;
		}

		BGSEncounterZone* zone = nullptr;
		if (runtimeData.loadedData) {
			zone = runtimeData.loadedData->encounterZone;
		} else {
			zone = extraList.GetEncounterZone();
			if (!zone && IsExteriorCell()) {
				zone = runtimeData.worldSpace ? runtimeData.worldSpace->encounterZone : nullptr;
			}
		}

		return zone ? zone->data.zoneOwner : nullptr;
	}

	float TESObjectCELL::GetExteriorWaterHeight() const
	{
		auto& runtimeData = GetRuntimeData();
		if (cellFlags.none(Flag::kHasWater) || cellFlags.any(Flag::kIsInteriorCell)) {
			return -NI_INFINITY;
		}

		if (runtimeData.waterHeight < 2147483600.0f) {
			return runtimeData.waterHeight;
		}

		return runtimeData.worldSpace ? runtimeData.worldSpace->GetDefaultWaterHeight() : -NI_INFINITY;
	}

	TESRegionList* TESObjectCELL::GetRegionList(bool a_createIfMissing)
	{
		using func_t = decltype(&TESObjectCELL::GetRegionList);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18540, 18999) };
		return func(this, a_createIfMissing);
	}

	bool TESObjectCELL::GetWaterHeight(const NiPoint3& a_pos, float& a_waterHeight)
	{
		using func_t = decltype(&TESObjectCELL::GetWaterHeight);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18543, 19002) };
		return func(this, a_pos, a_waterHeight);
	}

	bool TESObjectCELL::IsAttached() const
	{
		return cellState == CellState::kAttached;
	}

	bool TESObjectCELL::IsExteriorCell() const
	{
		return !IsInteriorCell();
	}

	bool TESObjectCELL::IsFormCellChild(FORM* a_form)
	{
		using func_t = decltype(&TESObjectCELL::IsFormCellChild);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18628, 19100) };
		return func(a_form);
	}

	bool TESObjectCELL::IsInteriorCell() const
	{
		return cellFlags.all(Flag::kIsInteriorCell);
	}

	bool TESObjectCELL::LoadTempDataImpl(TESFile* a_file)
	{
		using func_t = decltype(&TESObjectCELL::LoadTempDataImpl);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18638, 19112) };
		return func(this, a_file);
	}

	bool TESObjectCELL::IsJail() const
	{
		if (const auto loc = GetLocation(); loc) {
			static const auto jail_keyword = TESForm::LookupByEditorID<BGSKeyword>("LocTypeJail");
			return jail_keyword && loc->HasKeyword(jail_keyword);
		}
		return false;
	}

	bool TESObjectCELL::IsPlayerHome() const
	{
		if (const auto loc = GetLocation(); loc) {
			static const auto home_keyword = TESForm::LookupByEditorID<BGSKeyword>("LocTypePlayerHouse");
			return home_keyword && loc->HasKeyword(home_keyword);
		}
		return false;
	}

	BSTempEffectParticle* TESObjectCELL::PlaceParticleEffect(float a_lifetime, const char* a_modelName, const NiMatrix3& a_normal, const NiPoint3& a_pos, float a_scale, std::uint32_t a_flags, NiAVObject* a_target)
	{
		using func_t = decltype(&TESObjectCELL::PlaceParticleEffect);
		static REL::Relocation<func_t> func{ RELOCATION_ID(29219, 30072) };
		return func(this, a_lifetime, a_modelName, a_normal, a_pos, a_scale, a_flags, a_target);
	}

	void TESObjectCELL::SetActorOwner(TESNPC* a_owner)
	{
		SetOwner(a_owner);
	}

	void TESObjectCELL::SetFactionOwner(TESFaction* a_owner)
	{
		SetOwner(a_owner);
	}

	void TESObjectCELL::SetFogColor(Color a_near, Color a_far)
	{
		if (!UsesSkyLighting()) {
			auto lighting = GetLighting();
			if (lighting) {
				lighting->fogColorNear = a_near;
				lighting->fogColorFar = a_far;
			}
		}
	}

	void TESObjectCELL::SetFogPlanes(float a_near, float a_far)
	{
		if (!UsesSkyLighting()) {
			auto lighting = GetLighting();
			if (lighting) {
				lighting->fogNear = a_near;
				lighting->fogFar = a_far;
			}
		}
	}

	void TESObjectCELL::SetFogPower(float a_power)
	{
		if (!UsesSkyLighting()) {
			auto lighting = GetLighting();
			if (lighting) {
				lighting->fogPower = a_power;
			}
		}
	}

	void TESObjectCELL::SetHandChanged(bool a_changed)
	{
		if (a_changed) {
			cellFlags.set(Flag::kHandChanged);
		} else {
			cellFlags.reset(Flag::kHandChanged);
		}
		AddChange(ChangeFlags::kFlags);
	}

	void TESObjectCELL::SetOwner(TESForm* a_owner)
	{
		extraList.SetOwner(a_owner);
		AddChange(ChangeFlags::kOwnership);
	}

	void TESObjectCELL::SetPublic(bool a_public)
	{
		if (a_public) {
			cellFlags.set(Flag::kPublicArea);
		} else {
			cellFlags.reset(Flag::kPublicArea);
		}
		AddChange(ChangeFlags::kFlags);
	}

	bool TESObjectCELL::UsesSkyLighting() const
	{
		return cellFlags.all(Flag::kUseSkyLighting);
	}

	bool TESObjectCELL::ReplaceNavMesh(const BSTSmartPointer<NavMesh>& a_old, const BSTSmartPointer<NavMesh>& a_new)
	{
		using func_t = decltype(&TESObjectCELL::ReplaceNavMesh);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18517, 18975) };
		return func(this, a_old, a_new);
	}

	void TESObjectCELL::SetCellCoordinates(std::int32_t a_x, std::int32_t a_y)
	{
		using func_t = decltype(&TESObjectCELL::SetCellCoordinates);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18509, 18964) };
		func(this, a_x, a_y);
	}

	void TESObjectCELL::SetHasTempData(bool a_hasTempData)
	{
		using func_t = decltype(&TESObjectCELL::SetHasTempData);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18641, 19115) };
		func(this, a_hasTempData);
	}

	void TESObjectCELL::SetInterior(bool a_interior)
	{
		using func_t = decltype(&TESObjectCELL::SetInterior);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18553, 19013) };
		func(this, a_interior);
	}

	void TESObjectCELL::SetNavMeshes(NavMeshArray* a_navMeshes)
	{
		using func_t = decltype(&TESObjectCELL::SetNavMeshes);
		static REL::Relocation<func_t> func{ RELOCATION_ID(18516, 18974) };
		func(this, a_navMeshes);
	}
}
