/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuModals/ProgressBarBox.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuModals/ProgressBarBox.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuModals {
        namespace ProgressBarBox_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int x, int y, int width, int height), false,
                Address::SHC_3BB0A8C1_0x00493560,
                &OpenSHC::UI::MenuModals::ProgressBarBox::MenuModalRenderFunction_ProgressBarBox)
            MenuModalRenderFunction_ProgressBarBox;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int progressValueUnk), false, Address::SHC_3BB0A8C1_0x00493690,
                &OpenSHC::UI::MenuModals::ProgressBarBox::RenderLoadAndSaveBar)
            RenderLoadAndSaveBar;

        } // namespace ProgressBarBox_Func
    } // namespace MenuModals
} // namespace UI
} // namespace OpenSHC
