/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuViews/InGamePanel.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace InGamePanel {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            void __cdecl RenderScribeFrame();

            void __cdecl RenderGoldValue();

            void __cdecl RenderConnectAndPathLinkageInfoTextDisplayElement(int posX, int posY, DWORD tileType);

            void __cdecl TransformAndRenderPercentage(int xPos, int yPos, int valueUnk, BOOLEnum otherImageFlagUnk);

            void __cdecl RenderBottomLeftDateDisplayElement(int posX, int posY, DWORD elementState);

            void __cdecl RenderStartingGoodDisplayElement(int posX, int posY, DWORD elementState);

        } // namespace InGamePanel
    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC
