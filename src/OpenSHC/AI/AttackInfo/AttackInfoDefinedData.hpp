/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/AI/AttackInfo/AttackInfoDefinedData.hpp'
*/

#pragma once

#include "OpenSHC/AI/Tribes/AITribeTypeInt.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

namespace OpenSHC {
namespace AI {
    namespace AttackInfo {

        using OpenSHC::AI::Tribes::AITribeTypeInt;
        using OpenSHC::Map::MappersEnum;

#pragma pack(push, 1)
        // SIZE: 0x000009EC
        typedef struct AttackInfoDefinedData {

            int AICasDisThreshold[10]; // 0x00000000 length: 40
            int AIAttackWaveAdvanceDelay[10]; // 0x00000028 length: 40
            int AttackWaveDurationPerAttacker[10]; // 0x00000050 length: 40
            int AIAttackWaveTargetDelay[10]; // 0x00000078 length: 40
            int AIReservedTroopBudget[10]; // 0x000000A0 length: 40
            MappersEnum siegeEngineTentTypes[9]; // 0x000000C8 length: 36
            short SiegeCrewPositionOffsets[16][2]; // 0x000000EC length: 64
            AITribeTypeInt tribeTypePriorityFor7[20]; // 0x0000012C length: 80
            AITribeTypeInt tribeTypePriorityDefault[20]; // 0x0000017C length: 80
            AITribeTypeInt tribeTypePriorityFor1023[20]; // 0x000001CC length: 80
            AITribeTypeInt tribeTypePriorityFor1010[20]; // 0x0000021C length: 80
            AITribeTypeInt tribeTypePriorityFor1014[20]; // 0x0000026C length: 80
            AITribeTypeInt tribeTypePriorityFor1043[20]; // 0x000002BC length: 80
            AITribeTypeInt tribeTypePriorityFor1044[20]; // 0x0000030C length: 80
            AITribeTypeInt tribeTypePriorityFor1012[20]; // 0x0000035C length: 80
            AITribeTypeInt tribeTypePriorityFor1040[20]; // 0x000003AC length: 80
            AITribeTypeInt tribeTypePriorityFor1045[20]; // 0x000003FC length: 80
            AITribeTypeInt tribeTypePriorityFor1011[20]; // 0x0000044C length: 80
            AITribeTypeInt tribeTypePriorityFor1015[20]; // 0x0000049C length: 80
            AITribeTypeInt tribeTypePriorityFor1018[20]; // 0x000004EC length: 80
            AITribeTypeInt tribeTypePriorityFor1013[20]; // 0x0000053C length: 80
            AITribeTypeInt tribeTypePriorityFor1019[20]; // 0x0000058C length: 80
            AITribeTypeInt tribeTypePriorityFor1025[20]; // 0x000005DC length: 80
            AITribeTypeInt tribeTypePriorityFor1021[20]; // 0x0000062C length: 80
            AITribeTypeInt tribeTypePriorityFor1046[20]; // 0x0000067C length: 80
            AITribeTypeInt tribeTypePriorityFor1016[20]; // 0x000006CC length: 80
            AITribeTypeInt tribeTypePriorityFor1050[20]; // 0x0000071C length: 80
            AITribeTypeInt tribeTypePriorityFor1017[20]; // 0x0000076C length: 80
            AITribeTypeInt tribeTypePriorityFor1020[20]; // 0x000007BC length: 80
            AITribeTypeInt tribeTypePriorityFor1049[20]; // 0x0000080C length: 80
            AITribeTypeInt tribeTypePriorityFor1048[20]; // 0x0000085C length: 80
            AITribeTypeInt tribeTypePriorityFor1042[20]; // 0x000008AC length: 80
            AITribeTypeInt tribeTypePriorityFor1054[20]; // 0x000008FC length: 80
            AITribeTypeInt tribeTypePriorityFor1041[20]; // 0x0000094C length: 80
            AITribeTypeInt tribeTypePriorityFor1047[20]; // 0x0000099C length: 80

        } AttackInfoDefinedData;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(AttackInfoDefinedData) == 2540, AttackInfoDefinedData);
    } // namespace AttackInfo
} // namespace AI
} // namespace OpenSHC
