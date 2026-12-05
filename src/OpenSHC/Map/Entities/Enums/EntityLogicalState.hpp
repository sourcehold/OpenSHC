/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Entities {
        namespace Enums {
            typedef enum EntityLogicalState {

                ELS_UNUSED = 0, // 0x00000000
                ELS_SPAWNED = 1, // 0x00000001
                ELS_ACTIVE = 2, // 0x00000002
                ELS_REMOVE = 3, // 0x00000003
                ELS_PROJECTILE_SPAWNED = 4, // 0x00000004
                ELS_SPAWNED_NO_MOVE = 5, // 0x00000005
                ELS_ACTIVE_NO_MOVE = 6, // 0x00000006
                ELS_FADING_OUT = 7, // 0x00000007
                ELS_FADING_OUT_UPDATING = 8 // 0x00000008

            } EntityLogicalState;

            static_assert_cpp98_obj(sizeof(EntityLogicalState) == 4, EntityLogicalState);
        } // namespace Enums
    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
