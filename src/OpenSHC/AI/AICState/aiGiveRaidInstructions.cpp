#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004D2A70
    void AICState::aiGiveRaidInstructions(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL)
            return;
        // declared here: the original keeps this zero in a register for the aiType test and the resets below
        int i = 0;
        int aicIndex = aiType - 1;

        DAT_GameState.playerDataArray[playerID].raidRetargetDelayCounter++;
        if (DAT_GameState.playerDataArray[playerID].raidRetargetDelayCounter >= this->aics[aicIndex].RaidRetargetDelay)
            DAT_GameState.playerDataArray[playerID].raidRetargetDelayCounter = 0;

        if (DAT_GameState.playerDataArray[playerID].totalRaidingTroopsUnk == 0)
            DAT_GameState.playerDataArray[playerID].someTotalDefenseTroopsRelatedCountdown = 0;
        else if (DAT_GameState.playerDataArray[playerID].someTotalDefenseTroopsRelatedCountdown > 0)
            DAT_GameState.playerDataArray[playerID].someTotalDefenseTroopsRelatedCountdown--;

        for (; i < countof(DAT_SkirmishDefinedData.TribeTypeID); ++i) {
            int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_DEF_KNIGHTS + i];
            DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
            if (tribeID == 0)
                continue;
            if (DAT_TribesState.tribes[tribeID].uid
                != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[i + OpenSHC::AI::Tribes::AITI_DEF_KNIGHTS])
                continue;

            int buildingID = 0;
            // the tile is computed after each lookup, not once per arm: the original keeps two copies and its arms
            // jump into each other's
            int tile;
            if (DAT_GameState.playerDataArray[playerID].requestStateUnk == 2
                && DAT_UnitsState.getAliveLordForPlayer(DAT_GameState.playerDataArray[playerID].playerID_askerUnk)
                    != 0) {
                if (DAT_GameState.playerDataArray[playerID].raidRetargetDelayCounter != 0)
                    continue;
                buildingID = this->selectRandomBuildingIDFromListOfBuildingTypes(
                    DAT_GameState.playerDataArray[playerID].playerID_askerUnk, i);
                if (buildingID != 0) {
                    tile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                              .addXgetTile;
                } else {
                    buildingID = this->selectBuildingFromAListOfBuildingTypes(playerID);
                    if (buildingID == 0)
                        continue;
                    tile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                              .addXgetTile;
                }
            } else if (DAT_GameState.playerDataArray[playerID].someTotalDefenseTroopsRelatedCountdown == 0
                && DAT_GameState.playerDataArray[playerID].totalRaidingTroopsUnk
                    < this->getCurrentDesiredAttackRaidUnitCount(aicIndex, playerID)) {
                if (DAT_GameState.playerDataArray[playerID].raidRetargetDelayCounter != 0)
                    continue;
                if (this->checkTribeActivityPercentages(tribeID, i, TRUE))
                    continue;
                buildingID = this->selectRandomBuildingIDFromListOfBuildingTypes(playerID, i);
                if (buildingID != 0) {
                    tile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                              .addXgetTile;
                } else {
                    buildingID = this->selectBuildingFromAListOfBuildingTypes(playerID);
                    if (buildingID == 0)
                        continue;
                    tile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                              .addXgetTile;
                }
            } else if (DAT_SkirmishDefinedData.TribeTypeID[i] == OpenSHC::AI::Tribes::AITI_DEF_WALKING_RANGED
                || DAT_SkirmishDefinedData.TribeTypeID[i] == OpenSHC::AI::Tribes::AITI_DEF_HORSE_ARCHERS) {
                if (DAT_GameState.playerDataArray[playerID].raidRetargetDelayCounter != 0)
                    continue;
                if (this->checkTribeActivityPercentages(tribeID, i, FALSE))
                    continue;
                buildingID = this->selectRandomBuildingIDFromListOfBuildingTypes(
                    DAT_GameState.playerDataArray[playerID].attackedPlayerID_2Unk, i);
                if (buildingID != 0) {
                    tile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                              .addXgetTile;
                } else {
                    buildingID = this->chooseRandomBuildingIDFromPlayersArrayOfBuildings(
                        DAT_GameState.playerDataArray[playerID].attackedPlayerID_2Unk);
                    if (buildingID == 0)
                        continue;
                    tile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                              .addXgetTile;
                }
            } else {
                if (this->checkTribeActivityPercentages(tribeID, i, FALSE))
                    continue;

                int targetBuildingID = DAT_TribesState.tribes[tribeID].targetBuildingID;
                if (targetBuildingID != 0
                    && DAT_BuildingsState.buildings[targetBuildingID].uid
                        == DAT_TribesState.tribes[tribeID].targetBuildingUID
                    && DAT_BuildingsState.buildings[targetBuildingID].fireDuration == 0
                    && this->checkTribeActivityPercentages(tribeID, i, TRUE)) {
                    if (DAT_GameState.mapAndTime.yearChanged != 0)
                        DAT_TribesState.tribes[tribeID].targetBuildingID = 0;
                    DAT_GameState.playerDataArray[playerID].someTotalDefenseTroopsRelatedCountdown = 100;
                    continue;
                }

                targetBuildingID = this->chooseRandomBuildingIDFromPlayersArrayOfBuildings(
                    DAT_GameState.playerDataArray[playerID].attackedPlayerID_2Unk);
                if (targetBuildingID != 0) {
                    DAT_UnitsState.relayTribeInstruction(tribeID, OpenSHC::Map::Units::UIT_ATTACK_BUILDING,
                        targetBuildingID, DAT_BuildingsState.buildings[targetBuildingID].uid, 0);
                    DAT_TribesState.tribes[tribeID].targetBuildingID = targetBuildingID;
                    DAT_TribesState.tribes[tribeID].targetBuildingUID
                        = DAT_BuildingsState.buildings[targetBuildingID].uid;
                    DAT_GameState.playerDataArray[playerID].someTotalDefenseTroopsRelatedCountdown = 100;
                    continue;
                }
                DAT_TribesState.tribes[tribeID].targetBuildingID = 0;
                DAT_GameState.playerDataArray[playerID].someTotalDefenseTroopsRelatedCountdown = 0;
                continue;
            }

            if (tile == 0)
                continue;

            int y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            if (this->canNavigateUnitsFromTileToTargetTile(tribeID, tile))
                DAT_TribesState.commandUnitsToLocation(tribeID, x, y, 0);
            else
                this->sendUnitsToCampfire(tribeID, playerID);
        }
    }
}
}
