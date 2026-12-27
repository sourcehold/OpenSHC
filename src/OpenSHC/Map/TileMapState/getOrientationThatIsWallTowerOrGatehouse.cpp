#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F8ED0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F8B50
    CardinalDirection TileMapState::getOrientationThatIsWallTowerOrGatehouse(uint x, uint y)
    {
        if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
            return OpenSHC::Map::Enums::CD_UNSPECIFIED;
        }

        int rowTile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        for (int index = 0; index < countof(DAT_TerrainDefinedData.SomeOrientationOrderArray); index++) {
            CardinalDirection const orientation = DAT_TerrainDefinedData.SomeOrientationOrderArray[index];
            int neighbour = this->directionTranslationMatrix[y][orientation] + rowTile;
            if ((this->LogicLayer[neighbour] & L_WALL_OR_GATEHOUSE) != 0
                && (this->LogicLayer[neighbour] & (L_STOCKPILE | L_CRENEL_MERLON)) == 0) {
                return orientation;
            }
        }
        return OpenSHC::Map::Enums::CD_UNSPECIFIED;
    }

}
}
