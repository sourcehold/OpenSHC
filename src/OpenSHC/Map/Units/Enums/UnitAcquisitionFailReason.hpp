/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/Enums/UnitAcquisitionFailReason.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace Enums {
            typedef enum UnitAcquisitionFailReason {

                UAFR_NONE = 0, // 0x00000000
                UAFR_NOT_ENOUGH_GOLD = 1, // 0x00000001
                UAFR_MISSING_RESOURCE = 2, // 0x00000002
                UAFR_NO_PEASANT_AVAILABLE = 3, // 0x00000003
                UAFR_NO_HORSE_AVAILABLE = 4 // 0x00000004

            } UnitAcquisitionFailReason;

            static_assert_cpp98_obj(sizeof(UnitAcquisitionFailReason) == 4, UnitAcquisitionFailReason);
        } // namespace Enums
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
