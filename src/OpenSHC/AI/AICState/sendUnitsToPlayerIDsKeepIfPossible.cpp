#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE840
    // FUNCTION: STRONGHOLDCRUSADER 0x004CE5F0
    void AICState::sendUnitsToPlayerIDsKeepIfPossible(int playerID1, int playerID2)
    {
        uint const campfireX = DAT_GameState.playerDataArray[playerID1]
                                   .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                   .xEntry;
        uint const campfireY = DAT_GameState.playerDataArray[playerID1]
                                   .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                   .yEntry;

        uint gatehouseX;
        uint gatehouseY;
        if (!DAT_GameState.canNavigateFromKeepToKeep(playerID1, playerID2)) {
            uint const gatehouseTile = DAT_PathFindingState.findOwnedGatehouse(playerID2, campfireX, campfireY);
            if (gatehouseTile != 0) {
                gatehouseY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[gatehouseTile];
                gatehouseX = gatehouseTile - DAT_ViewportRenderState.translationMatrix[gatehouseY].addXgetTile;
            } else {
                DAT_GameState.playerDataArray[playerID1].allyRequestType = 0;
                return;
            }
        }

        for (int i = 0; i < countof(DAT_SkirmishDefinedData.MaxAttackTribes1); i++) {
            int const tribeTypeStart = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int const tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;
            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[playerID1].aiTribeIDs[tribeTypeStart + j];
                if (tribeID == 0) {
                    continue;
                }
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID1].aiTribeUIDs[j + tribeTypeStart]) {
                    continue;
                }

                DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;

                if (DAT_GameState.canNavigateFromKeepToKeep(playerID1, playerID2)) {
                    if (tribeTypeStart == OpenSHC::AI::Tribes::AITI_BREACH_10_01) {
                        this->sendUnitsToCampfire(tribeID, playerID2);
                    } else if (DAT_TribesState.selectionContainsHorses(tribeID)) {
                        this->sendUnitsToCampfire(tribeID, playerID2);
                    } else {
                        this->sendUnitsToKeep(tribeID, playerID2);
                    }
                } else {
                    DAT_TribesState.giveTribeMoveInstruction(
                        tribeID, gatehouseX, gatehouseY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                }
            }
        }
    }
}
}
