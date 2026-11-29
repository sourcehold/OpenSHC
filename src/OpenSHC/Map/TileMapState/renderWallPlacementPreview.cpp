#include "../TileMapState.func.hpp"

#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Rocks/Enums/EditorRockType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;

    // FUNCTION: STRONGHOLDCRUSADER 0x004FB9E0
    void TileMapState::renderWallPlacementPreview(uint x, uint y, short rockKind)
    {
        int variationStep = 0;
        int base = 0;
        int size = 0;
        int index = 0;
        if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE
            || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
            return;
        }
        this->buildingPlacementFail = FALSE;
        if (rockKind == 0) {
            size = 1;
            base = 529;
        } else if (rockKind == 1) {
            size = 1;
            base = 533;
        } else if (rockKind == 2) {
            size = 1;
            base = 537;
        } else if (rockKind == 3) {
            size = 1;
            base = 541;
        } else if (rockKind == 4) {
            size = 2;
            base = 465;
        } else if (rockKind == 5) {
            size = 2;
            base = 481;
        } else if (rockKind == 6) {
            size = 2;
            base = 497;
        } else if (rockKind == 7) {
            size = 2;
            base = 513;
        } else if (rockKind == 8) {
            size = 3;
            base = 321;
        } else if (rockKind == 9) {
            size = 3;
            base = 357;
        } else if (rockKind == 10) {
            size = 3;
            base = 393;
        } else if (rockKind == 11) {
            size = 3;
            base = 429;
        } else if (rockKind == 12) {
            base = 65;
            size = 4;
        } else if (rockKind == 13) {
            base = 129;
            size = 4;
        } else if (rockKind == 14) {
            base = 193;
            size = 4;
        } else if (rockKind == 15) {
            base = 257;
            size = 4;
        }

        int rotation = this->rockOrientation + this->mapOrientation;
        if (this->editorRockType == OpenSHC::Map::Rocks::Enums::ERT_BIGROCK5) {
            rotation = this->mapOrientation;
        }
        if (rotation >= OpenSHC::Map::Enums::MO_UPPER_LIMIT) {
            rotation -= OpenSHC::Map::Enums::MO_UPPER_LIMIT;
        }
        variationStep = rotation / 2 * size * size;

        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, size);
            int tile = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile;
            tile += this->buildingX + x;
            uint const logic = this->LogicLayer[tile];
            if ((logic & (L_BORDER | L_BORDER_EDGE)) != 0) {
                return;
            }
            if ((logic & L_BUILDING) != 0) {
                return;
            }
            if (this->OrganismLayer[tile] != 0) {
                return;
            }
            index++;
        } while (index < this->constructionTileCount);

        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, size);
            this->ConstructionGFXLayer[DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y]
                                           .addXgetTile
                + this->buildingX + x] = this->buildingOrientedPartIndex
                + GMFirstPictureIndex::instance[OpenSHC::DE::SHCDE::GM_ROCKS] + variationStep + base - 1;
            index++;
        } while (index < this->constructionTileCount);
    }

}
}
