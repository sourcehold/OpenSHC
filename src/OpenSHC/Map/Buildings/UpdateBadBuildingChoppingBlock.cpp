#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419360
    // FUNCTION: STRONGHOLDCRUSADER 0x00419370
    void Buildings::UpdateBadBuildingChoppingBlock()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderColorPlayerID = 0;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag
                = DAT_GameState.playerDataArray[owner].fearFactorLevel <= -4;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                = (char)DAT_BuildingDefinedData.BadBuildingChoppingBlockAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 1;
            }
        }
    }

}
}
