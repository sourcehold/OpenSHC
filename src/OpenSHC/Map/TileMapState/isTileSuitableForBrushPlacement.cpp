#include "../TileMapState.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004FBE70
    BOOLEnum TileMapState::isTileSuitableForBrushPlacement(int tile, uint x, uint y)
    {
        byte height = this->HeightLayer[tile];
        uint neighbourY = y - 1;
        if (x <= MC_MAP_XY_LIMIT_INCLUSIVE && neighbourY <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[neighbourY * MC_MAP_XY_LIMIT + x] != 0
            && (height - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y - 1].addXgetTile + x])
                > 0) {
            return TRUE;
        }
        uint neighbourX = x + 1;
        if (neighbourX <= MC_MAP_XY_LIMIT_INCLUSIVE && neighbourY <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[neighbourY * MC_MAP_XY_LIMIT + neighbourX]
                != 0
            && (height
                   - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y - 1].addXgetTile + x + 1])
                > 0) {
            return TRUE;
        }
        neighbourX = x + 1;
        if (neighbourX <= MC_MAP_XY_LIMIT_INCLUSIVE && y <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + neighbourX] != 0
            && (height - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x + 1])
                > 0) {
            return TRUE;
        }
        neighbourY = y + 1;
        if (neighbourX <= MC_MAP_XY_LIMIT_INCLUSIVE && neighbourY <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[neighbourY * MC_MAP_XY_LIMIT + neighbourX]
                != 0
            && (height
                   - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y + 1].addXgetTile + x + 1])
                > 0) {
            return TRUE;
        }
        if (x <= MC_MAP_XY_LIMIT_INCLUSIVE && neighbourY <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[neighbourY * MC_MAP_XY_LIMIT + x] != 0
            && (height - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y + 1].addXgetTile + x])
                > 0) {
            return TRUE;
        }
        neighbourX = x - 1;
        if (neighbourX <= MC_MAP_XY_LIMIT_INCLUSIVE && neighbourY <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[neighbourY * MC_MAP_XY_LIMIT + neighbourX]
                != 0
            && (height
                   - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y + 1].addXgetTile + x - 1])
                > 0) {
            return TRUE;
        }
        neighbourX = x - 1;
        if (neighbourX <= MC_MAP_XY_LIMIT_INCLUSIVE && y <= MC_MAP_XY_LIMIT_INCLUSIVE
            && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + neighbourX] != 0
            && (height - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x - 1])
                > 0) {
            return TRUE;
        }

        if (MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid, DAT_ViewportRenderState::ptr)(
                neighbourX, y - 1)
                != FALSE
            && (height
                   - this->HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[y - 1].addXgetTile + x - 1])
                > 0) {
            return TRUE;
        }
        return FALSE;
    }

}
}
