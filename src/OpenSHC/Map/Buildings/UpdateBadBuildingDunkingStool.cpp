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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419410
    // FUNCTION: STRONGHOLDCRUSADER 0x00419420
    void Buildings::UpdateBadBuildingDunkingStool()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderColorPlayerID = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(DAT_CurrentBuildingID, 1);
        if (DAT_GameState.playerDataArray[owner].fearFactorLevel <= -5) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
            = (char)DAT_BuildingDefinedData.BadBuildingDunkingStoolAnimationFrames
                  [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
            && DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU
            && DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_DUNKINGSTOOL
            && DAT_CurrentBuildingID == DAT_BuildingsState.menuSelectedBuildingID) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 4) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_WH_DUNK);
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 34) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_WH_BREATH1);
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 72) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_WH_BREATH2);
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 104) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_WH_LIFT);
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }
    }

}
}
