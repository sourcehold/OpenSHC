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

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00418F70
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00418F70
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00418F80
    // FUNCTION: STRONGHOLDCRUSADER 0x00418F90
    void Buildings::UpdateBadBuildingBurningStake()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderColorPlayerID = 0;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int buildingID = DAT_CurrentBuildingID;
        // assignment via a local stack pointer is required for 100% match
        int* displayOwnerFlagPtr = &DAT_BuildingsState.buildings[buildingID].displayOwnerFlag;
        *displayOwnerFlagPtr = 0;
        DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(buildingID, 1);
        int const fear = DAT_GameState.playerDataArray[owner].fearFactorLevel;
        DAT_BuildingsState.buildings[buildingID].renderAnimation = fear <= -5;
        if (fear <= -5) {
            DAT_BuildingsState.buildings[buildingID].animationFrame
                = (char)DAT_BuildingDefinedData
                      .BadBuildingBurningStakeAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
        }
        if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 0) {
            DAT_BuildingsState.buildings[buildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        }
        if (DAT_BuildingsState.buildings[buildingID].animationActive == 0
            || DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU
            || DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_BURNINGSTAKE
            || buildingID != DAT_BuildingsState.menuSelectedBuildingID) {
            return;
        }
        if (DAT_BuildingsState.buildings[buildingID].animationIndex == 47) {
            DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                DAT_BuildingsState.buildings[buildingID].y, OpenSHC::DE::SHCDE::FX_WITCH_BURN);
            buildingID = DAT_CurrentBuildingID;
        }
        if (DAT_BuildingsState.buildings[buildingID].animationIndex == 49) {
            DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                DAT_BuildingsState.buildings[buildingID].y, OpenSHC::DE::SHCDE::FX_WITCH_SCREAM);
        }
    }

}
}
