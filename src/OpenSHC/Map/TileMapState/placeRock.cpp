#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Rocks/Enums/RockType.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_BOULDERS;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_FORD;
    using OpenSHC::Map::LogicHelpers::L_IRON;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_OIL;
    using OpenSHC::Map::LogicHelpers::L_PEBBLES;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_UNNAMED_0x40;
    using OpenSHC::Map::Rocks::Enums::RockType;
    using OpenSHC::Map::Rocks::Enums::RT_1X1_A;
    using OpenSHC::Map::Rocks::Enums::RT_1X1_B;
    using OpenSHC::Map::Rocks::Enums::RT_1X1_C;
    using OpenSHC::Map::Rocks::Enums::RT_1X1_D;
    using OpenSHC::Map::Rocks::Enums::RT_2X2_A;
    using OpenSHC::Map::Rocks::Enums::RT_2X2_B;
    using OpenSHC::Map::Rocks::Enums::RT_2X2_C;
    using OpenSHC::Map::Rocks::Enums::RT_2X2_D;
    using OpenSHC::Map::Rocks::Enums::RT_3X3_A;
    using OpenSHC::Map::Rocks::Enums::RT_3X3_B;
    using OpenSHC::Map::Rocks::Enums::RT_3X3_C;
    using OpenSHC::Map::Rocks::Enums::RT_3X3_D;
    using OpenSHC::Map::Rocks::Enums::RT_4X4_A;
    using OpenSHC::Map::Rocks::Enums::RT_4X4_B;
    using OpenSHC::Map::Rocks::Enums::RT_4X4_C;
    using OpenSHC::Map::Rocks::Enums::RT_4X4_D;
    using OpenSHC::Map::Rocks::Enums::RT_NONE;

    // FUNCTION: STRONGHOLDCRUSADER 0x004FB4D0
    void TileMapState::placeRock(uint x, uint y, int kind)
    {
        RockType rockType = RT_NONE;
        int size = 1;
        if (x > 399) {
            return;
        }
        if (y > 399) {
            return;
        }
        if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * 400 + x] == 0) {
            return;
        }
        /* every rock kind has its own footprint size and rock type */
        if ((short)kind == 0) {
            rockType = RT_1X1_A;
        } else if ((short)kind == 1) {
            rockType = RT_1X1_B;
        } else if ((short)kind == 2) {
            rockType = RT_1X1_C;
        } else if ((short)kind == 3) {
            rockType = RT_1X1_D;
        } else if ((short)kind == 4) {
            size = 2;
            rockType = RT_2X2_A;
        } else if ((short)kind == 5) {
            size = 2;
            rockType = RT_2X2_B;
        } else if ((short)kind == 6) {
            size = 2;
            rockType = RT_2X2_C;
        } else if ((short)kind == 7) {
            size = 2;
            rockType = RT_2X2_D;
        } else if ((short)kind == 8) {
            size = 3;
            rockType = RT_3X3_A;
        } else if ((short)kind == 9) {
            size = 3;
            rockType = RT_3X3_B;
        } else if ((short)kind == 0xa) {
            size = 3;
            rockType = RT_3X3_C;
        } else if ((short)kind == 0xb) {
            size = 3;
            rockType = RT_3X3_D;
        } else if ((short)kind == 0xc) {
            rockType = RT_4X4_A;
            size = 4;
        } else if ((short)kind == 0xd) {
            rockType = RT_4X4_B;
            size = 4;
        } else if ((short)kind == 0xe) {
            rockType = RT_4X4_C;
            size = 4;
        } else if ((short)kind == 0xf) {
            rockType = RT_4X4_D;
            size = 4;
        }

        /* the original reuses the kind parameter to hold the lowest height under the footprint */
        kind = 1000;
        int highest = 0;
        int index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, size);
            int tile = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                return;
            }
            if ((this->LogicLayer[tile] & L_BUILDING) != 0) {
                return;
            }
            if (this->OrganismLayer[tile] != 0) {
                return;
            }
            if (this->HeightLayer[tile] > highest) {
                highest = this->HeightLayer[tile];
            }
            if (this->HeightLayer[tile] < (int)kind) {
                kind = this->HeightLayer[tile];
            }
            index++;
        } while (index < this->constructionTileCount);

        int height = (int)(highest - kind) / 2 + kind;
        int rockID = MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::createRock, DAT_LandscapeState::ptr)(
            x, y, rockType, size, this->rockOrientation);
        /* ... and again for the organism id the rock is stamped with */
        kind = rockID + 2000;
        index = 0;
        do {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getBuildingSizeIndexMappingData, this)(index, size);
            index++;
            int tile = DAT_ViewportRenderState::instance.translationMatrix[this->buildingY + y].addXgetTile
                + this->buildingX + x;
            this->HeightLayer[tile] = (byte)height;
            this->DefaultHeightLayer[tile] = (byte)height;
            this->LogicLayer[tile] = this->LogicLayer[tile]
                & ~(L_SEA | L_PLAIN2_AND_PITCH | L_UNNAMED_0x40 | L_BOULDERS | L_PEBBLES | L_IRON | L_RIVER | L_FORD
                    | L_MARSH | L_MOAT | L_OIL);
            this->Logic2Layer[tile] = 0;
            this->LogicLayer[tile] = this->LogicLayer[tile] | L_ROCKY;
            this->OrganismLayer[tile] = (short)kind;
        } while (index < this->constructionTileCount);
        MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
            DAT_PathFindingState::ptr)(9, x, y);
        DAT_PathFindingState::instance.toggleUpdateSeparateAreaTileMap = 1;
        this->forceUpdateMacroLayerFlag = 1;
    }

}
}
