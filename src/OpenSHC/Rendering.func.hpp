/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Rendering.func.hpp'
*/

#pragma once

#include "OpenSHC/Rendering.hpp"
namespace OpenSHC {
namespace Rendering_Func {

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0044E510, &OpenSHC::Rendering::InitBlendFilterArraysUnk)
    InitBlendFilterArraysUnk;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00452900, &OpenSHC::Rendering::RenderTerrainTilesCenterPiece)
    RenderTerrainTilesCenterPiece;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x00453600, &OpenSHC::Rendering::ApplyBlending)
    ApplyBlending;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00453B00, &OpenSHC::Rendering::BlitMapImageWithVerticalClip)
    BlitMapImageWithVerticalClip;

    MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00454080,
        &OpenSHC::Rendering::BlitMapImageWithVerticalClipAndYOffset)
    BlitMapImageWithVerticalClipAndYOffset;

} // namespace Rendering_Func
} // namespace OpenSHC
