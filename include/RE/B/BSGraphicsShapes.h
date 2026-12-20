#pragma once

#include "RE/V/VertexDesc.h"
#include <REX/W32/D3D11.h>

namespace RE
{
	namespace BSGraphics
	{
		/** @brief Renderer data of a BSDynamicTriShape: GPU buffers plus a CPU copy of the index data. */
		struct DynamicTriShape
		{
			REX::W32::ID3D11Buffer* vertexBuffer;      // 00
			REX::W32::ID3D11Buffer* indexBuffer;       // 08
			VertexDesc              vertexDesc;        // 10
			std::int32_t            unk18;             // 18 - initialised to -1
			std::uint32_t           vertexBufferSize;  // 1C - vertex stride * vertex count
			volatile std::uint32_t  refCount;          // 20
			std::uint32_t           pad24;             // 24
			std::uint8_t*           rawVertexData;     // 28 - only the stream creator sets it; never freed, uninitialised otherwise
			std::uint16_t*          rawIndexData;      // 30 - freed on release
		};
		static_assert(sizeof(DynamicTriShape) == 0x38);

		/** @brief Renderer data of a BSLines: GPU buffers only, no CPU copy. */
		struct LineShape
		{
			REX::W32::ID3D11Buffer* vertexBuffer;  // 00
			REX::W32::ID3D11Buffer* indexBuffer;   // 08
			VertexDesc              vertexDesc;    // 10
			volatile std::uint32_t  refCount;      // 18
			std::uint32_t           pad1C;         // 1C
		};
		static_assert(sizeof(LineShape) == 0x20);

		/** @brief Renderer data of a BSDynamicLines; same layout as DynamicTriShape, but offset 28 is never written. */
		struct DynamicLineShape
		{
			REX::W32::ID3D11Buffer* vertexBuffer;      // 00
			REX::W32::ID3D11Buffer* indexBuffer;       // 08
			VertexDesc              vertexDesc;        // 10
			std::int32_t            unk18;             // 18 - initialised to -1
			std::uint32_t           vertexBufferSize;  // 1C - vertex stride * vertex count
			volatile std::uint32_t  refCount;          // 20
			std::uint32_t           pad24;             // 24
			std::uint8_t*           unk28;             // 28
			std::uint16_t*          rawIndexData;      // 30 - always null here
		};
		static_assert(sizeof(DynamicLineShape) == 0x38);

		/** @brief Stand-alone vertex buffer with a CPU copy, shared by the TriShapes built from one skin. */
		struct VertexBufferData
		{
			REX::W32::ID3D11Buffer* buffer;   // 00
			std::uint8_t*           rawData;  // 08
			std::uint32_t           size;     // 10
			std::uint32_t           pad14;    // 14
		};
		static_assert(sizeof(VertexBufferData) == 0x18);
	}
}
