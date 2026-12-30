/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/Tribes.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace Tribes {

            void __cdecl UpgradeMapTribesStateVersionTo_142();

            void __cdecl UpgradeMapTribesStateTrimHerdSizes();

#ifdef OPENSHC_EXTREME
            void __cdecl UpgradeMapTribesStateVersionTo_171();
#endif

            void __cdecl UpgradeMapTribesStateRefreshHasUnitsFlags();

        } // namespace Tribes
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
