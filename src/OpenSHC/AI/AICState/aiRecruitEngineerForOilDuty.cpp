#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/AI/AIVUnitType.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D28B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2500
    void AICState::aiRecruitEngineerForOilDuty(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AITA_NULL)
            return;
        int guildID = DAT_GameState.playerDataArray[playerID]
                          .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                          .id;
        if (!DAT_GameState.playerDataArray[playerID].canStartSpending)
            return;
        if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] < AIER_MIN_GOLD)
            return;
        if (guildID <= 0)
            return;
        if (DAT_BuildingsState.buildings[guildID].buildingType != Map::Buildings::BT_ENGINEERSGUILD)
            return;
        int smelterID = DAT_GameState.playerDataArray[playerID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_OILSMELTER]
                            .id;
        if (smelterID <= 0)
            return;
        if (DAT_BuildingsState.buildings[smelterID].buildingType != Map::Buildings::BT_OILSMELTER)
            return;
        int amount
            = DAT_GameState.playerDataArray[playerID].aivUnitLocationSlotLocationCount[OpenSHC::AI::AIVUT_ENGINEER] + 1;
        if (amount <= 1)
            return;

        if (DAT_BuildingsState.buildings[smelterID].resources[Game::Resources::RT_PITCH] <= 0
            && DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_PITCH] <= 0) {
            DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[Game::Resources::RT_PITCH]
                = AIER_OIL_DUTY_PITCH_TO_BUY;
            return;
        }
        if (!this->checksAndGenerateAITribesForPlayerIfNotExisting(playerID, amount, TRUE))
            return;

        int tribeID = this->checksAndGenerateAITribesForPlayerIfNotExisting(playerID, amount, FALSE);
        int unitID = DAT_UnitsState.nonEuroRecruit(Map::Units::UT_E_ENGINEER,
            DAT_GameState.playerDataArray[playerID]
                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                .id,
            playerID, 0);
        DAT_TribesState.addUnitToTribe(unitID, tribeID);
        if (unitID == 0)
            return;

        DAT_UnitsState.units[unitID].isOilDutyEngineer = 1;
        DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_DEFENSIVE;
        DAT_TribesState.tribes[tribeID].tribeType = Tribes::AITT_ENGINEERS;
        DAT_TribesState.tribes[tribeID].tribeBehaviorType = Map::Units::STBT_0x41d;
        DAT_UnitsState.relayTribeInstruction(tribeID, Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING, smelterID,
            DAT_BuildingsState.buildings[smelterID].uid, 0);
    }
}
}
