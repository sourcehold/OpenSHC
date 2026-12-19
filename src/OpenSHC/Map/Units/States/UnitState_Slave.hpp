/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Slave.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Slave {

                USSV_IDLING_RELAXED = 1, // 0x00000001
                USSV_IDLING_ALERT = 2, // 0x00000002
                USSV_DIGGING_MOAT_LEGACY = 4, // 0x00000004
                USSV_FILLING_MOAT_LEGACY = 5 // 0x00000005

            } UnitState_Slave;

            static_assert_cpp98_obj(sizeof(UnitState_Slave) == 4, UnitState_Slave);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
