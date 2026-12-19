#include "RE/O/ObjectTypeInfo.h"

#include "RE/I/IFunction.h"
#include "RE/L/LinkContext.h"

namespace RE
{
	namespace BSScript
	{
		class ErrorLogger;

		ObjectTypeInfo::ObjectTypeInfo(const BSFixedString& a_className)
		{
			name = a_className;
			parentTypeInfo = nullptr;
			docString = "";

			linkedValid = LinkValidState::kNotLinked;
			userFlagCount = 0;
			variableCount = 0;
			variableUserFlagCount = 0;
			initialValueCount = 0;
			propertyCount = 0;
			staticFunctionCount = 0;
			emptyStateMemberFunctionCount = 0;
			namedStateCount = 0;
			autoStateIndex = 0;
			data = nullptr;
		}

		BSFixedString ObjectTypeInfo::UserFlagInfo::GetUserFlag() const
		{
			auto sanitizedType = data & ~kSetOnObject;
			return *reinterpret_cast<BSFixedString*>(&sanitizedType);
		}

		auto ObjectTypeInfo::NamedStateInfo::GetFuncIter()
			-> Func*
		{
			return reinterpret_cast<Func*>((std::uintptr_t)this + memberFunctionOffset);
		}

		auto ObjectTypeInfo::NamedStateInfo::GetFuncIter() const
			-> const Func*
		{
			return reinterpret_cast<const Func*>((std::uintptr_t)this + memberFunctionOffset);
		}

		auto ObjectTypeInfo::NamedStateInfo::GetFuncSpan() const -> std::span<const Func>
		{
			return { GetFuncIter(), GetNumFuncs() };
		}

		ObjectTypeInfo::~ObjectTypeInfo()
		{
			ReleaseData(false);
		}

		const char* ObjectTypeInfo::GetName() const
		{
			return name.c_str();
		}

		ObjectTypeInfo* ObjectTypeInfo::GetParent()
		{
			return parentTypeInfo.get();
		}

		const ObjectTypeInfo* ObjectTypeInfo::GetParent() const
		{
			return parentTypeInfo.get();
		}

		TypeInfo::RawType ObjectTypeInfo::GetRawType() const
		{
			return stl::unrestricted_cast<TypeInfo::RawType>(this);
		}

		auto ObjectTypeInfo::GetUnlinkedFunctionIter()
			-> UnlinkedNativeFunction*
		{
			return reinterpret_cast<UnlinkedNativeFunction*>(data);
		}

		auto ObjectTypeInfo::GetUnlinkedFunctionIter() const
			-> const UnlinkedNativeFunction*
		{
			return reinterpret_cast<const UnlinkedNativeFunction*>(data);
		}

		auto ObjectTypeInfo::GetUserFlagIter()
			-> UserFlagInfo*
		{
			return reinterpret_cast<UserFlagInfo*>(data);
		}

		auto ObjectTypeInfo::GetUserFlagIter() const
			-> const UserFlagInfo*
		{
			return reinterpret_cast<const UserFlagInfo*>(data);
		}

		auto ObjectTypeInfo::GetUserFlagSpan() const -> std::span<const UserFlagInfo>
		{
			return { GetUserFlagIter(), GetNumUserFlags() };
		}

		std::uint32_t ObjectTypeInfo::GetTotalNumVariables() const
		{
			auto numVars = GetNumVariables();
			for (auto iter = GetParent(); iter; iter = iter->GetParent()) {
				numVars += iter->GetNumVariables();
			}
			return numVars;
		}

		auto ObjectTypeInfo::GetVariableIter()
			-> VariableInfo*
		{
			return reinterpret_cast<VariableInfo*>(GetUserFlagIter() + GetNumUserFlags());
		}

		auto ObjectTypeInfo::GetVariableSpan() const -> std::span<const VariableInfo>
		{
			return { GetVariableIter(), GetNumVariables() };
		}

		auto ObjectTypeInfo::GetVariableIter() const
			-> const VariableInfo*
		{
			return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + GetNumUserFlags());
		}

		auto ObjectTypeInfo::GetInitialValueIter()
			-> InitialValueInfo*
		{
			return reinterpret_cast<InitialValueInfo*>(GetVariableIter() + GetNumVariables());
		}

		auto ObjectTypeInfo::GetInitialValueIter() const
			-> const InitialValueInfo*
		{
			return reinterpret_cast<const InitialValueInfo*>(GetVariableIter() + GetNumVariables());
		}

		auto ObjectTypeInfo::GetInitialValueSpan() const -> std::span<const InitialValueInfo>
		{
			return { GetInitialValueIter(), GetNumInitalValues() };
		}

		auto ObjectTypeInfo::GetPropertyIter()
			-> PropertyInfo*
		{
			return reinterpret_cast<PropertyInfo*>(GetInitialValueIter() + GetNumInitalValues());
		}

