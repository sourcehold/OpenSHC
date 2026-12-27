#include "../Buildings.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004240E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004240D0
    void Buildings::UpdateWoodGate1()
    {
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int variation = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation;
        DAT_BuildingsState.updateGateDrawBridgeOpenCloseLogic();
        if (DAT_TileMapState.mapOrientation == 2 || DAT_TileMapState.mapOrientation == 6) {
            variation += 1;
        }
        if (variation > 81) {
            variation = 80;
        }
        int const buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[buildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[buildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite1 = 0;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite2 = 0;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite3 = 0;
        DAT_BuildingsState.buildings[buildingID].extraAnimationSprite4 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage1 = 0;
        DAT_BuildingsState.buildings[buildingID].extraOverlayImage2 = 0;
        if (variation == 80) {
            DAT_BuildingsState.buildings[buildingID].extraAnimationSprite1 = 40;
            DAT_BuildingsState.buildings[buildingID].extraAnimationSprite3 = 9;
        } else {
            DAT_BuildingsState.buildings[buildingID].extraAnimationSprite2 = 41;
            DAT_BuildingsState.buildings[buildingID].extraAnimationSprite4 = 10;
        }
        if (DAT_BuildingsState.buildings[buildingID].gatePhase == OpenSHC::Map::Buildings::Enums::GP_OPEN) {
            if (DAT_BuildingsState.buildings[buildingID].gateCommand == OpenSHC::Map::Buildings::Enums::GC_CLOSE) {
                DAT_BuildingsState.buildings[buildingID].gatePhase = OpenSHC::Map::Buildings::Enums::GP_CLOSED;
                DAT_PathFindingState.updateGatePassagePathLinkage(buildingID);
            }
            return;
        }
        if (DAT_BuildingsState.buildings[buildingID].gatePhase != OpenSHC::Map::Buildings::Enums::GP_CLOSED) {
            return;
        }
        if (DAT_BuildingsState.buildings[buildingID].gateCommand == OpenSHC::Map::Buildings::Enums::GC_OPEN) {
            DAT_BuildingsState.buildings[buildingID].gatePhase = OpenSHC::Map::Buildings::Enums::GP_OPEN;
            DAT_PathFindingState.updateGatePassagePathLinkage(buildingID);
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
        if (variation == 80) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 6;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = 8;
        }
    }

}
}
