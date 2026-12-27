#include "../BuildingsState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004218A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00421890
        void BuildingsState::deleteBuilding(uint buildingID)
        {
            if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU
                && DAT_BuildingsState.menuSelectedBuildingID == buildingID) {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
            }
            this->subtractResourcesStoredInBuilding(buildingID);
            DAT_UnitsState.removeSiegeEngineFromTower(buildingID);
            if ((this->buildings[buildingID].buildingType == BT_OUTPOST_EUROPEAN
                    || this->buildings[buildingID].buildingType == BT_OUTPOST_ARABIAN)
                && this->buildings[buildingID].tribeID > 0
                && DAT_TribesState.tribes[this->buildings[buildingID].tribeID].uid
                    == this->buildings[buildingID].tribeUID) {
                DAT_AICState.aiRegisterTribeAndAssignTarget(
                    this->buildings[buildingID].tribeID, this->buildings[buildingID].tribeUID);
            }
            if (this->buildings[buildingID].buildingType == BT_OXTETHER) {
                DAT_UnitsState.removeUnitFromItsTribe(this->buildings[buildingID].oxTetherRelatedUnitID,
                    this->buildings[buildingID].oxTetherRelatedUnitUID);
            } else if (this->buildings[buildingID].buildingType == BT_CATHEDRAL) {
                DAT_GameState.mapAndTime.wasCathedralDestroyed = 1;
            }
            this->spawnDemolitionSmokeForBuilding(buildingID);
            DAT_TileMapState.clearBuildingFromTerrain(buildingID);
            DAT_GameState.updatePrimaryBuildingPlayerDataReferences(buildingID);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Building), 0, &this->buildings[buildingID]);
        }

    }
}
}
