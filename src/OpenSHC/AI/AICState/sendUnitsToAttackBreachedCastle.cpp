#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3490
    // FUNCTION: STRONGHOLDCRUSADER 0x004D30E0
    BOOLEnum AICState::sendUnitsToAttackBreachedCastle(int attackingPlayerIndex)
    {
        int vector = 0;
        if (DAT_GameState.playerDataArray[attackingPlayerIndex].aiType == OpenSHC::AI::AIT_NULL) {
            return TRUE;
        }

        BOOLEnum sentUnitsToAttackLord = FALSE;
        int const defendingLordID = DAT_UnitsState.getAliveLordForPlayer(
            DAT_GameState.playerDataArray[attackingPlayerIndex].attackedPlayerID);

        for (int i = 0; i < countof(DAT_SkirmishDefinedData.MaxBreachTribes); i++) {
            int const tribeType = DAT_SkirmishDefinedData.MaxBreachTribes[i].tribeType;
            int const tribeCount = DAT_SkirmishDefinedData.MaxBreachTribes[i].tribeCount;
            if (tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_07_01
                || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_04_01
                || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_03_01) {
                continue;
            }

            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[attackingPlayerIndex].aiTribeIDs[tribeType + j];
                if (tribeID == 0) {
                    continue;
                }
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[attackingPlayerIndex].aiTribeUIDs[j + tribeType]) {
                    continue;
                }

                int const targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
                DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_DEFENSIVE;

                if (sentUnitsToAttackLord || defendingLordID == 0
                    || tribeType == OpenSHC::AI::Tribes::AITI_BREACH_08_01) {
                    if (this->assignBuildingAttackTargetToTribe(tribeID, tribeType) != 0) {
                        continue;
                    }

                    if (tribeType == OpenSHC::AI::Tribes::AITI_BREACH_08_01) {
                        vector += 4;
                    }
                    DAT_TribesState.tribes[tribeID].tribeBehaviorType = OpenSHC::Map::Units::STBT_8;
                    DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;

                    int attackedPlayerID = DAT_GameState.playerDataArray[attackingPlayerIndex].attackedPlayerID;
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[targetUnitID].x,
                        DAT_UnitsState.units[targetUnitID].y,
                        DAT_GameState.mapAndTime.attackVectors[attackedPlayerID][vector].x,
                        DAT_GameState.mapAndTime.attackVectors[attackedPlayerID][vector].y);

                    if (DAT_DirectionAlgorithmState.distanceHigh > AARD_ATTACK_VECTOR_REACHED) {
                        attackedPlayerID = DAT_GameState.playerDataArray[attackingPlayerIndex].attackedPlayerID;
                        DAT_TribesState.giveTribeMoveInstruction(tribeID,
                            DAT_GameState.mapAndTime.attackVectors[attackedPlayerID][vector].x,
                            DAT_GameState.mapAndTime.attackVectors[attackedPlayerID][vector].y, 0, 0,
                            OpenSHC::Map::Units::Instructions::UMSE_0);
                    }
                    vector += 1;
                } else {
                    // Send units to attack lord
                    int const lordY = DAT_UnitsState.units[defendingLordID].y;
                    int const lordX = DAT_UnitsState.units[defendingLordID].x;
                    if (DAT_TribesState.giveTribeMoveInstruction(
                            tribeID, lordX, lordY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0)
                        == 0) {
                        return FALSE;
                    }
                    sentUnitsToAttackLord = TRUE;
                }
            }
        }

        return TRUE;
    }

}
}
