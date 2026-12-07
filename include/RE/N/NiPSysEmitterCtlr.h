#pragma once

#include "RE/N/NiPSysModifierCtlr.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class NiInterpolator;

	class NiPSysEmitterCtlr : public NiPSysModifierCtlr
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiPSysEmitterCtlr;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiPSysEmitterCtlr;
		inline static constexpr auto VTABLE = VTABLE_NiPSysEmitterCtlr;

		~NiPSysEmitterCtlr() override;  // 00

		// override (NiPSysModifierCtlr)
		const NiRTTI*                      GetRTTI() const override;                                                                                                                                                                               // 02
		NiObject*                          CreateClone(NiCloningProcess& a_cloning) override;                                                                                                                                                      // 17
		void                               LoadBinary(NiStream& a_stream) override;                                                                                                                                                                // 18
		void                               LinkObject(NiStream& a_stream) override;                                                                                                                                                                // 19
		bool                               RegisterStreamables(NiStream& a_stream) override;                                                                                                                                                       // 1A
		void                               SaveBinary(NiStream& a_stream) override;                                                                                                                                                                // 1B
		bool                               IsEqual(NiObject* a_object) override;                                                                                                                                                                   // 1C
		void                               ProcessClone(NiCloningProcess& a_cloning) override;                                                                                                                                                     // 1D
		void                               Stop() override;                                                                                                                                                                                        // 26
		void                               Update(NiUpdateData& a_data) override;                                                                                                                                                                  // 27
		[[nodiscard]] bool                 TargetIsRequiredType() const override;                                                                                                                                                                  // 2E
		[[nodiscard]] std::uint16_t        GetInterpolatorCount() const override;                                                                                                                                                                  // 2F
		const char*                        GetInterpolatorID(std::uint16_t a_index = 0) override;                                                                                                                                                  // 30
		std::uint16_t                      GetInterpolatorIndex(const char* a_id) const override;                                                                                                                                                  // 31
		[[nodiscard]] NiInterpolator*      GetInterpolator(std::uint16_t a_index = 0) const override;                                                                                                                                              // 33
		void                               SetInterpolator(NiInterpolator* a_interpolator, std::uint16_t a_index = 0) override;                                                                                                                    // 34
		void                               ResetTimeExtrema() override;                                                                                                                                                                            // 35
		NiInterpolator*                    CreatePoseInterpolator(std::uint16_t a_index) override;                                                                                                                                                 // 37
		void                               SynchronizePoseInterpolator(NiInterpolator* a_interp, std::uint16_t a_index = 0) override;                                                                                                              // 38
		[[nodiscard]] NiBlendInterpolator* CreateBlendInterpolator(std::uint16_t a_index = 0, bool a_managerControlled = false, bool a_accumulateAnimations = false, float a_weightThreshold = 0.0, std::uint8_t a_arraySize = 2) const override;  // 39
		void                               GuaranteeTimeRange(float a_startTime, float a_endTime) override;                                                                                                                                        // 3A
		bool                               InterpolatorIsCorrectType(NiInterpolator* a_interpolator, std::uint16_t a_index) const override;                                                                                                        // 3B
		bool                               InterpTargetIsCorrectType(NiObjectNET* a_target) const override;                                                                                                                                        // 3C

		// members
		NiPointer<NiInterpolator> visibilityInterpolator;       // 60
		NiInterpolator*           cachedBirthRateInterpolator;  // 68
		float                     lastUpdateTime;               // 70
		float                     emissionRemainder;            // 74
		bool                      wasActive;                    // 78
		std::uint8_t              pad79[7];                     // 79
		float*                    spawnOffsets;                 // 80
		std::uint32_t             spawnOffsetsCapacity;         // 88
		std::uint32_t             spawnOffsetsSize;             // 8C
	};
	static_assert(sizeof(NiPSysEmitterCtlr) == 0x90);
}
