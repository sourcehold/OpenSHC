/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuViews/Campaign.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace Campaign {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            void __cdecl RenderGreatestLordScreen();

            void __cdecl ColorEntireScreen(ushort color);

            void __cdecl RenderLoadedGfxInMenuArea(int loadedGfxIndex, int xPosInMenuRect, int yPosInMenuRect);

            void __cdecl RenderMenuGfxHelper(int gfxIndex, int x, int y, int blendStrength);

            void __cdecl DrawLoadedMenuStringHelperWithBlending(int loadedMenuStringIndex, int xPos, int yPos,
                int maxWidth, uint color, int fontSize, BOOLEnum isSingleLine, int blendStrength);

            void __cdecl RenderAnimatedHistoryBookEdge();

            void __cdecl MenuView_General_DoInitial_BlackBorderAndGfx();

            void __cdecl MenuView_General_DoInitial_CrusadeAndRankMenu();

        } // namespace Campaign
    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC
