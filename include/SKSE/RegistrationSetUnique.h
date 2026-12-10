#pragma once

#include "RE/A/ActiveEffect.h"
#include "RE/B/BGSRefAlias.h"
#include "RE/B/BSFixedString.h"
#include "RE/F/FunctionArguments.h"
#include "RE/I/IObjectHandlePolicy.h"
#include "RE/T/TESForm.h"
#include "RE/T/TypeTraits.h"
#include "RE/V/VirtualMachine.h"

#include "SKSE/API.h"
#include "SKSE/Impl/RegistrationTraits.h"
#include "SKSE/Interfaces.h"

namespace SKSE
{
	namespace Impl
	{
		class RegistrationSetUniqueBase
		{
		public:
			RegistrationSetUniqueBase() = delete;
			RegistrationSetUniqueBase(const std::string_view& a_eventName);
			RegistrationSetUniqueBase(const RegistrationSetUniqueBase& a_rhs);
			RegistrationSetUniqueBase(RegistrationSetUniqueBase&& a_rhs);
			~RegistrationSetUniqueBase();

			RegistrationSetUniqueBase& operator=(const RegistrationSetUniqueBase& a_rhs);
			RegistrationSetUniqueBase& operator=(RegistrationSetUniqueBase&& a_rhs);

			bool Register(RE::TESForm* a_form);
			bool Register(RE::BGSRefAlias* a_alias);
			bool Register(RE::ActiveEffect* a_activeEffect);
			bool Unregister(RE::TESForm* a_form);
			bool Unregister(RE::BGSRefAlias* a_alias);
			bool Unregister(RE::ActiveEffect* a_activeEffect);
			bool Unregister(RE::VMHandle a_handle);
			bool Unregister(RE::FormID a_uniqueID);
			void Clear();
			bool Save(SerializationInterface* a_intfc, std::uint32_t a_type, std::uint32_t a_version);
			bool Save(SerializationInterface* a_intfc);
			bool Load(SerializationInterface* a_intfc);
			void Revert(SerializationInterface*);

		protected:
			using Lock = std::recursive_mutex;
			using Locker = std::lock_guard<Lock>;

			bool Register(const void* a_object, RE::FormID a_formID, RE::VMTypeID a_typeID);
			bool Unregister(const void* a_object, RE::FormID a_formID, RE::VMTypeID a_typeID);

			std::map<RE::FormID, std::set<RE::VMHandle>> _regs;
			std::string                                  _eventName;
			mutable Lock                                 _lock;
		};

		template <class Enable, class... Args>
		class RegistrationSetUnique;

		template <class... Args>
		class RegistrationSetUnique<
			std::enable_if_t<
				std::conjunction_v<
					RE::BSScript::is_return_convertible<Args>...>>,
			Args...> :
			public RegistrationSetUniqueBase
		{
		private:
			using super = RegistrationSetUniqueBase;

		public:
			RegistrationSetUnique() = delete;
			RegistrationSetUnique(const RegistrationSetUnique&) = default;
			RegistrationSetUnique(RegistrationSetUnique&&) = default;

			inline RegistrationSetUnique(const std::string_view& a_eventName) :
				super(a_eventName)
			{
			}

			~RegistrationSetUnique() = default;

			RegistrationSetUnique& operator=(const RegistrationSetUnique&) = default;
			RegistrationSetUnique& operator=(RegistrationSetUnique&&) = default;

			inline void SendEvent(RE::TESObjectREFR* a_target, Args... a_args)
			{
				assert(a_target);
				if (a_target) {
					Dispatch(a_target->GetFormID(), std::move(a_args)...);
				}
			}

			inline void QueueEvent(RE::TESObjectREFR* a_target, Args... a_args)
			{
				assert(a_target);
				if (!a_target) {
					return;
				}

				std::tuple args(VMArg(std::forward<Args>(a_args))...);
				auto       task = GetTaskInterface();
				assert(task);
				if (task) {
					// Dispatch is keyed by FormID, so the queued task only needs the ID. Holding a
					// RE::NiPointer<RE::TESObjectREFR> here would pin BSHandleRefObject::_refCount,
					// which has only 10 usable bits before it carries into kHandleValid (1 << 10)
					// and the handle index kept in bits 11..31.
					const auto targetID = a_target->GetFormID();
					task->AddTask([targetID, args, this]() mutable {
						if (IsTargetLoaded(targetID)) {
							Dispatch_Tuple(targetID, std::move(args), index_sequence_for_tuple<decltype(args)>{});
						}
					});
				}
			}

		private:
			// The queued task holds only a FormID, so confirm the target is still in the form
			// map before dispatching instead of sending to a reference that has since unloaded.
			// Uses the untyped lookup on purpose: the typed overload instantiates
			// TESForm::As<T>, whose definition lives in FormTraits.h, and this header must not
			// depend on consumers including it.
			[[nodiscard]] static bool IsTargetLoaded(RE::FormID a_targetID)
			{
				return RE::TESForm::LookupByID(a_targetID) != nullptr;
			}

			inline void Dispatch(RE::FormID a_targetID, Args... a_args)
			{
				RE::BSFixedString eventName(_eventName);

				if (auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton()) {
					if (const auto it = _regs.find(a_targetID); it != _regs.end()) {
						for (auto& handle : it->second) {
							auto copy = std::make_tuple(a_args...);
							std::apply([&](auto&&... a_copy) {
								auto args = RE::MakeFunctionArguments(std::forward<Args>(a_copy)...);
								vm->SendEvent(handle, eventName, args);
							},
								copy);
						}
					}
				}
			}

			template <class Tuple, std::size_t... I>
			inline void Dispatch_Tuple(RE::FormID a_targetID, Tuple&& a_tuple, std::index_sequence<I...>)
			{
				Dispatch(a_targetID, std::get<I>(std::forward<Tuple>(a_tuple)).Unpack()...);
			}
		};

