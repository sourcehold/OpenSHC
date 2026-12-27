#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Map::Units::UnitInstructionType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1DB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D1A00
    void AICState::decideOnTribeAttackLocation(uint tribeID)
    {
        if (this->checkTribeActivityPercentages(tribeID, FALSE, TRUE)) {
            DAT_TribesState.tribes[tribeID].castlePathCheckCounter = 0;
            return;
        }

        int targetPlayer = DAT_TribesState.tribes[tribeID].targetPlayerID;
        if (DAT_TribesState.tribes[tribeID].castlePathCheckSeed == 0) {
            DAT_TribesState.tribes[tribeID].castlePathCheckSeed = SEC_RNG.currentNumber2;
            SEC_RNG.nextRandomNumber2();
        }

        DAT_TribesState.tribes[tribeID].castlePathCheckCounter++;
        if (DAT_TribesState.tribes[tribeID].castlePathCheckCounter
            == DAT_TribesState.tribes[tribeID].castlePathCheckSeed % AAPC_RANDOM_INTERVAL + AAPC_MIN_INTERVAL) {
            DAT_TribesState.tribes[tribeID].castlePathCheckCounter = 0;
            byte reachedWall = 0;
            int x = 0;
            int y = 0;
            int unitID = DAT_TribesState.getUnitIDForIndexInTribe(tribeID, 0);
            if (unitID != 0
                && DAT_PathFindingState.pathFindingToAttackCastleIncludingMoat(DAT_TribesState.tribes[tribeID].owner,
                    targetPlayer, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, &reachedWall, &x,
                    &y)) {
                if (reachedWall != 0) {
                    DAT_UnitsState.relayTribeInstruction(tribeID, (UnitInstructionType)35,
                        DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x, 0, 0);
                    return;
                }
                DAT_UnitsState.relayTribeInstruction(tribeID, OpenSHC::Map::Units::UIT_FILL_MOAT, x, y, 1000);
                return;
            }
        }

        if (DAT_TribesState.tribes[tribeID].tribeSubtype1 != 182
            && DAT_TribesState.tribes[tribeID].tribeSubtype1 != 185) {
            if (this->checkTribeActivityPercentages(tribeID, FALSE, FALSE))
                return;

            int targetBuildingID = DAT_TribesState.tribes[tribeID].targetBuildingID;
            if (targetBuildingID != 0
                && DAT_BuildingsState.buildings[targetBuildingID].uid
                    == DAT_TribesState.tribes[tribeID].targetBuildingUID
                && DAT_BuildingsState.buildings[targetBuildingID].fireDuration == 0
                && this->checkTribeActivityPercentages(tribeID, FALSE, TRUE)) {
                if (DAT_GameState.mapAndTime.yearChanged != 0)
                    DAT_TribesState.tribes[tribeID].targetBuildingID = 0;
                return;
            }

            int buildingID = DAT_GameState.selectARandomBuildingOwnedByPlayer(targetPlayer);
            if (buildingID != 0) {
                DAT_UnitsState.relayTribeInstruction(tribeID, OpenSHC::Map::Units::UIT_ATTACK_BUILDING, buildingID,
                    DAT_BuildingsState.buildings[buildingID].uid, 0);
                DAT_TribesState.tribes[tribeID].targetBuildingID = buildingID;
                DAT_TribesState.tribes[tribeID].targetBuildingUID = DAT_BuildingsState.buildings[buildingID].uid;
                return;
            }

            DAT_TribesState.tribes[tribeID].targetBuildingID = 0;
            int destinationX = DAT_GameState.playerDataArray[targetPlayer]
                                   .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                   .xEntry;
            int destinationY = DAT_GameState.playerDataArray[targetPlayer]
                                   .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                   .yEntry;
            // in a local of its own: written inside the call, it loses the match
            int campgroundTile = DAT_ViewportRenderState.translationMatrix[destinationY].addXgetTile + destinationX;
            if (!this->canNavigateUnitsFromTileToTargetTile(tribeID, campgroundTile))
                return;

            DAT_TribesState.commandUnitsToLocation(tribeID, destinationX, destinationY, 1);
            return;
        }

        int buildingID = DAT_GameState.selectARandomBuildingOwnedByPlayer(targetPlayer);
        int destinationTile;
        if (buildingID != 0) {
            int targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            if (targetUnitID != 0) {
                DAT_PathFindingState.collectBuildingAttackDestinations(tribeID, buildingID, 1,
                    (short)DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[targetUnitID].tile], targetPlayer);
                if (DAT_PathFindingState.searchQueue.destinationsArray[0].tile2OrAHelper == 0)
                    destinationTile = DAT_ViewportRenderState
                                          .translationMatrix[DAT_GameState.playerDataArray[targetPlayer]
                                                  .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                                  .yEntry]
                                          .addXgetTile
                        + DAT_GameState.playerDataArray[targetPlayer]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .xEntry;
                else
                    destinationTile = DAT_PathFindingState.searchQueue.destinationsArray[0].tile1;
            } else {
                destinationTile = DAT_BuildingsState.buildings[buildingID].buildingEntryX
                    + DAT_ViewportRenderState.translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                          .addXgetTile;
            }
        } else {
            destinationTile = DAT_ViewportRenderState
                                  .translationMatrix[DAT_GameState.playerDataArray[targetPlayer]
                                          .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                          .yEntry]
                                  .addXgetTile
                + DAT_GameState.playerDataArray[targetPlayer]
                      .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                      .xEntry;
        }

        if (destinationTile == 0)
            return;

        int destinationY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[destinationTile];
        int destinationX = destinationTile - DAT_ViewportRenderState.translationMatrix[destinationY].addXgetTile;
        // tested this way round, so that sendUnitsToCampfire is the last statement: the other way loses the match
        if (this->canNavigateUnitsFromTileToTargetTile(tribeID, destinationTile)) {
            DAT_TribesState.commandUnitsToLocation(tribeID, destinationX, destinationY, 1);
            return;
        }
        this->sendUnitsToCampfire(tribeID, targetPlayer);
    }
}
}
