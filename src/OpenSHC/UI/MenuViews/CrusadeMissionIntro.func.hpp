/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuViews/CrusadeMissionIntro.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuViews/CrusadeMissionIntro.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace CrusadeMissionIntro_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004D8AB0,
                &OpenSHC::UI::MenuViews::CrusadeMissionIntro::MenuView_CrusadeMissionIntro_Prepare)
            MenuView_CrusadeMissionIntro_Prepare;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int imageID, int x, int y), false, Address::SHC_3BB0A8C1_0x004D8AE0,
                &OpenSHC::UI::MenuViews::CrusadeMissionIntro::RenderPlayerAvatars)
            RenderPlayerAvatars;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004DD7B0,
                &OpenSHC::UI::MenuViews::CrusadeMissionIntro::MenuView_CrusadeMissionIntro_DoEveryFrame)
            MenuView_CrusadeMissionIntro_DoEveryFrame;

        } // namespace CrusadeMissionIntro_Func
    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC
