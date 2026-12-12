/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Enums/ScenarioTextIndex.hpp'
*/

#pragma once

namespace OpenSHC {
namespace UI {
    namespace Enums {
        // Index of a text in TEXT_SCENARIO. The scenario editor's buttons pass the index of their label as their
        // callback parameter, so the same values are the button IDs of its action handlers.
        typedef enum ScenarioTextIndex {

            STI_RAT = 9, // 0x00000009
            STI_SNAKE = 10, // 0x0000000A
            STI_PIG = 11, // 0x0000000B
            STI_WOLF = 12, // 0x0000000C
            STI_EVENTS = 23, // 0x00000017
            STI_CANCEL = 36, // 0x00000024
            STI_OK = 37, // 0x00000025
            STI_INVASION = 46, // 0x0000002E
            STI_OTHER = 87, // 0x00000057
            STI_TRAVELING_FAIR = 133, // 0x00000085
            STI_PLAGUE = 139, // 0x0000008B
            STI_TREE_FUNGUS = 143, // 0x0000008F
            STI_RABBIT_EXPLOSION = 144, // 0x00000090
            STI_LION_ATTACK = 145, // 0x00000091
            STI_BANDITS = 146, // 0x00000092
            STI_ARCHERS = 148, // 0x00000094
            STI_MARRIAGE = 149, // 0x00000095
            STI_JESTER = 150, // 0x00000096
            STI_FIRE = 179, // 0x000000B3
            STI_INVADE_NOW = 212, // 0x000000D4
            STI_CRUSADER = 221, // 0x000000DD
            STI_ARABIAN = 222 // 0x000000DE

        } ScenarioTextIndex;

        static_assert_cpp98_obj(sizeof(ScenarioTextIndex) == 4, ScenarioTextIndex);
    } // namespace Enums
} // namespace UI
} // namespace OpenSHC
