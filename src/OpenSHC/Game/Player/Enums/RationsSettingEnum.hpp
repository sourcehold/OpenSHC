/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Player/Enums/RationsSettingEnum.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Player {
        namespace Enums {
            typedef enum RationsSettingEnum {

                RSE_NO_RATIONS = 0, // 0x00000000
                RSE_SMALL_RATIONS = 1, // 0x00000001
                RSE_NORMAL_RATIONS = 2, // 0x00000002
                RSE_EXTRA_RATIONS = 3, // 0x00000003
                RSE_DOUBLE_RATIONS = 4 // 0x00000004

            } RationsSettingEnum;

            static_assert_cpp98_obj(sizeof(RationsSettingEnum) == 4, RationsSettingEnum);
        } // namespace Enums
    } // namespace Player
} // namespace Game
} // namespace OpenSHC
