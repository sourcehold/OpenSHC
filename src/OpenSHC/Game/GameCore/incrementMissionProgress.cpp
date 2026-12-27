#include "../GameCore.func.hpp"

#include "OpenSHC/IO/SettingsFileState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SettingsFileState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471B10
    // FUNCTION: STRONGHOLDCRUSADER 0x004718F0
    void GameCore::incrementMissionProgress()
    {
        ++this->missionNumber1to20;
        if (!this->unlockAllHistoricalCampaigns && !DAT_GameCore.isMissionSelectedFromMenu) {
            if (this->missionNumber1to20 <= 6) {
                if (this->missionNumber1to20 > this->scenarioProgress.progressCallToArms) {
                    this->scenarioProgress.progressCallToArms = this->missionNumber1to20;
                }
            } else if (this->missionNumber1to20 <= 11) {
                if (this->missionNumber1to20 > this->scenarioProgress.progressSaladinsConquest) {
                    this->scenarioProgress.progressSaladinsConquest = this->missionNumber1to20;
                }
            } else if (this->missionNumber1to20 <= 16) {
                if (this->missionNumber1to20 > this->scenarioProgress.progressTheKingsCrusade) {
                    this->scenarioProgress.progressTheKingsCrusade = this->missionNumber1to20;
                }
            } else if (this->missionNumber1to20 <= 21) {
                if (this->missionNumber1to20 > this->scenarioProgress.progressCrusaderStates) {
                    this->scenarioProgress.progressCrusaderStates = this->missionNumber1to20;
                }
            }
        }
        DAT_SettingsFileState.writeUserConfig();

        if (!DAT_MapPropertiesState.isValueInRangeOneToTwenty(this->missionNumber1to20)) {
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
            DAT_GameCore.isMissionSelectedFromMenu = 0;
            DAT_GameCore.forceCurrentPlayerWin = 0;
            return;
        }

        this->removeJesterAndLadyUnitsInCertainMissions();
        DAT_GameSynchronyState.currentPlayerSlotID = 1;
        int const firstMissionOfCampaign = this->historicCampaignNumber * 5 - 4;
        if (this->missionNumber1to20 != firstMissionOfCampaign && !DAT_GameCore.isMissionSelectedFromMenu) {
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
            DAT_GameCore.isMissionSelectedFromMenu = 0;
            DAT_GameCore.forceCurrentPlayerWin = 0;
            return;
        }

        if (DAT_GameCore.isMissionSelectedFromMenu && this->missionNumber1to20 != firstMissionOfCampaign) {
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_MISSION_PICTURE, 0);
        } else {
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_HISTORIC_CAMPAIGN_INTRO, 0);
        }
        DAT_GameCore.gameSuspended = 0;
        DAT_GameCore.isMissionSelectedFromMenu = 0;
        DAT_GameCore.forceCurrentPlayerWin = 0;
    }

}
}
