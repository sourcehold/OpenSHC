#include "../TileMapState.func.hpp"

#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00500BB0
    void TileMapState::setSignpostDistanceForCampaignMission()
    {
        DAT_GameState.mapAndTime.signpostNoBuildDistance = 30;
        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
            if (DAT_GameCore.missionNumber1to20 <= 2) {
                DAT_GameState.mapAndTime.signpostNoBuildDistance = 0;
                return;
            }
            if (DAT_GameCore.missionNumber1to20 <= 4) {
                DAT_GameState.mapAndTime.signpostNoBuildDistance = 15;
                return;
            }
            if (DAT_GameCore.missionNumber1to20 == 6) {
                DAT_GameState.mapAndTime.signpostNoBuildDistance = 37;
            }
            return;
        }

        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_ECONOMIC_CAMPAIGN_SH1
            || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP
                && DAT_MapPropertiesState.SEC_U3_MapType2_1 >= OpenSHC::Map::MT_ECONOMIC)) {
            DAT_GameState.mapAndTime.signpostNoBuildDistance = 7;
        }
    }

}
}
