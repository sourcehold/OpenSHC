/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/MenuItems/Unknown60.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace Unknown60 {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            void __cdecl MenuItemActionHandler_Unknown60_Buttons(int button);

            void __cdecl MenuItemRenderFunction_Unknown60_Buttons(int button);

            // always FALSE: the notice stays until the player quits
            BOOLEnum __cdecl isUnknown60Done();


        } // namespace Unknown60
    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
