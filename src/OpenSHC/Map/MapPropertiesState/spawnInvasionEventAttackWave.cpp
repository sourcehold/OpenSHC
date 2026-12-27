#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/Map/MapPropertiesStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeInt.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace Map {

    using Map::Units::UnitType;
    using Map::Units::UnitTypeInt;

    /*
      WARNING (jumptable): Heritage AFTER dead removal. Revisit: 0x01667ebc
     */
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C1560
    // FUNCTION: STRONGHOLDCRUSADER 0x004C13F0
    void MapPropertiesState::spawnInvasionEventAttackWave()
    {
        int tribe = 0;
        int edge = 0;
        DAT_TroopValueState.attackInfo.inv_count++;
        if (DAT_TroopValueState.attackInfo.inv_count >= 50) {
            DAT_TroopValueState.attackInfo.inv_count = 1;
        }
        DAT_TroopValueState.initializeAttackWaveSlot(DAT_TroopValueState.attackInfo.inv_count, 0);
        DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count]
            = (char)this->invasionEventContent.crusaderArabian + 2;
        // 25 sliders over 24 counts: the last one reads invasionPoint, as in the original
        for (int slider = 0; slider < 25; slider++) {
            int count = this->invasionEventContent.unitCountsPerUnitType[slider];
            if (!count) {
                continue;
            }
            int troopType = 0;
            UnitTypeInt unitType = 0;
            int divisor = 0;
            switch (slider) {
            case 0:
                troopType = 3;
                unitType = Map::Units::UT_E_ARCHER;
                divisor = IVGS_DEFAULT;
                break;
            case 1:
                troopType = 7;
                unitType = Map::Units::UT_E_XBOW;
                divisor = IVGS_DEFAULT;
                break;
            case 2:
                troopType = 5;
                unitType = Map::Units::UT_E_SPEAR;
                divisor = IVGS_DEFAULT;
                break;
            case 3:
                troopType = 6;
                unitType = Map::Units::UT_E_PIKE;
                divisor = IVGS_DEFAULT;
                break;
            case 4:
                troopType = 9;
                unitType = Map::Units::UT_E_MACE;
                divisor = IVGS_DEFAULT;
                break;
            case 5:
                troopType = 8;
                unitType = Map::Units::UT_E_SWORD;
                divisor = IVGS_DEFAULT;
                break;
            case 6:
                troopType = 10;
                unitType = Map::Units::UT_E_KNIGHT;
                divisor = IVGS_DEFAULT;
                break;
            case 7:
                troopType = 4;
                unitType = Map::Units::UT_E_LADDER;
                divisor = IVGS_DEFAULT;
                break;
            case 8:
                troopType = 11;
                unitType = Map::Units::UT_E_ENGINEER;
                divisor = IVGS_DEFAULT;
                break;
            case 9:
                troopType = 22;
                unitType = Map::Units::UT_S_CATAPULT;
                divisor = IVGS_DEFAULT;
                break;
            case 10:
                troopType = 23;
                unitType = Map::Units::UT_S_TREBUCHET;
                divisor = IVGS_DEFAULT;
                break;
            case 11:
                troopType = 19;
                unitType = Map::Units::UT_S_BATTERINGRAM;
                divisor = IVGS_DEFAULT;
                break;
            case 12:
                troopType = 20;
                unitType = Map::Units::UT_S_TOWER;
                divisor = IVGS_DEFAULT;
                break;
            case 13:
                troopType = 21;
                unitType = Map::Units::UT_S_SHIELD;
                divisor = IVGS_DEFAULT;
                break;
            case 14:
                troopType = 12;
                unitType = Map::Units::UT_E_MONK;
                divisor = IVGS_DEFAULT;
                break;
            case 15:
                troopType = 2;
                unitType = Map::Units::UT_TUNNELER;
                divisor = IVGS_DEFAULT;
                break;
            case 16:
                troopType = 25;
                unitType = Map::Units::UT_A_ARCHER;
                divisor = IVGS_DEFAULT;
                break;
            case 17:
                troopType = 26;
                unitType = Map::Units::UT_A_SLAVE;
                divisor = IVGS_DEFAULT;
                break;
            case 18:
                troopType = 27;
                unitType = Map::Units::UT_A_SLINGER;
                divisor = IVGS_DEFAULT;
                break;
            case 19:
                troopType = 28;
                unitType = Map::Units::UT_A_ASSASSIN;
                divisor = IVGS_DEFAULT;
                break;
            case 20:
                troopType = 29;
                unitType = Map::Units::UT_A_HARCHER;
                divisor = IVGS_DEFAULT;
                break;
            case 21:
                troopType = 30;
                unitType = Map::Units::UT_A_SWORDSMAN;
                divisor = IVGS_DEFAULT;
                break;
            case 22:
                troopType = 31;
                unitType = Map::Units::UT_A_FIRETHROWER;
                divisor = IVGS_DEFAULT;
                break;
            case 23:
                troopType = 24;
                unitType = Map::Units::UT_S_FBALLISTA;
                divisor = IVGS_DEFAULT;
                break;
            }
            int remaining = count;
            // siege engines are only counted
            if (troopType == 22) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][0]
                    += count;
            } else if (troopType == 23) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][1]
                    += count;
            } else if (troopType == 19) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][2]
                    += count;
            } else if (troopType == 20) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][3]
                    += count;
            } else if (troopType == 21) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][4]
                    += count;
            } else if (troopType == 24) {
                DAT_TroopValueState.attackInfo.attackWaveSiegeEngineCounts[DAT_TroopValueState.attackInfo.inv_count][8]
                    += count;
            } else {
                // split the troops into groups, one per map edge signpost in turn
                int perTribe = remaining / (remaining / divisor + 1);
                while (remaining > 0) {
                    if (perTribe > remaining) {
                        perTribe = remaining;
                    }
                    int const signpost
                        = DAT_TroopValueState.attackInfo.attackWaveSignposts[DAT_TroopValueState.attackInfo.inv_count];
                    DAT_TribesState.spawnUnitsIntoNewTribe(tribe, troopType,
                        DAT_GameState.mapAndTime.signpostsMapEdge[signpost][edge].x,
                        DAT_GameState.mapAndTime.signpostsMapEdge[signpost][edge].y,
                        this->invasionEventContent.crusaderArabian + 2, (UnitType)unitType, (UnitType)0, perTribe, 0);
                    tribe++;
                    edge++;
                    remaining -= perTribe;
                    if (edge >= DAT_GameState.mapAndTime.signpostsMapEdgeDataCounter) {
                        edge = 0;
                    }
                }
            }
        }
        switch (this->invasionEventContent.crusaderArabian) {
        case 0:
            DAT_VideoBikQueue.playEventVideoBik("", "sultan_nervous.bik", "infidel_attack.wav");
            break;
        case 1:
            DAT_VideoBikQueue.playEventVideoBik("", "good_soldier_nervous.bik", "arabian_attack.wav");
            break;
        }
        this->eventsCount = 0;
    }
}
}
