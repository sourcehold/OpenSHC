#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC770
    // FUNCTION: STRONGHOLDCRUSADER 0x004CC520
    void AICState::aiRecruitEngineers(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL)
            return;
        if (!DAT_GameState.playerDataArray[playerID].isEngineerRequired)
            return;
        if (!DAT_GameState.playerDataArray[playerID].canStartSpending)
            return;
        if (this->aics[aiType - 1].defSiegeEngineGoldThreshold
                + DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
            < AIER_MIN_GOLD)
            return;
        int const guildID = DAT_GameState.playerDataArray[playerID]
                                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                .id;
        if (guildID <= 0)
            return;
        if (DAT_BuildingsState.buildings[guildID].buildingType != Map::Buildings::BT_ENGINEERSGUILD)
            return;

        DAT_UnitsState.nonEuroRecruit(Map::Units::UT_E_ENGINEER, guildID, playerID, 0);
        DAT_GameState.playerDataArray[playerID].isEngineerRequired = FALSE;
    }
}
}