		auto ObjectTypeInfo::GetPropertyIter() const
			-> const PropertyInfo*
		{
			return reinterpret_cast<const PropertyInfo*>(GetInitialValueIter() + GetNumInitalValues());
		}

		auto ObjectTypeInfo::GetPropertySpan() const -> std::span<const PropertyInfo>
		{
			return { GetPropertyIter(), GetNumProperties() };
		}

		auto ObjectTypeInfo::GetGlobalFuncIter()
			-> GlobalFuncInfo*
		{
			return reinterpret_cast<GlobalFuncInfo*>(GetPropertyIter() + GetNumProperties());
		}

		auto ObjectTypeInfo::GetGlobalFuncIter() const
			-> const GlobalFuncInfo*
		{
			return reinterpret_cast<const GlobalFuncInfo*>(GetPropertyIter() + GetNumProperties());
		}

		auto ObjectTypeInfo::GetGlobalFuncSpan() const -> std::span<const GlobalFuncInfo>
		{
			return { GetGlobalFuncIter(), GetNumGlobalFuncs() };
		}

		auto ObjectTypeInfo::GetMemberFuncIter()
			-> MemberFuncInfo*
		{
			return reinterpret_cast<MemberFuncInfo*>(GetGlobalFuncIter() + GetNumGlobalFuncs());
		}

		auto ObjectTypeInfo::GetMemberFuncIter() const
			-> const MemberFuncInfo*
		{
			return reinterpret_cast<const MemberFuncInfo*>(GetGlobalFuncIter() + GetNumGlobalFuncs());
		}

		auto ObjectTypeInfo::GetMemberFuncSpan() const -> std::span<const MemberFuncInfo>
		{
			return { GetMemberFuncIter(), GetNumMemberFuncs() };
		}

		auto ObjectTypeInfo::GetNamedStateIter()
			-> NamedStateInfo*
		{
			return reinterpret_cast<NamedStateInfo*>(GetMemberFuncIter() + GetNumMemberFuncs());
		}

		auto ObjectTypeInfo::GetNamedStateIter() const
			-> const NamedStateInfo*
		{
			return reinterpret_cast<const NamedStateInfo*>(GetMemberFuncIter() + GetNumMemberFuncs());
		}

		auto ObjectTypeInfo::GetNamedStateSpan() const -> std::span<const NamedStateInfo>
		{
			return { GetNamedStateIter(), GetNumNamedStates() };
		}

		std::uint32_t ObjectTypeInfo::GetPropertyIndex(const BSFixedString& a_name) const
		{
			const auto props = GetPropertyIter();
			if (props) {
				for (std::uint32_t i = 0; i < GetNumProperties(); ++i) {
					const auto& prop = props[i];
					if (prop.name == a_name) {
						return prop.info.autoVarIndex;
					}
				}
			}
			return static_cast<std::uint32_t>(-1);
		}

		void ObjectTypeInfo::LookupMemberVariableName(BSFixedString& a_nameOut, std::uint32_t a_slot)
		{
			auto type = BSTSmartPointer(this);
			while (type) {
				const auto          parent = type->parentTypeInfo;
				const std::uint32_t parentTotal = parent ? parent->GetTotalNumVariables() : 0;
				if (a_slot >= parentTotal) {
					a_slot -= parentTotal;
					if (a_slot < type->GetNumVariables()) {
						a_nameOut = type->GetVariableIter()[a_slot].name;
					}
					return;
				}
				type = parent;
			}
		}

		bool ObjectTypeInfo::LookupDeclaredMemberFunction(const BSFixedString& a_stateName, const BSFixedString& a_fnName, BSTSmartPointer<IFunction>& a_outFunc, const bool requireLinked)
		{
			a_outFunc = nullptr;
			if (linkedValid == LinkValidState::kLinkedValid || (!requireLinked && linkedValid == LinkValidState::kLinkedInvalid)) {
				if (!a_stateName.empty()) {
					for (const auto& stateInfo : GetNamedStateSpan()) {
						if (stateInfo.name == a_stateName) {
							for (auto& [func] : stateInfo.GetFuncSpan()) {
								if (func->GetName() == a_fnName) {
									a_outFunc = func;
									return true;
								}
							}
						}
					}
				} else {
					for (const auto& [func] : GetMemberFuncSpan()) {
						if (func->GetName() == a_fnName) {
							a_outFunc = func;
							return true;
						}
					}
				}
			} else if (linkedValid == LinkValidState::kNotLinked && !requireLinked) {
				auto unlinkedFunction = GetUnlinkedFunctionIter();
				while (unlinkedFunction != nullptr) {
					auto func = unlinkedFunction->func;
					if (func->GetName() == a_fnName && func->GetStateName() == a_stateName && !func->GetIsStatic()) {
						a_outFunc = func;
						return true;
					}
					unlinkedFunction = unlinkedFunction->next;
				}
			}

			return false;
		}

