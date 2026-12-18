/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/Campaign.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/MenuItems/Campaign.hpp"
namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Campaign_Func {

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(char* textToStore), false, Address::SHC_3BB0A8C1_0x004DA750,
                &OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray)
            StoreStringInMenuStringArray;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(char* filename), false, Address::SHC_3BB0A8C1_0x004DAF50,
                &OpenSHC::UI::MenuItems::Campaign::LoadScoresFileToMemory)
            LoadScoresFileToMemory;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(undefined4 param_1, undefined4 param_2), false,
                Address::SHC_3BB0A8C1_0x004DB180, &OpenSHC::UI::MenuItems::Campaign::BuildIntroLogoSequence)
            BuildIntroLogoSequence;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004DB210,
                &OpenSHC::UI::MenuItems::Campaign::PrepareHistoryBook)
            PrepareHistoryBook;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int storedMenuStringIndex, undefined4 param_2, undefined4 param_3,
                                        int allowedWidth, undefined4 param_5, int fontSize),
                false, Address::SHC_3BB0A8C1_0x004DB300, &OpenSHC::UI::MenuItems::Campaign::TrimStoredMenuString)
            TrimStoredMenuString;

            MACRO_FUNCTION_RESOLVER(void(__cdecl*)(char* param_1, int param_2), false, Address::SHC_3BB0A8C1_0x004E1810,
                &OpenSHC::UI::MenuItems::Campaign::WriteMissionToScoresFile)
            WriteMissionToScoresFile;

        } // namespace Campaign_Func
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
