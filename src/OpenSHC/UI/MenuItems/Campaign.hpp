/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/Campaign.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Campaign {

            void __cdecl StoreStringInMenuStringArray(TCHAR* textToStore);

            void __cdecl LoadScoresFileToMemory(char* filename);

            void __cdecl BuildIntroLogoSequence(undefined4 param_1, undefined4 param_2);

            void __cdecl PrepareHistoryBook();

            void __cdecl TrimStoredMenuString(int storedMenuStringIndex, undefined4 param_2, undefined4 param_3,
                int allowedWidth, undefined4 param_5, int fontSize);

            void __cdecl WriteMissionToScoresFile(char* param_1, int param_2);

        } // namespace Campaign
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
