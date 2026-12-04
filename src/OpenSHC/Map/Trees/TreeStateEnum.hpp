/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Trees/TreeStateEnum.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Trees {
        typedef enum TreeStateEnum {

            TS_UNUSED = 0, // 0x00000000
            TS_SPAWNED = 1, // 0x00000001
            TS_ALIVE = 2, // 0x00000002
            TS_TO_BE_REMOVED = 3, // 0x00000003
            TS_STATIC = 4 // 0x00000004

        } TreeStateEnum;

        static_assert_cpp98_obj(sizeof(TreeStateEnum) == 4, TreeStateEnum);
    } // namespace Trees
} // namespace Map
} // namespace OpenSHC
