#include "RE/R/Renderer.h"

#include "RE/R/RendererShadowState.h"
#include "RE/S/State.h"

namespace RE
{
	namespace BSGraphics
	{
		void SetDirtyStates(bool a_isCompute)
		{
			using func_t = void (*)(bool);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75580, 77386) };
			func(a_isCompute);
		}

		Renderer* Renderer::GetSingleton() noexcept
		{
			static REL::Relocation<Renderer*> singleton{ RELOCATION_ID(524907, 411393) };
			return singleton.get();
		}

		void Renderer::UpdateCameraData(std::uint32_t a_flags)
		{
			using func_t = void (*)(Renderer*, std::uint32_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75472, 77258) };
			func(this, a_flags);
		}

		bool& Renderer::GetVolumetricLightingEnabled() noexcept
		{
			static REL::Relocation<bool*> enabled{ RELOCATION_ID(527940, 414913) };
			return *enabled;
		}

		NiTexture::RendererData* Renderer::CreateRenderTexture(std::uint32_t a_width, std::uint32_t a_height)
		{
			using func_t = decltype(&Renderer::CreateRenderTexture);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75507, 77299) };
			return func(this, a_width, a_height);
		}

		void Renderer::AddRefTexture(Texture* a_texture)
		{
			using func_t = decltype(&Renderer::AddRefTexture);
			static REL::Relocation<func_t> func{ RELOCATION_ID(530715, 77321) };
			func(this, a_texture);
		}

		void Renderer::ReleaseTexture(Texture* a_texture)
		{
			using func_t = decltype(&Renderer::ReleaseTexture);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75527, 77322) };
			func(this, a_texture);
		}

		void Renderer::GetTextureDimensions(Texture* a_texture, std::uint32_t* a_width, std::uint32_t* a_height)
		{
			using func_t = decltype(&Renderer::GetTextureDimensions);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75528, 77323) };
			func(this, a_texture, a_width, a_height);
		}

		Texture* Renderer::CreateTextureFromStream(BSResourceNiBinaryStream* a_stream)
		{
			using func_t = decltype(&Renderer::CreateTextureFromStream);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75509, 77301) };
			return func(this, a_stream);
		}

		std::int32_t Renderer::LoadTextureFromStream(REX::W32::ID3D11Device* a_device, BSResourceNiBinaryStream* a_stream, Texture** a_texture, DDSInfo* a_ddsInfo, std::uint32_t a_param5, std::uint32_t a_param6)
		{
			using func_t = decltype(&Renderer::LoadTextureFromStream);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75721, 77533) };
			return func(a_device, a_stream, a_texture, a_ddsInfo, a_param5, a_param6);
		}

		std::int32_t Renderer::CreateTextureFromDDS(REX::W32::ID3D11Device* a_device, DDSInfo::DDS_HEADER* a_header, void* a_bitData, std::uint64_t a_bitSize, Texture** a_texture, std::uint64_t a_param6, std::int32_t a_param7)
		{
			using func_t = decltype(&Renderer::CreateTextureFromDDS);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75725, 77539) };
			return func(a_device, a_header, a_bitData, a_bitSize, a_texture, a_param6, a_param7);
		}

		TriShape* Renderer::CreateTriShape(NiStream* a_stream, VertexDesc a_vertexDesc, std::int32_t a_vertexCount, std::uint32_t a_indexCount)
		{
			using func_t = decltype(&Renderer::CreateTriShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75473, 77259) };
			return func(this, a_stream, a_vertexDesc, a_vertexCount, a_indexCount);
		}

		TriShape* Renderer::CreateTriShapeFromData(void* a_vertexData, std::uint32_t a_vertexBytes, VertexDesc a_vertexDesc, void* a_indexData, std::uint32_t a_indexCount)
		{
			using func_t = decltype(&Renderer::CreateTriShapeFromData);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75474, 77260) };
			return func(this, a_vertexData, a_vertexBytes, a_vertexDesc, a_indexData, a_indexCount);
		}

		TriShape* Renderer::CreateTriShapeSharingVertexBuffer(VertexBufferData* a_source, VertexDesc a_vertexDesc, void* a_indexData, std::uint32_t a_indexCount)
		{
			using func_t = decltype(&Renderer::CreateTriShapeSharingVertexBuffer);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75476, 77262) };
			return func(this, a_source, a_vertexDesc, a_indexData, a_indexCount);
		}

		DynamicTriShape* Renderer::CreateDynamicTriShape(NiStream* a_stream, VertexDesc a_vertexDesc, std::int32_t a_vertexCount, std::uint32_t a_indexCount)
		{
			using func_t = decltype(&Renderer::CreateDynamicTriShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75481, 77268) };
			return func(this, a_stream, a_vertexDesc, a_vertexCount, a_indexCount);
		}

		DynamicTriShape* Renderer::CreateDynamicTriShapeFromData(void* a_vertexData, std::int32_t a_vertexBytes, VertexDesc a_vertexDesc, std::int32_t a_vertexCount, void* a_indexData, std::uint32_t a_indexCount)
		{
			using func_t = decltype(&Renderer::CreateDynamicTriShapeFromData);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75482, 77269) };
			return func(this, a_vertexData, a_vertexBytes, a_vertexDesc, a_vertexCount, a_indexData, a_indexCount);
		}

		LineShape* Renderer::CreateLineShape(void* a_vertexData, std::uint32_t a_vertexBytes, VertexDesc a_vertexDesc, std::uint64_t a_param5, void* a_indexData, std::int32_t a_indexCount)
		{
			using func_t = decltype(&Renderer::CreateLineShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75493, 77281) };
			return func(this, a_vertexData, a_vertexBytes, a_vertexDesc, a_param5, a_indexData, a_indexCount);
		}

		DynamicLineShape* Renderer::CreateDynamicLineShape(void* a_vertexData, std::int32_t a_vertexBytes, VertexDesc a_vertexDesc, std::int32_t a_vertexCount, void* a_indexData, std::int32_t a_indexCount)
		{
			using func_t = decltype(&Renderer::CreateDynamicLineShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75496, 77286) };
			return func(this, a_vertexData, a_vertexBytes, a_vertexDesc, a_vertexCount, a_indexData, a_indexCount);
		}

		VertexBufferData* Renderer::CreateVertexBufferData(std::uint32_t a_size, void* a_data)
		{
			using func_t = decltype(&Renderer::CreateVertexBufferData);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75502, 77293) };
			return func(this, a_size, a_data);
		}

		void Renderer::DestroyVertexBufferData(VertexBufferData* a_data)
		{
			using func_t = decltype(&Renderer::DestroyVertexBufferData);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75506, 77297) };
			func(this, a_data);
		}

		void Renderer::AddRefDynamicTriShape(DynamicTriShape* a_shape)
		{
			using func_t = decltype(&Renderer::AddRefDynamicTriShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(530711, 77279) };
			func(this, a_shape);
		}

		void Renderer::ReleaseDynamicTriShape(DynamicTriShape* a_shape)
		{
			using func_t = decltype(&Renderer::ReleaseDynamicTriShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75492, 77280) };
			func(this, a_shape);
		}

		void Renderer::AddRefLineShape(LineShape* a_shape)
		{
			using func_t = decltype(&Renderer::AddRefLineShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(530712, 77283) };
			func(this, a_shape);
		}

		void Renderer::AddRefDynamicLineShape(DynamicLineShape* a_shape)
		{
			using func_t = decltype(&Renderer::AddRefDynamicLineShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(530713, 77291) };
			func(this, a_shape);
		}

		void Renderer::ReleaseDynamicLineShape(DynamicLineShape* a_shape)
		{
			using func_t = decltype(&Renderer::ReleaseDynamicLineShape);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75501, 77292) };
			func(this, a_shape);
		}

		void Renderer::SaveRenderTargetToFile(RENDER_TARGET a_renderTarget, const char* a_filePath, BSGraphics::TextureFileFormat a_textureFileFormat)
		{
			using func_t = decltype(&Renderer::SaveRenderTargetToFile);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75522, 77316) };
			return func(this, a_renderTarget, a_filePath, a_textureFileFormat);
		}

		void Renderer::Init(RendererInitOSData* a_data, ApplicationWindowProperties* a_windowProps, REX::W32::HWND a_window)
		{
			using func_t = decltype(&Renderer::Init);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75445, 77226) };
			return func(this, a_data, a_windowProps, a_window);
		}

		void Renderer::Begin(std::uint32_t a_windowID)
		{
			using func_t = decltype(&Renderer::Begin);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75460, 77245) };
			return func(this, a_windowID);
		}

		void Renderer::CreateSwapChain(REX::W32::HWND* a_window, bool a_setCurrent)
		{
			using func_t = decltype(&Renderer::CreateSwapChain);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75457, 77242) };
			return func(this, a_window, a_setCurrent);
		}

		void Renderer::End()
		{
			constexpr bool          kSkipHMDSubmit = false;
			constexpr std::uint32_t kDefaultSubmitFlags = 0;

			using func_t = void (*)(Renderer*, bool, std::uint32_t);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75461, 77246) };
			return func(this, kSkipHMDSubmit, kDefaultSubmitFlags);
		}

		void Renderer::KillWindow(std::uint32_t a_windowID)
		{
			using func_t = decltype(&Renderer::KillWindow);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75452, 77237) };
			return func(this, a_windowID);
		}

		void Renderer::Lock()
		{
			using func_t = decltype(&Renderer::Lock);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75458, 77243) };
			return func(this);
		}

		void Renderer::Unlock()
		{
			using func_t = decltype(&Renderer::Unlock);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75459, 77244) };
			return func(this);
		}

		void Renderer::ResizeWindow(std::uint32_t a_windowID, std::uint32_t a_width, std::uint32_t a_height, bool a_fullscreen, bool a_borderless)
		{
			using func_t = decltype(&Renderer::ResizeWindow);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75449, 77234) };
			return func(this, a_windowID, a_width, a_height, a_fullscreen, a_borderless);
		}

		void Renderer::RequestWindowResize(std::uint32_t a_width, std::uint32_t a_height)
		{
			using func_t = decltype(&Renderer::RequestWindowResize);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75450, AE_CHECK(SKSE::RUNTIME_SSE_1_7_99, 77235, 524254)) };
			return func(this, a_width, a_height);
		}

		void Renderer::SetWindowPosition(std::uint32_t a_windowID, std::int32_t a_x, std::int32_t a_y)
		{
			using func_t = decltype(&Renderer::SetWindowPosition);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75448, 77233) };
			return func(this, a_windowID, a_x, a_y);
		}

		void Renderer::SetWindowActiveState(bool a_show)
		{
			using func_t = decltype(&Renderer::SetWindowActiveState);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75451, 77236) };
			return func(this, a_show);
		}

		void Renderer::WindowSizeChanged(std::uint32_t a_windowID)
		{
			using func_t = decltype(&Renderer::WindowSizeChanged);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75453, 77238) };
			return func(this, a_windowID);
		}

		void Renderer::ResetWindow(std::uint32_t a_windowID)
		{
			using func_t = decltype(&Renderer::ResetWindow);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75454, 77239) };
			return func(this, a_windowID);
		}

		void Renderer::SetRenderTarget(std::uint32_t a_renderTargetSlot, RENDER_TARGET a_renderTarget, SetRenderTargetMode a_mode, bool a_updateViewport)
		{
			using func_t = decltype(&Renderer::SetRenderTarget);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75654, 77453) };
			return func(this, a_renderTargetSlot, a_renderTarget, a_mode, a_updateViewport);
		}

		void Renderer::UpdateViewPort(std::uint32_t a_unk1, std::uint32_t a_unk2, bool a_unk3)
		{
			using func_t = decltype(&Renderer::UpdateViewPort);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75455, 77240) };
			return func(this, a_unk1, a_unk2, a_unk3);
		}

		REX::W32::ID3D11Buffer** Renderer::GetID3D11Resource(std::uint64_t a_bufferType, std::uint32_t** a_outIndex, std::uint32_t a_bufferKind)
		{
			using func_t = decltype(&Renderer::GetID3D11Resource);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75561, 77362) };
			return func(this, a_bufferType, a_outIndex, a_bufferKind);
		}

		void Renderer::DrawIndexedInstancedTriangles(TriShape* a_buffers, std::uint32_t a_startIndex, std::int32_t a_triangleCount, std::int32_t a_instanceCount, VertexDesc a_vertexDesc, VertexBuffer* a_secondaryStream)
		{
			using func_t = decltype(&Renderer::DrawIndexedInstancedTriangles);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75479, 77265) };
			func(this, a_buffers, a_startIndex, a_triangleCount, a_instanceCount, a_vertexDesc, a_secondaryStream);
		}

		void Renderer::ApplyState(bool a_arg2)
		{
			using func_t = decltype(&Renderer::ApplyState);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75462, 77247) };
			return func(this, a_arg2);
		}

		void Renderer::SubmitAccumulator(NiCamera* a_camera, BSShaderAccumulator* a_accumulator, std::uint32_t a_renderFlags)
		{
			using func_t = decltype(&Renderer::SubmitAccumulator);
			static REL::Relocation<func_t> func{ RELOCATION_ID(99789, 106436) };
			return func(a_camera, a_accumulator, a_renderFlags);
		}

		void Renderer::StartAccumulating(NiCamera* a_camera, BSShaderAccumulator* a_accumulator, std::uint32_t a_renderFlags)
		{
			using func_t = decltype(&Renderer::StartAccumulating);
			static REL::Relocation<func_t> func{ RELOCATION_ID(99790, 106437) };
			return func(a_camera, a_accumulator, a_renderFlags);
		}

		void Renderer::FinishAccumulatingPostResolveDepth(NiCamera* a_unusedCamera, BSShaderAccumulator* a_accumulator, std::uint32_t a_renderFlags)
		{
			using func_t = decltype(&Renderer::FinishAccumulatingPostResolveDepth);
			static REL::Relocation<func_t> func{ RELOCATION_ID(99791, 106438) };
			return func(a_unusedCamera, a_accumulator, a_renderFlags);
		}

		void Renderer::Shutdown()
		{
			using func_t = decltype(&Renderer::Shutdown);
			static REL::Relocation<func_t> func{ RELOCATION_ID(75447, 77228) };
			return func(this);
		}

		[[nodiscard]] RendererData* Renderer::GetRendererDataSingleton()
		{
			// Location is a global pointer to the RendererData in the Renderer singleton
			static REL::Relocation<RendererData**> singleton{ RELOCATION_ID(524728, 411347) };
			return *singleton;
		}

		[[nodiscard]] ScreenSize Renderer::GetScreenSize()
		{
			const auto state = RE::BSGraphics::State::GetSingleton();
			return ScreenSize{ state->screenWidth, state->screenHeight };
		}

		[[nodiscard]] REX::W32::ID3D11Device* Renderer::GetDevice()
		{
			// Location is a global pointer to the device in the Renderer Data
			static REL::Relocation<REX::W32::ID3D11Device**> device{ RELOCATION_ID(524729, 411348) };
			return *device;
		}

		[[nodiscard]] RendererWindow* Renderer::GetCurrentRenderWindow()
		{
			// Location is a global pointer to the current renderWindow (which is not necessarily at index 0 in the renderWindows array)
			static REL::Relocation<RendererWindow**> renderWindow{ RELOCATION_ID(524730, 411349) };
			return *renderWindow;
		}

		void Renderer::PrepareVSConstantGroup(ConstantGroupLevel level)
		{
			auto* shadowState = RendererShadowState::GetSingleton();
			auto* deviceContext = GetSingleton()->GetRuntimeData().context;

			auto& group = shadowState->GetVSConstantGroup(level);
			if (group.buffer != nullptr) {
				REX::W32::D3D11_MAPPED_SUBRESOURCE resource;
				deviceContext->Map(group.buffer, 0, REX::W32::D3D11_MAP_WRITE_DISCARD, 0, &resource);
				group.data = resource.data;
			}
		}

		void Renderer::PreparePSConstantGroup(ConstantGroupLevel level)
		{
			auto* shadowState = RendererShadowState::GetSingleton();
			auto* deviceContext = GetSingleton()->GetRuntimeData().context;

			auto& group = shadowState->GetPSConstantGroup(level);
			if (group.buffer != nullptr) {
				REX::W32::D3D11_MAPPED_SUBRESOURCE resource;
				deviceContext->Map(group.buffer, 0, REX::W32::D3D11_MAP_WRITE_DISCARD, 0, &resource);
				group.data = resource.data;
			}
		}

		void Renderer::FlushVSConstantGroup(ConstantGroupLevel level)
		{
			auto* shadowState = RendererShadowState::GetSingleton();
			auto* deviceContext = GetSingleton()->GetRuntimeData().context;

			auto& group = shadowState->GetVSConstantGroup(level);
			if (group.buffer != nullptr) {
				deviceContext->Unmap(group.buffer, 0);
			}
		}

		void Renderer::FlushPSConstantGroup(ConstantGroupLevel level)
		{
			auto* shadowState = RendererShadowState::GetSingleton();
			auto* deviceContext = GetSingleton()->GetRuntimeData().context;

			auto& group = shadowState->GetPSConstantGroup(level);
			if (group.buffer != nullptr) {
				deviceContext->Unmap(group.buffer, 0);
			}
		}

		void Renderer::ApplyVSConstantGroup(ConstantGroupLevel level)
		{
			auto* shadowState = RendererShadowState::GetSingleton();
			auto* deviceContext = GetSingleton()->GetRuntimeData().context;

			auto& group = shadowState->GetVSConstantGroup(level);

			static const bool isVr = REL::Module::IsVR();
			if (isVr) {
				auto&      vrData = shadowState->GetVRRuntimeData();
				auto*      buffer = group.buffer;
				const auto bufferIndex = static_cast<UINT>(level);
				if (vrData.VSConstantBuffers[bufferIndex] != buffer) {
					deviceContext->VSSetConstantBuffers(bufferIndex, 1, &group.buffer);
					vrData.VSConstantBuffers[bufferIndex] = buffer;
				}
			} else {
				deviceContext->VSSetConstantBuffers(static_cast<UINT>(level), 1, &group.buffer);
			}
		}

		void Renderer::ApplyPSConstantGroup(ConstantGroupLevel level)
		{
			auto* shadowState = RendererShadowState::GetSingleton();
			auto* deviceContext = GetSingleton()->GetRuntimeData().context;

			auto& group = shadowState->GetPSConstantGroup(level);

			static const bool isVr = REL::Module::IsVR();
			if (isVr) {
				auto&      vrData = shadowState->GetVRRuntimeData();
				auto*      buffer = group.buffer;
				const auto bufferIndex = static_cast<UINT>(level);
				if (vrData.PSConstantBuffers[bufferIndex] != buffer) {
					deviceContext->PSSetConstantBuffers(bufferIndex, 1, &group.buffer);
					vrData.PSConstantBuffers[bufferIndex] = buffer;
				}
			} else {
				deviceContext->PSSetConstantBuffers(static_cast<UINT>(level), 1, &group.buffer);
			}
		}
	}
}
