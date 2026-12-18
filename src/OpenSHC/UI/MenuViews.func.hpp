/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuViews.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuViews.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuViews_Func {

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004F4070,
            &OpenSHC::UI::MenuViews::RenderNoViewsFoundWarning)
        RenderNoViewsFoundWarning;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004F6210, &OpenSHC::UI::MenuViews::RenderCurrentMenuView)
        RenderCurrentMenuView;

    } // namespace MenuViews_Func
} // namespace UI
} // namespace OpenSHC
