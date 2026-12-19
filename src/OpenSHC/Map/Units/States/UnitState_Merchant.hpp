/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState_Merchant.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState_Merchant {

                USMR_GOING_TO_MARKETPLACE = 1, // 0x00000001
                USMR_TRADING_AT_MARKETPLACE = 2, // 0x00000002
                USMR_GOING_HOME = 3 // 0x00000003

            } UnitState_Merchant;

            static_assert_cpp98_obj(sizeof(UnitState_Merchant) == 4, UnitState_Merchant);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
