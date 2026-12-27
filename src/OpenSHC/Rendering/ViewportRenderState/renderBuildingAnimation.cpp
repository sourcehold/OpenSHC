#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/ViewportConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E3C00
    // FUNCTION: STRONGHOLDCRUSADER 0x004E3870
    void ViewportRenderState::renderBuildingAnimation(
        int buildingID, int screenX, int screenY, int tile, BOOLEnum clipToBuilding)
    {
        if (DAT_BuildingsState.buildings[buildingID].renderAnimation == 0) {
            return;
        }
        if (DAT_BuildingsState.buildings[buildingID].animationFrame == 0) {
            return;
        }
        if (DAT_TileMapState.disableElevationRendering) {
            return;
        }
        if (DAT_BuildingsState.buildings[buildingID].drawBridgeState1 != 0) {
            return;
        }

        if (clipToBuilding) {
            DAT_TextureRenderCoreObject.saveMapSurfaceHeightRange();
            DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                screenY - 39 < 0 ? 0 : screenY - 39, Enums::VC_MAP_SURFACE_HEIGHT);
        }

        DAT_RenderedUnitOwner = DAT_BuildingsState.buildings[buildingID].renderColorPlayerID;
        DAT_CurrentlyRenderedSpriteID = DAT_BuildingsState.buildings[buildingID].spriteID2;
        if (DAT_BuildingsState.buildings[buildingID].renderBlendStrength != 0) {
            DAT_TextureRenderCoreObject.renderGMWithBlending((OpenSHC::IO::Graphics::GmID)DAT_CurrentlyRenderedSpriteID,
                DAT_BuildingsState.buildings[buildingID].animationFrame,
                DAT_BuildingsState.buildings[buildingID].spriteOffetX + screenX,
                DAT_BuildingsState.buildings[buildingID].spriteOffetY + screenY,
                DAT_BuildingsState.buildings[buildingID].renderBlendStrength);
        } else {
            DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)DAT_CurrentlyRenderedSpriteID,
                DAT_BuildingsState.buildings[buildingID].animationFrame,
                DAT_BuildingsState.buildings[buildingID].spriteOffetX + screenX,
                DAT_BuildingsState.buildings[buildingID].spriteOffetY + screenY);
        }
        if (clipToBuilding) {
            DAT_TextureRenderCoreObject.restoreMapSurfaceHeightRange();
        }
    }

}
}
