/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Player/AttackedByPlayerStatistics.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace Player {

#pragma pack(push, 1)
        // SIZE: 0x00000020
        typedef struct AttackedByPlayerStatistics {

            int attacks; // 0x00000000 length: 4
            int buildingsDestroyed; // 0x00000004 length: 4
            int unitsLost; // 0x00000008 length: 4
            int troopEncounters; // 0x0000000C length: 4
            int field_0x10; // 0x00000010 length: 4
            int field_0x14; // 0x00000014 length: 4
            int field_0x18; // 0x00000018 length: 4
            int field_0x1c; // 0x0000001C length: 4

        } AttackedByPlayerStatistics;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(AttackedByPlayerStatistics) == 32, AttackedByPlayerStatistics);
    } // namespace Player
} // namespace Game
} // namespace OpenSHC
