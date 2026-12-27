#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using namespace OpenSHC::Game::Player::Enums;
        using namespace OpenSHC::Map::Units;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465100
        // FUNCTION: STRONGHOLDCRUSADER 0x00464EF0
        void BuildingAndStatusMenu::ActionRecruitUnit(int playerID, int unitType, undefined4 recruitmentBuildingID)
        {
            if (DAT_GameState.playerDataArray[playerID].armySize
                    + DAT_GameState.playerDataArray[playerID].pendingRecruitCount
                >= DAT_GameState.mapAndTime.armySizeLimit) {
                return;
            }
            if (unitType == UT_E_ENGINEER) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_ENGINEERSGUILD].id, playerID, 0);
            } else if (unitType == UT_TUNNELER) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_TUNNELERSGUILD].id, playerID, 0);
            } else if (unitType == UT_E_LADDER) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_ENGINEERSGUILD].id, playerID, 0);
            } else if (unitType == UT_E_MONK) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType, recruitmentBuildingID, playerID, 0);
            } else if (unitType == UT_A_ARCHER) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_MERCENARYPOST].id, playerID, 0);
            } else if (unitType == UT_A_SLAVE) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_MERCENARYPOST].id, playerID, 0);
            } else if (unitType == UT_A_SLINGER) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_MERCENARYPOST].id, playerID, 0);
            } else if (unitType == UT_A_ASSASSIN) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_MERCENARYPOST].id, playerID, 0);
            } else if (unitType == UT_A_HARCHER) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_MERCENARYPOST].id, playerID, 0);
            } else if (unitType == UT_A_SWORDSMAN) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_MERCENARYPOST].id, playerID, 0);
            } else if (unitType == UT_A_FIRETHROWER) {
                DAT_UnitsState.nonEuroRecruit((UnitType)unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_MERCENARYPOST].id, playerID, 0);
            } else {
                DAT_UnitsState.euroRecruit(unitType,
                    DAT_GameState.playerDataArray[playerID].buildingEntryInfos[BEIE_BARRACKS].id, playerID, 0);
            }
        }

    }
}
}
