#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F8930
    // FUNCTION: STRONGHOLDCRUSADER 0x004F85B0
    BOOLEnum TileMapState::isTileEnclosedByWallsOrGates(int tile, int y)
    {
        int offset = this->directionTranslationMatrix[y][OpenSHC::Map::Enums::CD_NORTH] + tile;
        if ((this->LogicLayer[offset] & L_WALL_OR_GATEHOUSE) != 0
            && (this->LogicLayer[offset] & (L_STOCKPILE | L_CRENEL)) == 0) {
            return TRUE;
        }
        offset = this->directionTranslationMatrix[y][OpenSHC::Map::Enums::CD_SOUTH] + tile;
        if ((this->LogicLayer[offset] & L_WALL_OR_GATEHOUSE) != 0
            && (this->LogicLayer[offset] & (L_STOCKPILE | L_CRENEL)) == 0) {
            return TRUE;
        }
        offset = this->directionTranslationMatrix[y][OpenSHC::Map::Enums::CD_EAST] + tile;
        if ((this->LogicLayer[offset] & L_WALL_OR_GATEHOUSE) != 0
            && (this->LogicLayer[offset] & (L_STOCKPILE | L_CRENEL)) == 0) {
            return TRUE;
        }
        offset = this->directionTranslationMatrix[y][OpenSHC::Map::Enums::CD_WEST] + tile;
        if ((this->LogicLayer[offset] & L_WALL_OR_GATEHOUSE) != 0
            && (this->LogicLayer[offset] & (L_STOCKPILE | L_CRENEL)) == 0) {
            return TRUE;
        }
        return FALSE;
    }

}
}
