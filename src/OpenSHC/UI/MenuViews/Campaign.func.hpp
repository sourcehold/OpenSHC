/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuViews/Campaign.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuViews/Campaign.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace Campaign_Func {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004D5810,
                &OpenSHC::UI::MenuViews::Campaign::RenderGreatestLordScreen)
            RenderGreatestLordScreen;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(ushort color), false, Address::SHC_3BB0A8C1_0x004DA360,
                &OpenSHC::UI::MenuViews::Campaign::ColorEntireScreen)
            ColorEntireScreen;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int loadedGfxIndex, int xPosInMenuRect, int yPosInMenuRect), false,
                Address::SHC_3BB0A8C1_0x004DA570, &OpenSHC::UI::MenuViews::Campaign::RenderGfxHelperUnk)
            RenderGfxHelperUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int gfxIndex, int x, int y, int blendStrength), false,
                Address::SHC_3BB0A8C1_0x004DA640, &OpenSHC::UI::MenuViews::Campaign::RenderMenuGfxHelper)
            RenderMenuGfxHelper;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int loadedMenuStringIndex, int xPos, int yPos, int maxWidth,
                                        uint color, int fontSize, BOOLEnum isSingleLine, int blendStrength),
                false, Address::SHC_3BB0A8C1_0x004DA6E0,
                &OpenSHC::UI::MenuViews::Campaign::DrawLoadedMenuStringHelperWithBlending)
            DrawLoadedMenuStringHelperWithBlending;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004DB490,
                &OpenSHC::UI::MenuViews::Campaign::RenderHistoryBookEdgeUnk)
            RenderHistoryBookEdgeUnk;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004DB5C0,
                &OpenSHC::UI::MenuViews::Campaign::MenuView_General_DoInitial_BlackBorderAndGfx)
            MenuView_General_DoInitial_BlackBorderAndGfx;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004DD750,
                &OpenSHC::UI::MenuViews::Campaign::MenuView_General_DoInitial_CrusadeAndRankMenu)
            MenuView_General_DoInitial_CrusadeAndRankMenu;

        } // namespace Campaign_Func
    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC
