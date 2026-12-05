#include "../../Map.func.hpp"
#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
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
    // FUNCTION: STRONGHOLDCRUSADER 0x004C13F0
    void MapPropertiesState::spawnInvasionEventAttackWave()
    {
        DAT_TroopValueState::instance.attackInfo.inv_count = DAT_TroopValueState::instance.attackInfo.inv_count + 1;
        int tribe = 0;
        int edge = 0;
        if (DAT_TroopValueState::instance.attackInfo.inv_count >= 50) {
            DAT_TroopValueState::instance.attackInfo.inv_count = 1;
        }
        MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::initializeAttackWaveSlot, DAT_TroopValueState::ptr)(
            DAT_TroopValueState::instance.attackInfo.inv_count, 0);
        DAT_TroopValueState::instance.attackInfo
            .attackWavePlayerIDArray[DAT_TroopValueState::instance.attackInfo.inv_count]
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
                divisor = 10;
                break;
            case 1:
                troopType = 7;
                unitType = Map::Units::UT_E_XBOW;
                divisor = 10;
                break;
            case 2:
                troopType = 5;
                unitType = Map::Units::UT_E_SPEAR;
                divisor = 10;
                break;
            case 3:
                troopType = 6;
                unitType = Map::Units::UT_E_PIKE;
                divisor = 10;
                break;
            case 4:
                troopType = 9;
                unitType = Map::Units::UT_E_MACE;
                divisor = 10;
                break;
            case 5:
                troopType = 8;
                unitType = Map::Units::UT_E_SWORD;
                divisor = 10;
                break;
            case 6:
                troopType = 10;
                unitType = Map::Units::UT_E_KNIGHT;
                divisor = 10;
                break;
            case 7:
                troopType = 4;
                unitType = Map::Units::UT_E_LADDER;
                divisor = 10;
                break;
            case 8:
                troopType = 0xb;
                unitType = Map::Units::UT_E_ENGINEER;
                divisor = 10;
                break;
            case 9:
                troopType = 0x16;
                unitType = Map::Units::UT_S_CATAPULT;
                divisor = 10;
                break;
            case 10:
                troopType = 0x17;
                unitType = Map::Units::UT_S_TREBUCHET;
                divisor = 10;
                break;
            case 0xb:
                troopType = 0x13;
                unitType = Map::Units::UT_S_BATTERINGRAM;
                divisor = 10;
                break;
            case 0xc:
                troopType = 0x14;
                unitType = Map::Units::UT_S_TOWER;
                divisor = 10;
                break;
            case 0xd:
                troopType = 0x15;
                unitType = Map::Units::UT_S_SHIELD;
                divisor = 10;
                break;
            case 0xe:
                troopType = 0xc;
                unitType = Map::Units::UT_E_MONK;
                divisor = 10;
                break;
            case 0xf:
                troopType = 2;
                unitType = Map::Units::UT_TUNNELER;
                divisor = 10;
                break;
            case 0x10:
                troopType = 0x19;
                unitType = Map::Units::UT_A_ARCHER;
                divisor = 10;
                break;
            case 0x11:
                troopType = 0x1a;
                unitType = Map::Units::UT_A_SLAVE;
                divisor = 10;
                break;
            case 0x12:
                troopType = 0x1b;
                unitType = Map::Units::UT_A_SLINGER;
                divisor = 10;
                break;
            case 0x13:
                troopType = 0x1c;
                unitType = Map::Units::UT_A_ASSASSIN;
                divisor = 10;
                break;
            case 0x14:
                troopType = 0x1d;
                unitType = Map::Units::UT_A_HARCHER;
                divisor = 10;
                break;
            case 0x15:
                troopType = 0x1e;
                unitType = Map::Units::UT_A_SWORDSMAN;
                divisor = 10;
                break;
            case 0x16:
                troopType = 0x1f;
                unitType = Map::Units::UT_A_FIRETHROWER;
                divisor = 10;
                break;
            case 0x17:
                troopType = 0x18;
                unitType = Map::Units::UT_S_FBALLISTA;
                divisor = 10;
                break;
            }
            // siege engines are only counted
            switch (troopType) {
            case 0x16:
                DAT_TroopValueState::instance.attackInfo
                    .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count][0] += count;
                break;
            case 0x17:
                DAT_TroopValueState::instance.attackInfo
                    .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count][1] += count;
                break;
            case 0x13:
                DAT_TroopValueState::instance.attackInfo
                    .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count][2] += count;
                break;
            case 0x14:
                DAT_TroopValueState::instance.attackInfo
                    .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count][3] += count;
                break;
            case 0x15:
                DAT_TroopValueState::instance.attackInfo
                    .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count][4] += count;
                break;
            case 0x18:
                DAT_TroopValueState::instance.attackInfo
                    .someSinglePlayerScore[DAT_TroopValueState::instance.attackInfo.inv_count][8] += count;
                break;
            default:
                // split the troops into groups of about a tenth, one per map edge signpost in turn
                int perTribe = count / (count / divisor + 1);
                while (count > 0) {
                    if (perTribe > count) {
                        perTribe = count;
                    }
                    int const signpost
                        = DAT_TroopValueState::instance.attackInfo
                              .unknownSignpostRelatedArray[DAT_TroopValueState::instance.attackInfo.inv_count];
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::spawnUnitsIntoNewTribe, DAT_TribesState::ptr)(tribe,
                        troopType, DAT_GameState::instance.mapAndTime.signpostsMapEdge[signpost][edge].x,
                        DAT_GameState::instance.mapAndTime.signpostsMapEdge[signpost][edge].y,
                        this->invasionEventContent.crusaderArabian + 2, (UnitType)unitType, (UnitType)0, perTribe, 0);
                    tribe = tribe + 1;
                    edge = edge + 1;
                    count = count - perTribe;
                    if (edge >= DAT_GameState::instance.mapAndTime.signpostsMapEdgeDataCounter) {
                        edge = 0;
                    }
                }
                break;
            }
        }
        switch (this->invasionEventContent.crusaderArabian) {
        case 0:
            MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                "", "sultan_nervous.bik", "infidel_attack.wav");
            break;
        case 1:
            MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                "", "good_soldier_nervous.bik", "arabian_attack.wav");
            break;
        }
        this->eventsCount = 0;
    }
}
}
