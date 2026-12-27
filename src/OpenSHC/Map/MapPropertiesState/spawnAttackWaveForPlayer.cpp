#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/MapPropertiesStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Units::UnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BC330
    // FUNCTION: STRONGHOLDCRUSADER 0x004BC1C0
    void MapPropertiesState::spawnAttackWaveForPlayer(
        int playerID, int unitType1, int unitCount1, int unitType2, int unitCount2, undefined4 spawnParameterUnk)
    {
        int const signpostCount = DAT_GameState.mapAndTime.signpostsMapEdgeDataCounter;
        int signpostIndex = 0;
        DAT_TroopValueState.attackInfo.inv_count += 1;
        if (DAT_TroopValueState.attackInfo.inv_count >= 50) {
            DAT_TroopValueState.attackInfo.inv_count = 1;
        }
        DAT_TroopValueState.initializeAttackWaveSlot(DAT_TroopValueState.attackInfo.inv_count, 0);
        DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count]
            = (byte)playerID;
        // fixme: an unknown unit type leaves these uninitialized (the original happens to hold the player ID)
        int tribeType;
        int unitType;
        int groupSizeDivisor;
        for (int group = 0; group < 2; ++group) {
            int requestedUnitType;
            int unitCount;
            if (group == 0) {
                requestedUnitType = unitType1;
                unitCount = unitCount1;
            } else {
                if (unitType2 <= 0) {
                    return;
                }
                requestedUnitType = unitType2;
                unitCount = unitCount2;
            }
            switch (requestedUnitType) {
            case 22:
                tribeType = 3;
                unitType = 22;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 23:
                tribeType = 7;
                unitType = 23;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 24:
                tribeType = 5;
                unitType = 24;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 25:
                tribeType = 6;
                unitType = 25;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 26:
                tribeType = 9;
                unitType = 26;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 27:
                tribeType = 8;
                unitType = 27;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 28:
                tribeType = 10;
                unitType = 28;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 29:
                tribeType = 4;
                unitType = 29;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 30:
                tribeType = 11;
                unitType = 30;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 39:
                tribeType = 22;
                unitType = 39;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 40:
                tribeType = 23;
                unitType = 40;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 59:
                tribeType = 19;
                unitType = 59;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 58:
                tribeType = 20;
                unitType = 58;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 60:
                tribeType = 21;
                unitType = 60;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 37:
                tribeType = 12;
                unitType = 37;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 5:
                tribeType = 2;
                unitType = 5;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 70:
                tribeType = 25;
                unitType = 70;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 71:
                tribeType = 26;
                unitType = 71;
                groupSizeDivisor = IVGS_SLAVE;
                break;
            case 72:
                tribeType = 27;
                unitType = 72;
                groupSizeDivisor = IVGS_SLINGER;
                break;
            case 73:
                tribeType = 28;
                unitType = 73;
                groupSizeDivisor = IVGS_ASSASSIN;
                break;
            case 74:
                tribeType = 29;
                unitType = 74;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            case 75:
                tribeType = 30;
                unitType = 75;
                groupSizeDivisor = IVGS_ARABIAN_SWORDSMAN;
                break;
            case 76:
                tribeType = 31;
                unitType = 76;
                groupSizeDivisor = IVGS_FIRETHROWER;
                break;
            case 77:
                tribeType = 24;
                unitType = 77;
                groupSizeDivisor = IVGS_DEFAULT;
                break;
            }
            int difficultyPercent = IVDP_NORMAL;
            switch (DAT_GameState.mapAndTime.difficulty) {
            case 0:
                difficultyPercent = IVDP_EASY;
                break;
            case 2:
                difficultyPercent = IVDP_HARD;
                break;
            case 3:
                difficultyPercent = IVDP_VERY_HARD;
                break;
            }
            int remaining = difficultyPercent * unitCount / 100;
            if (tribeType == 22) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][0]
                    += remaining;
            } else if (tribeType == 23) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][1]
                    += remaining;
            } else if (tribeType == 19) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][2]
                    += remaining;
            } else if (tribeType == 20) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][3]
                    += remaining;
            } else if (tribeType == 21) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][4]
                    += remaining;
            } else if (tribeType == 24) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][8]
                    += remaining;
            } else {
                int groupSize = remaining / (remaining / groupSizeDivisor + 1);
                // a while loop: as a for loop with the subtraction as its step, the sub moves after the signpost update
                while (remaining > 0) {
                    if (groupSize > remaining) {
                        groupSize = remaining;
                    }
                    DAT_TribesState.spawnUnitsForAITribe((AI::Tribes::AITribeType)tribeType,
                        DAT_GameState.mapAndTime
                            .signpostsMapEdge[DAT_TroopValueState.attackInfo
                                    .attackWaveSignposts[DAT_TroopValueState.attackInfo.inv_count]][signpostIndex]
                            .x,
                        DAT_GameState.mapAndTime
                            .signpostsMapEdge[DAT_TroopValueState.attackInfo
                                    .attackWaveSignposts[DAT_TroopValueState.attackInfo.inv_count]][signpostIndex]
                            .y,
                        playerID, (UnitType)unitType, groupSize, spawnParameterUnk);
                    remaining -= groupSize;
                    signpostIndex += 1;
                    if (signpostIndex >= signpostCount) {
                        signpostIndex = 0;
                    }
                }
            }
        }
    }

}
}
