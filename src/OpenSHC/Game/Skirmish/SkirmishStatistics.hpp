/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Skirmish/SkirmishStatistics.hpp'
*/

#pragma once

#include "OpenSHC/Game/Skirmish/SkirmishStatisticsTailUnion.hpp"

namespace OpenSHC {
namespace Game {
    namespace Skirmish {

        using OpenSHC::Game::Skirmish::SkirmishStatisticsTailUnion;

#pragma pack(push, 1)
        // SIZE: 0x00000778
        typedef struct SkirmishStatistics {

            char names[9][90]; // 0x00000000 length: 810
            byte active[9]; // 0x0000032A length: 9
            byte padding0; // 0x00000333 length: 1
            int finalGold[9]; // 0x00000334 length: 36
            short finalMaxPopulation[9]; // 0x00000358 length: 18
            char finalMaxGoodThings[9]; // 0x0000036A length: 9
            byte padding1; // 0x00000373 length: 1
            int finalTimeAlive[9]; // 0x00000374 length: 36
            int finalKillMatrix[9][9]; // 0x00000398 length: 324
            int finalBuildingsBurned[9]; // 0x000004DC length: 36
            int finalFoodProduced[9]; // 0x00000500 length: 36
            int finalIronProduced[9]; // 0x00000524 length: 36
            int finalStoneProduced[9]; // 0x00000548 length: 36
            int finalWoodProduced[9]; // 0x0000056C length: 36
            int finalPitchProduced[9]; // 0x00000590 length: 36
            char finalMaxBadThings[9]; // 0x000005B4 length: 9
            char finalKilledLords[9]; // 0x000005BD length: 9
            byte padding2[2]; // 0x000005C6 length: 2
            int finalWeaponsProduced[9]; // 0x000005C8 length: 36
            int finalBuidingsDestroyed[9]; // 0x000005EC length: 36
            int finalTroopsKilledWeighted[9]; // 0x00000610 length: 36
            int finalBuildingsDestroyedWeighted[9]; // 0x00000634 length: 36
            int finalTroopsProduced[9]; // 0x00000658 length: 36
            int finalGoodsRecieved[9]; // 0x0000067C length: 36
            int finalGoodsSent[9]; // 0x000006A0 length: 36
            short unknownShortArray1[9]; // 0x000006C4 length: 18
            short unknownShortArray2[9]; // 0x000006D6 length: 18
            int finalDateOfDeathInMonths[9]; // 0x000006E8 length: 36
            SkirmishStatisticsTailUnion tail; // 0x0000070C length: 108

        } SkirmishStatistics;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(SkirmishStatistics) == 1912, SkirmishStatistics);

#ifdef UNICODE
#pragma pack(push, 1)
        // the language versions keep the statistics of the running game with wide names, and these (narrow) for the
        // saved ones
        typedef struct SkirmishStatisticsWide {

            TCHAR names[9][90];
            byte active[9];
            byte padding0[3];
            int finalGold[9];
            short finalMaxPopulation[9];
            char finalMaxGoodThings[9];
            byte padding1;
            int finalTimeAlive[9];
            int finalKillMatrix[9][9];
            int finalBuildingsBurned[9];
            int finalFoodProduced[9];
            int finalIronProduced[9];
            int finalStoneProduced[9];
            int finalWoodProduced[9];
            int finalPitchProduced[9];
            char finalMaxBadThings[9];
            char finalKilledLords[9];
            byte padding2[2];
            int finalWeaponsProduced[9];
            int finalBuidingsDestroyed[9];
            int finalTroopsKilledWeighted[9];
            int finalBuildingsDestroyedWeighted[9];
            int finalTroopsProduced[9];
            int finalGoodsRecieved[9];
            int finalGoodsSent[9];
            short unknownShortArray1[9];
            short unknownShortArray2[9];
            int finalDateOfDeathInMonths[9];
            SkirmishStatisticsTailUnion tail;

        } SkirmishStatisticsWide;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(SkirmishStatisticsWide) == 2724, SkirmishStatisticsWide);
#endif
    } // namespace Skirmish
} // namespace Game
} // namespace OpenSHC
