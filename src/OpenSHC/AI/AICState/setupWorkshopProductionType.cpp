#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Game/Resources/ResourceTypeShort.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Game::Resources::ResourceTypeShort;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CC080
    // FUNCTION: STRONGHOLDCRUSADER 0x004CBE30
    void AICState::setupWorkshopProductionType(int playerID, int buildingID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == AIT_NULL) {
            return;
        }

        int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_BLACKSMITH) {
            int setting = this->aics[aicIndex].blacksmithSetting;
            if (setting == -999) {
                int itemType = DAT_BuildingsState.chooseProductionItemType(
                    DAT_BuildingsState.buildings[buildingID].owner, Map::Buildings::BT_BLACKSMITH);
                DAT_BuildingsState.buildings[buildingID].producedItemType = (ResourceTypeShort)itemType;
                DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = (ResourceTypeShort)itemType;
                return;
            }
            if (setting == Game::Resources::RT_SWORD) {
                DAT_BuildingsState.buildings[buildingID].producedItemType = Game::Resources::RT_SWORD;
                DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = Game::Resources::RT_SWORD;
                return;
            }
            DAT_BuildingsState.buildings[buildingID].producedItemType = Game::Resources::RT_MACE;
            DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = Game::Resources::RT_MACE;
            return;
        }

        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_POLETURNER) {
            int setting = this->aics[aicIndex].poleturnerSetting;
            if (setting == -999) {
                int itemType = DAT_BuildingsState.chooseProductionItemType(
                    DAT_BuildingsState.buildings[buildingID].owner, Map::Buildings::BT_POLETURNER);
                DAT_BuildingsState.buildings[buildingID].producedItemType = (ResourceTypeShort)itemType;
                DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = (ResourceTypeShort)itemType;
                return;
            }
            if (setting == Game::Resources::RT_SPEAR) {
                DAT_BuildingsState.buildings[buildingID].producedItemType = Game::Resources::RT_SPEAR;
                DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = Game::Resources::RT_SPEAR;
                return;
            }
            DAT_BuildingsState.buildings[buildingID].producedItemType = Game::Resources::RT_PIKE;
            DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = Game::Resources::RT_PIKE;
            return;
        }

        if (DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_FLETCHER) {
            int setting = this->aics[aicIndex].fletcherSetting;
            if (setting == -999) {
                int itemType = DAT_BuildingsState.chooseProductionItemType(
                    DAT_BuildingsState.buildings[buildingID].owner, Map::Buildings::BT_FLETCHER);
                DAT_BuildingsState.buildings[buildingID].producedItemType = (ResourceTypeShort)itemType;
                DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = (ResourceTypeShort)itemType;
                return;
            }
            if (setting == Game::Resources::RT_BOW) {
                DAT_BuildingsState.buildings[buildingID].producedItemType = Game::Resources::RT_BOW;
                DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = Game::Resources::RT_BOW;
                return;
            }
            DAT_BuildingsState.buildings[buildingID].producedItemType = Game::Resources::RT_CROSSBOW;
            DAT_BuildingsState.buildings[buildingID].producedItemTypeNext = Game::Resources::RT_CROSSBOW;
        }
    }
}
}
