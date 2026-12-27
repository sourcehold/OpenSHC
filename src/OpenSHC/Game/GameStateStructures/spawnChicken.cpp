#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004582F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004580C0
    void GameStateStructures::spawnChicken()
    {
        if (DAT_GameCore.gameMode_2 == GM_EDITOR) {
            return;
        }
        if (DAT_GameCore.gameMode_2 == GM_SIEGE_THAT) {
            return;
        }
        for (int playerID = 1; playerID < 9; ++playerID) {
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id > 0
                && this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id > 0) {
                int wantedChickens;
                if (this->playerDataArray[playerID].totalFood <= 0) {
                    wantedChickens = 0;
                } else if (this->playerDataArray[playerID].totalFood < CHKC_FEW_FOOD_LIMIT) {
                    wantedChickens = CHKC_FEW_FOOD_CHICKENS;
                } else if (this->playerDataArray[playerID].totalFood < CHKC_LITTLE_FOOD_LIMIT) {
                    wantedChickens = CHKC_LITTLE_FOOD_CHICKENS;
                } else if (this->playerDataArray[playerID].totalFood < CHKC_SOME_FOOD_LIMIT) {
                    wantedChickens = CHKC_SOME_FOOD_CHICKENS;
                } else {
                    int populationTwice
                        = this->playerDataArray[playerID].currentPopulation * CHKC_POPULATION_MULTIPLIER;
                    if (populationTwice <= 1) {
                        populationTwice = 1;
                    }
                    wantedChickens
                        = this->playerDataArray[playerID].totalFood / populationTwice + CHKC_PLENTY_FOOD_BASE;
                    if (wantedChickens > CHKC_MAXIMUM) {
                        wantedChickens = CHKC_MAXIMUM;
                    }
                }
                if (DAT_GameCore.jokeChickenSpam != 0) {
                    wantedChickens = CHKC_JOKE_CHICKEN_SPAM;
                }
                if (this->playerDataArray[playerID].chickenCount2 < wantedChickens) {
                    int const buildingID = DAT_BuildingsState.pickARandomBuildingIDOfTheseThreeTypes(
                        playerID, Map::Buildings::BT_BAKERY, Map::Buildings::BT_MILL, Map::Buildings::BT_GRANARY);
                    if (DAT_BuildingsState.buildingIsAccessible(buildingID, 0) != 0) {
                        int const tile = DAT_ViewportRenderState
                                             .translationMatrix[DAT_BuildingsState.buildings[buildingID].buildingEntryY]
                                             .addXgetTile
                            + DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                        int const chickenUnitID = DAT_UnitsState.spawnUnit(playerID, playerID,
                            DAT_BuildingsState.buildings[buildingID].buildingEntryX * 8,
                            DAT_BuildingsState.buildings[buildingID].buildingEntryY * 8,
                            DAT_TileMapState.HeightLayer[tile], Map::Units::UT_CHICKEN);
                        if (chickenUnitID != 0) {
                            int const chickenY = DAT_UnitsState.units[chickenUnitID].y;
                            int const chickenX = DAT_UnitsState.units[chickenUnitID].x;
                            DAT_UnitsState.units[chickenUnitID].isDisappearingUnk = 1;
                            DAT_SFXState.playSFXAtLocation(chickenX, chickenY, DE::SHCDE::FX_CHICKEN_START);
                        }
                    }
                } else if (wantedChickens < this->playerDataArray[playerID].chickenCount2) {
                    for (int unitID = 1; unitID < (int)DAT_UnitsState.maxUnitCount; ++unitID) {
                        if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_INVISIBLE
                            && DAT_UnitsState.units[unitID].owner == playerID
                            && DAT_UnitsState.units[unitID].unitType == Map::Units::UT_CHICKEN) {
                            DAT_UnitsState.units[unitID].state.generic = Map::Units::States::US_DISAPPEAR;
                            break;
                        }
                    }
                }
            }
        }
    }

}
}
