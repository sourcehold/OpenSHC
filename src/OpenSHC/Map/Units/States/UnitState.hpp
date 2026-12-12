/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Units/States/UnitState.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace States {
            typedef enum UnitState {

                US_DETERMINE_NEXT_STATEUnk = 0, // 0x00000000
                US_IDLEUnk = 1, // 0x00000001
                US_STATE_2Unk = 2, // 0x00000002
                US_STATE_3Unk = 3, // 0x00000003
                US_RELOAD_WEAPONUnk = 4, // 0x00000004
                US_AIM_WEAPONUnk = 5, // 0x00000005
                US_FIRE_WEAPONUnk = 6, // 0x00000006
                US_LOOK_AROUNDUnk = 7, // 0x00000007
                US_STAND_UPUnk = 8, // 0x00000008
                US_STATE_9Unk = 9, // 0x00000009
                US_UNKNOWN_10 = 10, // 0x0000000A
                US_SIT_DOWNUnk = 11, // 0x0000000B
                US_STATE_12Unk = 12, // 0x0000000C
                US_UNKNOWN_13 = 13, // 0x0000000D
                US_UNKNOWN_14 = 14, // 0x0000000E
                US_UNKNOWN_15 = 15, // 0x0000000F
                US_UNKNOWN_16 = 16, // 0x00000010
                US_MOVE_TO_DESTINATION = 101, // 0x00000065
                US_UNKNOWN_103 = 103, // 0x00000067
                US_CLIMBING_LADDER = 104, // 0x00000068
                US_RALLYING = 105, // 0x00000069
                US_MELEE_ATTACK = 106, // 0x0000006A
                US_MELEE_ATTACK_WALL = 107, // 0x0000006B
                US_UNKNOWN_108 = 108, // 0x0000006C
                US_JESTER_ROAM_TO = 109, // 0x0000006D
                US_DISAPPEAR = 110, // 0x0000006E
                US_DEATH_01 = 111, // 0x0000006F
                US_DEATH_02 = 112, // 0x00000070
                US_DEATH_03 = 113, // 0x00000071
                US_STONE_DEATH_01 = 114, // 0x00000072
                US_STONE_DEATH_02 = 115, // 0x00000073
                US_STONE_DEATH_03 = 116, // 0x00000074
                US_UNKNOWN_117 = 117, // 0x00000075
                US_UNKNOWN_120 = 120, // 0x00000078
                US_UNKNOWN_121 = 121, // 0x00000079
                US_APPEAR = 122, // 0x0000007A
                US_UNKNOWN_123 = 123, // 0x0000007B
                US_DIG_MOAT = 124, // 0x0000007C
                US_DIG = 125, // 0x0000007D
                US_ASSASSIN_THROWING_HOOK = 126, // 0x0000007E
                US_ASSASSIN_CLIMBING_UP = 127, // 0x0000007F
                US_ASSASSIN_START_CLIMBING_DOWN = 128, // 0x00000080
                US_ASSASSIN_CLIMBING_DOWN = 129, // 0x00000081
                US_UNKNOWN_202 = 202, // 0x000000CA
                US_UNKNOWN_203 = 203, // 0x000000CB
                US_UNKNOWN_204 = 204, // 0x000000CC
                US_UNKNOWN_205 = 205, // 0x000000CD
                US_UNKNOWN_206 = 206, // 0x000000CE
                US_UNKNOWN_207 = 207, // 0x000000CF
                US_UNKNOWN_208 = 208, // 0x000000D0
                US_UNKNOWN_209 = 209, // 0x000000D1
                UnitStateInt__US_APPLEFARMER_PLUCK_APPLES = 2, // 0x00000002
                UnitStateInt__US_Appear = 122, // 0x0000007A
                UnitStateInt__US_Dig = 125 // 0x0000007D

            } UnitState;

            static_assert_cpp98_obj(sizeof(UnitState) == 4, UnitState);
        } // namespace States
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
