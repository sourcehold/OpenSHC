#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/AI/AIVStateConstants.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F1950
    // FUNCTION: STRONGHOLDCRUSADER 0x004F15C0
    void AIVState::aiDecideOnNewBuildings(int playerID)
    {
        int const aivID = DAT_GameState.playerDataArray[playerID].aivID;
        BOOLEnum isPausing = FALSE;
        int stepIncrement = 1;

        if (aivID <= 0) {
            return;
        }

        if (DAT_GameState.playerDataArray[playerID].resourceRebuildDelay != 0) {
            ++DAT_GameState.playerDataArray[playerID].resourceRebuildDelay;
            int const rebuildDelay = DAT_AICState.getResourceRebuildDelay(playerID);
            if (DAT_GameState.playerDataArray[playerID].resourceRebuildDelay < rebuildDelay) {
                return;
            }
            DAT_GameState.playerDataArray[playerID].resourceRebuildDelay = 0;
        }

        if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
            > AIVBSP_RICH_ABOVE_GOLD) {
            // rich
            stepIncrement = AIVBSP_RICH_STEP_INCREMENT;
        } else if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
            > AIVBSP_POOR_UP_TO_GOLD) {
            stepIncrement = 1;
        } else {
            // poor
            ++this->aivs[aivID].aivPoorCounter;
            if (this->aivs[aivID].aivPoorCounter < this->aivs[aivID].buildInterval) {
                return;
            }
        }
        this->aivs[aivID].aivPoorCounter = 0;

        ++DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator;
        if (DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator >= 5) {
            DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator == 0) {
            if (!DAT_AICState.tryDestroyWoodcutterHut(playerID) && DAT_AICState.aiShouldBuildWoodcutter(playerID)) {
                this->aiPlaceWoodcuttershut(playerID);
            }
        } else if (DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator == 1) {
            if (DAT_AICState.aiShouldBuildFarm(playerID)
                && this->aiPlaceFarm(playerID, (MappersEnum)DAT_AICState.aiFarmChoice(playerID))) {
                DAT_AICState.setNextFarmTypeToBuild(playerID);
            }
        } else if (DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator == 2) {
            if (DAT_AICState.aiShouldBuildQuarry(playerID)) {
                this->aiPlaceQuarryAndOxtether(playerID);
            }
            if (DAT_AICState.aiRequiresExtraOxtethers(playerID)) {
                this->aiPlaceAdditionalOxtether(playerID);
            }
        } else if (DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator == 3) {
            if (DAT_AICState.aiShouldBuildIronMine(playerID)) {
                this->aiPlaceIronMine(playerID);
            }
        } else if (DAT_GameState.playerDataArray[playerID].aiResourceBuildingFocusIndicator == 4) {
            if (DAT_AICState.aiShouldBuildPitchrig(playerID)) {
                this->aiPlacePitchrig(playerID);
            }
        }

        if (DAT_GameState.playerDataArray[playerID].aivCurrentPause != 0) {
            if (stepIncrement > 1) {
                DAT_GameState.playerDataArray[playerID].aivCurrentPause = 0;
            } else {
                --DAT_GameState.playerDataArray[playerID].aivCurrentPause;
            }
            isPausing = TRUE;
        } else {
            int const pauseStep = DAT_GameState.playerDataArray[playerID]
                                      .aivPauses[DAT_GameState.playerDataArray[playerID].aivCurrentPauseIndex];
            if (pauseStep > 0 && this->aivs[aivID].currentStepGoal >= pauseStep) {
                DAT_GameState.playerDataArray[playerID].aivCurrentPause
                    = DAT_GameState.playerDataArray[playerID].aivPauseDelay;
                ++DAT_GameState.playerDataArray[playerID].aivCurrentPauseIndex;
                return;
            }
            // the step goal can advance by 2 when the player is rich
            this->aivs[aivID].currentStepGoal += stepIncrement;
        }

        if (this->aivs[aivID].aivSubType == 0) {
            this->executeDefaultCastleAIV(playerID, isPausing);
        } else if (!DAT_AICState.destroyHouse(playerID)) {
            for (int step = 1; step <= this->aivs[aivID].totalSteps && step <= this->aivs[aivID].currentStepGoal;
                ++step) {
                if (this->aiPlaceAIVBuilding(playerID, step, isPausing)) {
                    break;
                }
            }
        }
        this->aiPlaceFlag(playerID);
        this->aiPlaceBrazier(playerID);
    }

}
}
