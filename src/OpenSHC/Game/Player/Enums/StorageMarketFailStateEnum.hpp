/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Player/Enums/StorageMarketFailStateEnum.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Player {
        namespace Enums {
            typedef enum StorageMarketFailStateEnum {

                SMFS_NONE = 0, // 0x00000000
                SMFS_NOT_ENOUGH_GOLD = 1, // 0x00000001
                SMFS_NOT_ENOUGH_GOODS = 2, // 0x00000002
                SMFS_NO_STORAGE_BUILDING = 3, // 0x00000003
                SMFS_NO_STORAGE_SPACE = 4, // 0x00000004
                SMFS_NO_GRANARY = 5, // 0x00000005
                SMFS_NO_STOCKPILE = 6, // 0x00000006
                SMFS_NO_ARMORY = 7, // 0x00000007
                SMFS_NO_SPACE_IN_GRANARY = 8, // 0x00000008
                SMFS_NO_SPACE_IN_STOCKPILE = 9, // 0x00000009
                SMFS_NO_SPACE_IN_ARMORY = 10 // 0x0000000A

            } StorageMarketFailStateEnum;

            static_assert_cpp98_obj(sizeof(StorageMarketFailStateEnum) == 4, StorageMarketFailStateEnum);
        } // namespace Enums
    } // namespace Player
} // namespace Game
} // namespace OpenSHC
