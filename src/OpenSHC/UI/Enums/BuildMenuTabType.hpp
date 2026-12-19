/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/BuildMenuTabType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        typedef enum BuildMenuTabType {

            BMTT_CASTLE = 10, // 0x0000000A
            BMTT_CASTLE_TOWERS = 11, // 0x0000000B
            BMTT_CASTLE_DEFENSES = 12, // 0x0000000C
            BMTT_CASTLE_KEEPS = 13, // 0x0000000D
            BMTT_CASTLE_MILITARY = 14, // 0x0000000E
            BMTT_TOWN_GOOD_THINGS = 15, // 0x0000000F
            BMTT_CASTLE_DEFENSES_GATE_SMALL = 18, // 0x00000012
            BMTT_CASTLE_DEFENSES_GATE_BIG = 19, // 0x00000013
            BMTT_INDUSTRY = 20, // 0x00000014
            BMTT_FOOD = 25, // 0x00000019
            BMTT_EUROP_SOLDIERS = 26, // 0x0000001A
            BMTT_RUINS = 27, // 0x0000001B
            BMTT_WEAPONS = 28, // 0x0000001C
            BMTT_ARAB_SOLDIERS = 29, // 0x0000001D
            BMTT_TOWN = 30, // 0x0000001E
            BMTT_TOWN_BAD_THINGS = 33, // 0x00000021
            BMTT_FARMS = 40, // 0x00000028
            BMTT_GRANARY_PLACEMENT = 49, // 0x00000031
            BMTT_MENU_HIDDEN = 60, // 0x0000003C
            BMTT_SOLDIERS = 61, // 0x0000003D
            BMTT_SOLDIERS_MENU_HIDDEN = 62, // 0x0000003E
            BMTT_CITIZEN_SELECTED = 70 // 0x00000046

        } BuildMenuTabType;

        static_assert_cpp98_obj(sizeof(BuildMenuTabType) == 4, BuildMenuTabType);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
