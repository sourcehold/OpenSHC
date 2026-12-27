#include "../TileMapState.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FC1F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FBE70
    BOOLEnum TileMapState::isTileSuitableForBrushPlacement(int tile, uint x, uint y)
    {
        byte height = this->HeightLayer[tile];
        uint neighbourY = y - 1;
        if (DAT_ViewportRenderState.xyAreValid(x, neighbourY)
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y - 1].addXgetTile + x]) > 0) {
            return TRUE;
        }
        uint neighbourX = x + 1;
        if (DAT_ViewportRenderState.xyAreValid(neighbourX, neighbourY)
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y - 1].addXgetTile + x + 1]) > 0) {
            return TRUE;
        }
        neighbourX = x + 1;
        if (DAT_ViewportRenderState.xyAreValid(neighbourX, y)
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x + 1]) > 0) {
            return TRUE;
        }
        neighbourY = y + 1;
        if (DAT_ViewportRenderState.xyAreValid(neighbourX, neighbourY)
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y + 1].addXgetTile + x + 1]) > 0) {
            return TRUE;
        }
        if (DAT_ViewportRenderState.xyAreValid(x, neighbourY)
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y + 1].addXgetTile + x]) > 0) {
            return TRUE;
        }
        neighbourX = x - 1;
        if (DAT_ViewportRenderState.xyAreValid(neighbourX, neighbourY)
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y + 1].addXgetTile + x - 1]) > 0) {
            return TRUE;
        }
        neighbourX = x - 1;
        if (DAT_ViewportRenderState.xyAreValid(neighbourX, y)
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x - 1]) > 0) {
            return TRUE;
        }

        if (DAT_ViewportRenderState.xyAreValid(neighbourX, y - 1) != FALSE
            && (height - this->HeightLayer[DAT_ViewportRenderState.translationMatrix[y - 1].addXgetTile + x - 1]) > 0) {
            return TRUE;
        }
        return FALSE;
    }

}
}
