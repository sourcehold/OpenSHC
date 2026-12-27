#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004186F0
    // FUNCTION: STRONGHOLDCRUSADER 0x00418640
    void Buildings::UpdateBadBuildingStocks()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        // assignment via a local stack pointer is required for a closer match
        int* playerColorUnkPtr = &DAT_BuildingsState.buildings[buildingID].renderColorPlayerID;
        *playerColorUnkPtr = 0;
        DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(buildingID, 1);
        // assignment via a local stack pointer is required for a closer match
        short* renderAnimationPtr = &DAT_BuildingsState.buildings[buildingID].renderAnimation;
        *renderAnimationPtr = DAT_GameState.playerDataArray[owner].fearFactorLevel <= -2;
        DAT_BuildingsState.buildings[buildingID].animationFrame
            = (char)DAT_BuildingDefinedData
                  .BadBuildingStocksAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
        if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 0) {
            DAT_BuildingsState.buildings[buildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        }
        if (DAT_BuildingsState.buildings[buildingID].animationActive != 0
            && DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU
            && DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_STOCKS
            && buildingID == DAT_BuildingsState.menuSelectedBuildingID
            && DAT_BuildingsState.buildings[buildingID].animationIndex == 5) {
            DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                DAT_BuildingsState.buildings[buildingID].y, OpenSHC::DE::SHCDE::FX_STOCKS);
        }
    }

}
}
