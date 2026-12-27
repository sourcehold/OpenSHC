#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Player/PlayerDataBuildingCategoryEnum.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Game {

    using Player::PlayerDataBuildingCategoryEnum;
    using UI::Enums::MenuViewType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00457200
    // FUNCTION: STRONGHOLDCRUSADER 0x00456FD0
    void GameStateStructures::computeBuildingCategoryEntryPointAndDestroyEarlierBuilding(
        uint buildingID, int playerID, PlayerDataBuildingCategoryEnum category)
    {
        int entryX = 0;
        int entryY = 0;
        DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
        if (category == Player::PDBCE_KEEP) {
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id > 0
                && this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id != buildingID) {
                DAT_BuildingsState.destroyBuilding(
                    this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id);
            }
            if (DAT_BuildingsState.buildings[buildingID].orientation == 4) {
                entryX = DAT_BuildingsState.buildings[buildingID].x + 3;
                entryY = DAT_BuildingsState.buildings[buildingID].y - 1;
            } else if (DAT_BuildingsState.buildings[buildingID].orientation == 2) {
                entryX = DAT_BuildingsState.buildings[buildingID].x - 1;
                entryY = DAT_BuildingsState.buildings[buildingID].y + 3;
            } else if (DAT_BuildingsState.buildings[buildingID].orientation == 6) {
                entryX = DAT_BuildingsState.buildings[buildingID].x + 7;
                entryY = DAT_BuildingsState.buildings[buildingID].y + 3;
            } else {
                entryX = DAT_BuildingsState.buildings[buildingID].x + 3;
                entryY = DAT_BuildingsState.buildings[buildingID].y + 7;
            }
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_STOCKPILE].id != 0) {
                    DAT_BuildingsState.destroyBuilding(
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_STOCKPILE].id);
                }
            }
        } else {
            if (category == Player::PDBCE_MARKETPLACE) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_MARKETPLACE].id > 0) {
                    DAT_BuildingsState.destroyBuilding(
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_MARKETPLACE].id);
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_ENGINEERSGUILD) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_ENGINEERSGUILD].id > 0) {
                    DAT_BuildingsState.destroyBuilding(
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_ENGINEERSGUILD].id);
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_TUNNELERSGUILD) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_TUNNELERSGUILD].id > 0) {
                    DAT_BuildingsState.destroyBuilding(
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_TUNNELERSGUILD].id);
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_STOCKPILE) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_STOCKPILE].id > 0) {
                    return;
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_ARMORY) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_ARMORY].id > 0) {
                    return;
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_GRANARY) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_GRANARY].id > 0) {
                    return;
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_BARRACKS) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_BARRACKS].id > 0) {
                    DAT_BuildingsState.destroyBuilding(
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_BARRACKS].id);
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_MERCENARYPOST) {
                if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_MERCENARYPOST].id > 0) {
                    DAT_BuildingsState.destroyBuilding(
                        this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_MERCENARYPOST].id);
                }
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_OILSMELTER) {
                entryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                entryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
            } else if (category == Player::PDBCE_CAMPGROUND) {
                if (DAT_BuildingsState.buildings[buildingID].orientation == 4) {
                    entryX = DAT_BuildingsState.buildings[buildingID].x + 3;
                    entryY = DAT_BuildingsState.buildings[buildingID].y + 6;
                } else if (DAT_BuildingsState.buildings[buildingID].orientation == 2) {
                    entryX = DAT_BuildingsState.buildings[buildingID].x;
                    entryY = DAT_BuildingsState.buildings[buildingID].y + 3;
                } else if (DAT_BuildingsState.buildings[buildingID].orientation == 6) {
                    entryX = DAT_BuildingsState.buildings[buildingID].x + 6;
                    entryY = DAT_BuildingsState.buildings[buildingID].y + 3;
                } else {
                    entryX = DAT_BuildingsState.buildings[buildingID].x + 3;
                    entryY = DAT_BuildingsState.buildings[buildingID].y;
                }
            }
        }
        if (entryX < 0 || entryX >= 400 || entryY < 0 || entryY >= 400) {
            return;
        }
        if (DAT_ViewportRenderState.validTiles[entryY * 400 + entryX] != 0) {
            this->playerDataArray[playerID].buildingEntryInfos[category].id = buildingID;
            this->playerDataArray[playerID].buildingEntryInfos[category].yEntry = entryY;
            this->playerDataArray[playerID].buildingEntryInfos[category].xEntry = entryX;
            this->playerDataArray[playerID].buildingEntryInfos[category].tileEntry
                = DAT_ViewportRenderState.translationMatrix[entryY].addXgetTile + entryX;
            this->playerDataArray[playerID].buildingEntryInfos[category].areaEntry
                = DAT_TileMapState
                      .PathConnectionLayer[this->playerDataArray[playerID].buildingEntryInfos[category].tileEntry];
            DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 0;
        }
    }

}
}
