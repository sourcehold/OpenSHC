/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Resources/FoodTypeEnum.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Resources {
        typedef enum FoodTypeEnum {

            FTE_BREAD = 0, // 0x00000000
            FTE_CHEESE = 1, // 0x00000001
            FTE_MEAT = 2, // 0x00000002
            FTE_APPLE = 3 // 0x00000003

        } FoodTypeEnum;

        static_assert_cpp98_obj(sizeof(FoodTypeEnum) == 4, FoodTypeEnum);
    } // namespace Resources
} // namespace Game
} // namespace OpenSHC
