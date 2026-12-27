#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    using namespace OpenSHC::Map::Units;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CFF20
    // FUNCTION: STRONGHOLDCRUSADER 0x004CFCD0
    void AICState::aiCommandSiegeEngineTribes(int playerID)
    {
        int shieldTargetTribeIDs[3];
        shieldTargetTribeIDs[0] = 0;
        shieldTargetTribeIDs[1] = 0;
        shieldTargetTribeIDs[2] = 0;
        int targetCount = 0;
        for (int i = 186; i < 189; i++) {
            int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[i];
            if (tribeID == 0)
                continue;
            if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[i])
                continue;
            shieldTargetTribeIDs[targetCount] = tribeID;
            targetCount++;
        }

        int shieldCount = 0;
        for (int unitID = 1; unitID < countof(DAT_UnitsState.units); unitID++) {
            if (DAT_UnitsState.units[unitID].logicalState == ULS_INVISIBLE)
                continue;
            if (DAT_UnitsState.units[unitID].unitType != UT_S_TOWER
                && DAT_UnitsState.units[unitID].unitType != UT_S_BATTERINGRAM
                && DAT_UnitsState.units[unitID].unitType != UT_S_SHIELD)
                continue;
            if (DAT_UnitsState.units[unitID].unknownSiegeTentRelated02 != 3)
                continue;
            if (DAT_UnitsState.units[unitID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_SIEGE_01)
                continue;

            if (DAT_UnitsState.units[unitID].unitType == UT_S_TOWER) {
                int tribeID = DAT_UnitsState.units[unitID].tribeID;
                if (tribeID == 0)
                    continue;
                if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide3 != 0)
                    DAT_TribesState.assignAttackTargetsForTribe(tribeID, STBT_0x414);
            } else if (DAT_UnitsState.units[unitID].unitType == UT_S_BATTERINGRAM) {
                int tribeID = DAT_UnitsState.units[unitID].tribeID;
                if (tribeID == 0)
                    continue;
                if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gate2 != 0)
                    DAT_TribesState.assignAttackTargetsForTribe(tribeID, STBT_0x3f6);
                else if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide3 != 0)
                    DAT_TribesState.assignAttackTargetsForTribe(tribeID, STBT_0x413);
            } else if (DAT_UnitsState.units[unitID].unitType == UT_S_SHIELD) {
                int tribeID = DAT_UnitsState.units[unitID].tribeID;
                if (tribeID == 0)
                    continue;
                if (shieldCount >= 3)
                    continue;

                int const targetTribeID = shieldTargetTribeIDs[shieldCount];
                DAT_TribesState.tribes[tribeID].supportTribeID = targetTribeID;
                DAT_TribesState.tribes[tribeID].supportTribeUID = DAT_TribesState.tribes[targetTribeID].uid;
                DAT_TribesState.tribes[targetTribeID].tribeID = tribeID;
                int const targetUnitID = DAT_TribesState.tribes[targetTribeID].selectionTargetUnitID;
                int const tile = DAT_UnitsState.units[targetUnitID].tile;
                shieldCount++;
                if (tile <= 0)
                    continue;

                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                DAT_TribesState.giveTribeMoveInstruction(tribeID, x, y, 0, 0, Instructions::UMSE_0);
                DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(
                    DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, x, y);
                DAT_TribesState.tribes[tribeID].orientation = DAT_DirectionAlgorithmState.orientation;
            }
        }
    }
}
}
