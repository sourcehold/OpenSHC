#include "../GameCore.func.hpp"

#include "OpenSHC/IO/SettingsFileState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SettingsFileState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471C20
    // FUNCTION: STRONGHOLDCRUSADER 0x00471A00
    void GameCore::incrementMission()
    {
        ++this->missionNumber1to20;
        this->removeLadyAndJester();
        if (!this->unlockAllHistoricalCampaigns && this->missionNumber1to20 > this->furthestMission) {
            this->furthestMission = this->missionNumber1to20;
        }
        DAT_SettingsFileState.writeUserConfig();

        if (!DAT_MapPropertiesState.isValueInRangeOneToTwenty(this->missionNumber1to20)) {
            DAT_GameCore.gameSuspended = 0;
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
        } else {
            DAT_GameSynchronyState.currentPlayerSlotID = 1;
            if (this->missionNumber1to20 != 33 && !DAT_GameCore.isMissionSelectedFromMenu) {
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
            } else {
                DAT_GameCore.gameSuspended = 0;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
            }
        }
        DAT_GameCore.isMissionSelectedFromMenu = 0;
        DAT_GameCore.forceCurrentPlayerWin = 0;
    }

}
}
