#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_MERLON;
    using OpenSHC::Map::LogicHelpers::L_LOW_WALL;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
    using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_TREE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::MD_SEA_EDGES;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005076D0
    // FUNCTION: STRONGHOLDCRUSADER 0x00507350
    void TileMapState::resetTileAndClearMoat(int tile)
    {
        int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
        int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
        this->LogicLayer[tile]
            &= ~(L_PLAIN2_AND_PITCH | L_WALL_OR_GATEHOUSE | L_CRENEL | L_STAIRS | L_LOW_WALL | L_CRENEL_MERLON);
        this->HeightLayer[tile] = DAT_TileMapState.DefaultHeightLayer[tile];
        this->DamageLayer[tile] = 0;
        if ((this->LogicLayer[tile] & L_TREE) != 0) {
            int treeID = this->OrganismLayer[tile];
            if (treeID < countof(DAT_LandscapeState.trees)) {
                switch (DAT_LandscapeState.trees[treeID].treeType) {
                case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_A:
                case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_B:
                case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_C:
                case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_D:
                case OpenSHC::Map::Trees::TT_SHRUB_NEEDLE_PALM_E:
                case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_A:
                case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_B:
                case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_C:
                case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_D:
                case OpenSHC::Map::Trees::TT_SHRUB_PYGMY_E:
                case OpenSHC::Map::Trees::TT_SHRUB_PIPE_CACTUS:
                case OpenSHC::Map::Trees::TT_SHRUB_SUCCULENT:
                case OpenSHC::Map::Trees::TT_SHRUB_CYCAD:
                case OpenSHC::Map::Trees::TT_SHRUB_PRICKLYPEAR:
                    DAT_LandscapeState.trees[treeID].state = 3;
                }
            }
        }
        if ((this->LogicLayer[tile] & (L_MOAT | L_MOAT_DUG_OR_PLANNED)) != 0) {
            this->clearMoatDataAtTile(x, y);
            this->LogicLayer[tile] &= ~(L_MOAT | L_MOAT_DUG_OR_PLANNED);
        }
        this->MiscDisplayLayer[tile] &= ~MD_SEA_EDGES;
    }

}
}
