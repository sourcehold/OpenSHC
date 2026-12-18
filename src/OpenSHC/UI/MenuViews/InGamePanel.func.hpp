/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuViews/InGamePanel.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuViews/InGamePanel.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace InGamePanel_Func {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00433260,
                &OpenSHC::UI::MenuViews::InGamePanel::RenderScribeFrame)
            RenderScribeFrame;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00433780,
                &OpenSHC::UI::MenuViews::InGamePanel::RenderGoldValue)
            RenderGoldValue;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int posX, int posY, DWORD tileType), false,
                Address::SHC_3BB0A8C1_0x00433BC0,
                &OpenSHC::UI::MenuViews::InGamePanel::RenderConnectAndPathLinkageInfoTextDisplayElement)
            RenderConnectAndPathLinkageInfoTextDisplayElement;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int xPos, int yPos, int valueUnk, BOOLEnum otherImageFlagUnk), false,
                Address::SHC_3BB0A8C1_0x00433C20, &OpenSHC::UI::MenuViews::InGamePanel::TransformAndRenderPercentage)
            TransformAndRenderPercentage;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int posX, int posY, DWORD elementState), false,
                Address::SHC_3BB0A8C1_0x00433D00,
                &OpenSHC::UI::MenuViews::InGamePanel::RenderBottomLeftDateDisplayElement)
            RenderBottomLeftDateDisplayElement;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int posX, int posY, DWORD elementState), false,
                Address::SHC_3BB0A8C1_0x00433DA0,
                &OpenSHC::UI::MenuViews::InGamePanel::RenderStartingGoodDisplayElement)
            RenderStartingGoodDisplayElement;

        } // namespace InGamePanel_Func
    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC
