/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_MerchantHorse.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_MerchantHorse {

                USMH_FOLLOWING_MERCHANT = 0, // 0x00000000
                USMH_GOING_TO_MARKETPLACE = 1, // 0x00000001
                USMH_WAITING_AT_MARKETPLACE = 2, // 0x00000002
                USMH_GOING_HOME = 3 // 0x00000003

            } UnitState_MerchantHorse;

            static_assert_cpp98_obj(sizeof(UnitState_MerchantHorse) == 4, UnitState_MerchantHorse);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
