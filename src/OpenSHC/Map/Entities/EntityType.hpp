/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Map/Entities/EntityType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Entities {
        typedef enum EntityType {

            ET_NONE = 0, // 0x00000000
            ET_ARROW_AND_DEFAULT = 1, // 0x00000001
            ET_CATAPULT = 2, // 0x00000002
            ET_TREBUCHET = 3, // 0x00000003
            ET_MANGONEL = 4, // 0x00000004
            ET_FIRETHROW_SECONDARY = 5, // 0x00000005
            ET_ARROWS_SECONDARY = 6, // 0x00000006
            ET_CROSSBOWARROW = 7, // 0x00000007
            ET_BOILING_OIL = 8, // 0x00000008
            ET_FIRE = 9, // 0x00000009
            ET_FLAG_1 = 10, // 0x0000000A
            ET_FLAG_4 = 11, // 0x0000000B
            ET_FLAG_2 = 12, // 0x0000000C
            ET_FLAG_3 = 13, // 0x0000000D
            ET_BRAZIER = 14, // 0x0000000E
            ET_HEADS_ON_SPIKES = 15, // 0x0000000F
            ET_BALLISTA = 20, // 0x00000014
            ET_DUST_CLOUD = 21, // 0x00000015
            ET_COW_POISON_CLOUD = 22, // 0x00000016
            ET_COW_FLYING = 23, // 0x00000017
            ET_ARROW_UNTARGETED = 24, // 0x00000018
            ET_CROSSBOWARROW_UNTARGETED = 25, // 0x00000019
            ET_EXPLOSION = 26, // 0x0000001A
            ET_IMPACT_DEBRIS = 27, // 0x0000001B
            ET_CROW = 28, // 0x0000001C
            ET_SEAGULL = 29, // 0x0000001D
            ET_SMOKE_PUFF = 30, // 0x0000001E
            ET_SPLASH = 31, // 0x0000001F
            ET_FIRE_EMBER = 32, // 0x00000020
            ET_SLINGER = 33, // 0x00000021
            ET_FIRETHROWER = 34, // 0x00000022
            ET_SLINGER_UNTARGETED = 35, // 0x00000023
            ET_FIRETHROWER_UNTARGETED = 36, // 0x00000024
            ET_FIREBALLISTA = 37, // 0x00000025
            ET_GOLD_POPUP = 40, // 0x00000028
            ET_POPULARITY_POPUP = 41, // 0x00000029
            ET_TRADE_BUY_POPUP = 42, // 0x0000002A
            ET_TRADE_SELL_POPUP = 43, // 0x0000002B
            ET_FIRE_ARROW = 91, // 0x0000005B
            ET_FIRE_ARROW_UNTARGETED = 92, // 0x0000005C
            ET_FIRE_ARROW_LIGHT_PITCH = 93, // 0x0000005D
            ET_FIRE_ARROW_LIGHT_PITCH_UNTARGETED = 94 // 0x0000005E

        } EntityType;

        static_assert_cpp98_obj(sizeof(EntityType) == 4, EntityType);
    } // namespace Entities
} // namespace Map
} // namespace OpenSHC