		bool ObjectTypeInfo::LookupDeclaredStaticFunction(const BSFixedString& a_fnName, BSTSmartPointer<IFunction>& a_outFunc, const bool requireLinked)
		{
			a_outFunc = nullptr;
			if (linkedValid == LinkValidState::kLinkedValid || (!requireLinked && linkedValid == LinkValidState::kLinkedInvalid)) {
				for (const auto& [func] : GetGlobalFuncSpan()) {
					if (func->GetName() == a_fnName) {
						a_outFunc = func;
						return true;
					}
				}
			} else if (linkedValid == LinkValidState::kNotLinked && !requireLinked) {
				auto unlinkedFunction = GetUnlinkedFunctionIter();
				while (unlinkedFunction != nullptr) {
					auto func = unlinkedFunction->func;
					if (func->GetName() == a_fnName && func->GetIsStatic()) {
						a_outFunc = func;
						return true;
					}
					unlinkedFunction = unlinkedFunction->next;
				}
			}

			return false;
		}

		[[nodiscard]] bool ObjectTypeInfo::HasAutoState() const noexcept
		{
			return autoStateIndex < namedStateCount;
		}

		const BSFixedString ObjectTypeInfo::GetInitialStateName() const
		{
			if (linkedValid == LinkValidState::kLinkedValid && HasAutoState()) {
				return GetNamedStateIter()[autoStateIndex].name;
			}
			return "";
		}

		bool ObjectTypeInfo::BindNativeFunction(IFunction* a_func, ErrorLogger* a_logger)
		{
			using func_t = decltype(&ObjectTypeInfo::BindNativeFunction);
			static REL::Relocation<func_t> func{ RELOCATION_ID(97540, 104325) };
			return func(this, a_func, a_logger);
		}

		bool ObjectTypeInfo::FinishLinking(LinkContext& a_context, ErrorLogger* a_logger)
		{
			using func_t = decltype(&ObjectTypeInfo::FinishLinking);
			static REL::Relocation<func_t> func{ RELOCATION_ID(97539, 104324) };
			return func(this, a_context, a_logger);
		}

		void ObjectTypeInfo::ReleaseData(const bool a_keepNativeFunctions)
		{
			UnlinkedNativeFunction* nativeList = nullptr;

			// destroys one function slot, first moving natives onto the unlinked list when asked to
			const auto releaseFunc = [&](BSTSmartPointer<IFunction>& a_func) {
				if (a_keepNativeFunctions && a_func->GetIsNative()) {
					auto* node = new UnlinkedNativeFunction();
					node->next = nativeList;
					node->func = a_func;
					nativeList = node;
				}
				std::destroy_at(&a_func);
			};

			if (linkedValid == LinkValidState::kLinkedInvalid || linkedValid == LinkValidState::kLinkedValid) {
				for (auto *it = GetUserFlagIter(), *end = it + GetNumUserFlags(); it != end; ++it) {
					it->data &= ~UserFlagInfo::kSetOnObject;
					std::destroy_at(reinterpret_cast<BSFixedString*>(&it->data));
				}
				for (auto *it = GetVariableIter(), *end = it + GetNumVariables(); it != end; ++it) {
					std::destroy_at(&it->name);
				}
				for (auto *it = GetInitialValueIter(), *end = it + GetNumInitalValues(); it != end; ++it) {
					std::destroy_at(&it->initialValue);
				}
				for (auto *it = GetPropertyIter(), *end = it + GetNumProperties(); it != end; ++it) {
					std::destroy_at(it);
				}
				for (auto *it = GetGlobalFuncIter(), *end = it + GetNumGlobalFuncs(); it != end; ++it) {
					releaseFunc(it->func);
				}
				for (auto *it = GetMemberFuncIter(), *end = it + GetNumMemberFuncs(); it != end; ++it) {
					releaseFunc(it->func);
				}
				for (auto *state = GetNamedStateIter(), *end = state + GetNumNamedStates(); state != end; ++state) {
					for (auto *fn = state->GetFuncIter(), *fnEnd = fn + state->GetNumFuncs(); fn != fnEnd; ++fn) {
						releaseFunc(fn->func);
					}
					std::destroy_at(&state->name);
				}
				RE::free(data);
				data = nativeList;
			} else if (!a_keepNativeFunctions) {
				for (auto* node = GetUnlinkedFunctionIter(); node != nullptr;) {
					auto* next = node->next;
					std::destroy_at(&node->func);
					RE::free(node);
					node = next;
				}
				data = nullptr;
			}

			docString = "";

			linkedValid = LinkValidState::kNotLinked;
			userFlagCount = 0;
			variableCount = 0;
			variableUserFlagCount = 0;
			initialValueCount = 0;
			propertyCount = 0;
			staticFunctionCount = 0;
			emptyStateMemberFunctionCount = 0;
			namedStateCount = 0;
			autoStateIndex = 0;

			if (!a_keepNativeFunctions) {
				name = "";
				parentTypeInfo = nullptr;
			}
		}
	}
}
