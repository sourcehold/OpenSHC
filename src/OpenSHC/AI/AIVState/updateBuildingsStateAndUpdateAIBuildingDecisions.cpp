#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F1BF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F1860
    void AIVState::updateBuildingsStateAndUpdateAIBuildingDecisions()
    {
        if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
            return;
        }

        if (DAT_GameState.mapAndTime.startOfDay) {
            this->counter = 0;
            ++this->mapExtraInfo.algBuildingPlacementNudge;
            if (this->mapExtraInfo.algBuildingPlacementNudge >= 31) {
                this->mapExtraInfo.algBuildingPlacementNudge = 0;
            }
            for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                // the original tests the slot ID a third time through an alias of the same element
                int const& fullID = DAT_GameSynchronyState.currentPlayerFullIDArray[player];
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] == -1
                    && DAT_GameSynchronyState.currentAIArray[player] == 0
                    && DAT_GameSynchronyState.currentPlayerFullIDArray[player] == fullID) {
                    continue;
                }
                if (DAT_GameState.checkKeepEnclosed(player)) {
                    DAT_GameState.playerDataArray[player].keepEnclosementRelatedCountdown = 5;
                    continue;
                }
                // warn the local player when they have broken into an enemy castle
                if (DAT_GameState.playerDataArray[player].keepEnclosementRelatedCountdown > 0
                    && --DAT_GameState.playerDataArray[player].keepEnclosementRelatedCountdown == 0
                    && DAT_GameState.playerDataArray[player].defensesDamagedByPlayer
                        == DAT_GameSynchronyState.currentPlayerSlotID
                    && DAT_GameState.mapAndTime.playerTeams[player]
                        != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
                    && DAT_GameCore.genieVoiceActive) {
                    // "Once more unto the breach"
                    DAT_SFXState.playWAVSFX(s_Genie_35_wav_005ab8b8);
                }
            }
        }

        if (DAT_GameState.mapAndTime.monthChanged) {
            DAT_BuildingsState.recomputePlayerDataStocksBasedOnStorageBuildings();
        }
        DAT_AICState.updateAIBehaviour();
        if (DAT_GameState.mapAndTime.weekChanged) {
            DAT_BuildingsState.updatePathLinkageTileMap(2);
            for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] == -1
                    && DAT_GameSynchronyState.currentAIArray[player] != 0
                    && DAT_GameState.playerDataArray[player].gameEndState == 0
                    && DAT_GameState.playerDataArray[player].lordKilledByPlayerID == 0
                    && DAT_GameState.playerDataArray[player].raisedDrawbridgeCount == 0) {
                    DAT_BuildingsState.updateHeatmapBasedOnBuildingAccessibility(player);
                    DAT_UnitsState.makeUnitsDisappearThatCannotReachTheKeep(player);
                }
            }
            DAT_BuildingsState.updatePathLinkageTileMap(0);
        }

        // each AI player decides on its own tick of the day
        for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] == -1
                && DAT_GameSynchronyState.currentAIArray[player] != 0
                && DAT_GameState.playerDataArray[player].gameEndState == 0
                && DAT_GameState.playerDataArray[player].lordKilledByPlayerID == 0
                && DAT_GameState.mapAndTime.dayTicks == player) {
                this->aiDecideOnNewBuildings(player);
                DAT_AICState.planToBuyWhenLowOnResourceAndSnoozeBuildings(player);
            }
        }
        if (DAT_GameState.mapAndTime.dayTicks == 8) {
            DAT_BuildingsState.applySnoozedStateBasedOnPlayerData();
        }
        if (DAT_GameState.mapAndTime.monthTicks == 10) {
            DAT_AIVState.recomputeHeatmaps(0);
        }
    }

}
}