		template <>
		class RegistrationSetUnique<void> : public RegistrationSetUniqueBase
		{
		private:
			using super = RegistrationSetUniqueBase;

		public:
			RegistrationSetUnique() = delete;
			RegistrationSetUnique(const RegistrationSetUnique&) = default;
			RegistrationSetUnique(RegistrationSetUnique&&) = default;

			inline RegistrationSetUnique(const std::string_view& a_eventName) :
				super(a_eventName)
			{
			}

			~RegistrationSetUnique() = default;

			RegistrationSetUnique& operator=(const RegistrationSetUnique&) = default;
			RegistrationSetUnique& operator=(RegistrationSetUnique&&) = default;

			inline void SendEvent(RE::TESObjectREFR* a_target)
			{
				assert(a_target);
				if (a_target) {
					Dispatch(a_target->GetFormID());
				}
			}

			inline void QueueEvent(RE::TESObjectREFR* a_target)
			{
				assert(a_target);
				if (!a_target) {
					return;
				}

				auto task = GetTaskInterface();
				assert(task);
				if (task) {
					// Dispatch is keyed by FormID, so the queued task only needs the ID. Holding a
					// RE::NiPointer<RE::TESObjectREFR> here would pin BSHandleRefObject::_refCount,
					// which has only 10 usable bits before it carries into kHandleValid (1 << 10)
					// and the handle index kept in bits 11..31.
					const auto targetID = a_target->GetFormID();
					task->AddTask([targetID, this]() {
						if (IsTargetLoaded(targetID)) {
							Dispatch(targetID);
						}
					});
				}
			}

		private:
			// The queued task holds only a FormID, so confirm the target is still in the form
			// map before dispatching instead of sending to a reference that has since unloaded.
			// Uses the untyped lookup on purpose: the typed overload instantiates
			// TESForm::As<T>, whose definition lives in FormTraits.h, and this header must not
			// depend on consumers including it.
			[[nodiscard]] static bool IsTargetLoaded(RE::FormID a_targetID)
			{
				return RE::TESForm::LookupByID(a_targetID) != nullptr;
			}

			inline void Dispatch(RE::FormID a_targetID)
			{
				RE::BSFixedString eventName(_eventName);

				if (auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton()) {
					if (const auto it = _regs.find(a_targetID); it != _regs.end()) {
						for (auto& handle : it->second) {
							auto args = RE::MakeFunctionArguments();
							vm->SendEvent(handle, eventName, args);
						}
					}
				}
			}
		};
	}

	template <class... Args>
	using RegistrationSetUnique = Impl::RegistrationSetUnique<void, Args...>;
}
