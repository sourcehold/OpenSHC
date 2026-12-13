/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/GreatestLordTableSort.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        typedef enum GreatestLordTableSort {

            GLTS_BY_SCORE = -1, // 0x-0000001
            GLTS_BY_ARMY_SIZE = 0, // 0x00000000
            GLTS_BY_GOLD = 1 // 0x00000001

        } GreatestLordTableSort;

        static_assert_cpp98_obj(sizeof(GreatestLordTableSort) == 4, GreatestLordTableSort);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
