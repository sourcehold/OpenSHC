/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Enums/TutorialActionType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Enums {
        typedef enum TutorialActionType {

            TAT_SELECT_BUILDING = 1, // 0x00000001
            TAT_PLACE_BUILDING = 2, // 0x00000002
            TAT_CHANGE_RATIONS = 3, // 0x00000003
            TAT_CHANGE_TAXES = 4 // 0x00000004

        } TutorialActionType;

        static_assert_cpp98_obj(sizeof(TutorialActionType) == 4, TutorialActionType);
    } // namespace Enums
} // namespace Game
} // namespace OpenSHC
