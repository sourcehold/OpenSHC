#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Map::Units::UnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD7B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD560
    void AICState::aiRecruitSortieRangedUnits(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL)
            return;
        int aicIndex = aiType - 1;
        if (this->aics[aicIndex].SortieUnitRangedMin < 0)
            return;
        if (DAT_GameState.playerDataArray[playerID].totalSortieRangedTroops
            >= DAT_GameState.playerDataArray[playerID].enemyEncounterCounter / ASRT_ENCOUNTER_DIVISOR
                + this->aics[aicIndex].SortieUnitRangedMin)
            return;
        if (DAT_GameState.playerDataArray[playerID].idlePeasantsCount <= 0)
            return;
        if (!DAT_GameState.playerDataArray[playerID].canStartSpending)
            return;
        UnitType unitType = (UnitType)this->aics[aicIndex].SortieUnitRanged;
        if (unitType == OpenSHC::Map::Units::UT_E_ENGINEER || unitType == OpenSHC::Map::Units::UT_E_LADDER
            || unitType == OpenSHC::Map::Units::UT_TUNNELER)
            return;

        int buildingID;
        if (unitType < OpenSHC::Map::Units::UT_A_ARCHER)
            buildingID = DAT_GameState.playerDataArray[playerID]
                             .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                             .id;
        else
            buildingID = DAT_GameState.playerDataArray[playerID]
                             .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                             .id;
        if (buildingID == 0)
            return;

        int unitID;
        if (unitType < OpenSHC::Map::Units::UT_A_ARCHER)
            unitID = DAT_UnitsState.euroRecruit(unitType, buildingID, playerID, 0);
        else
            unitID = DAT_UnitsState.nonEuroRecruit(unitType, buildingID, playerID, 0);

        if (unitID == 0) {
            if (this->aics[aicIndex].tradeAmountEquipment > 0 && DAT_UnitsState.euroUnitAcquisitionFailReason == 2)
                DAT_GameState.playerDataArray[playerID].resourcesToAcquireArray[DAT_UnitsState.euroUnitRequiredResource]
                    = this->aics[aicIndex].tradeAmountEquipment;
            return;
        }

        DAT_UnitsState.units[unitID].aiUnitBehaviourType = 6;
        DAT_TribesState.addUnitToTribe(unitID, this->createTribeForUnitType(playerID, 166));
    }

}
}
