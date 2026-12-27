#include "../AIVState.func.hpp"

#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EFF20
    // FUNCTION: STRONGHOLDCRUSADER 0x004EFB90
    BOOLEnum AIVState::findSpotNearEngineersGuild(int playerID)
    {
        int const guildID = DAT_GameState.playerDataArray[playerID]
                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                .id;
        if (guildID <= 0) {
            return FALSE;
        }
        if (DAT_BuildingsState.buildings[guildID].buildingType != Map::Buildings::BT_ENGINEERSGUILD) {
            return FALSE;
        }
        this->findSuitableGridLocationFittingCriteria(
            DAT_BuildingsState.buildings[guildID].x / 5, DAT_BuildingsState.buildings[guildID].y / 5);
        if (this->buildingApproriateGridXPosition == -1) {
            return FALSE;
        }
        ++this->heatMaps[this->buildingApproriateGridXPosition][this->buildingAppropriateGridYPosition].structureCount;
        return TRUE;
    }

}
}
