#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/Trees/TreeStateEnum.hpp"
#include "OpenSHC/Map/Trees/TreeTypeShort.hpp"

#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    using Map::Trees::TreeTypeShort;

    // FUNCTION: STRONGHOLDCRUSADER 0x004F1CE0
    int LandscapeState::createTree(
        int x, int y, TreeType treeType, short size, int stageRelatedValue, short param_6, int stage)
    {
        /*
         ***   Find a free tree slot   ***
         */
        int _treeID = 1;
        for (; _treeID < countof(this->trees); _treeID++) {
            if (!this->trees[_treeID].state) {
                break;
            }
            if (_treeID >= countof(this->trees) - 1) {
                return 0;
            }
        }
        /*
         ***   Increment the max tree count on this map   ***
         */
        if (_treeID >= this->maxTreeCount) {
            this->maxTreeCount = _treeID + 1;
        }
        /*
         ***   Assign uid to tree   ***
         */
        this->trees[_treeID].uid = DAT_GameCore::instance.uniqueGameObjectTracker;
        DAT_GameCore::instance.uniqueGameObjectTracker++;
        /*
         ***   Set initial state of tree   ***
         */
        switch (treeType) {
        case Map::Trees::TT_SHRUB_PIPE_CACTUS:
        case Map::Trees::TT_SHRUB_SUCCULENT:
        case Map::Trees::TT_SHRUB_CYCAD:
        case Map::Trees::TT_SHRUB_PRICKLYPEAR:
            this->trees[_treeID].state = Map::Trees::TSE_STATIC;
            break;
        default:
            this->trees[_treeID].state = Map::Trees::TSE_SPAWNED;
        }
        /*
         ***   Set (initial) values for tree   ***
         */
        this->trees[_treeID].xPosition = x;
        this->trees[_treeID].treeType = treeType;
        this->trees[_treeID].size = size;
        this->trees[_treeID].yPosition = y;
        // x and y are tile coordinates in a word: the original sign-extends the low word for the tile index
        this->trees[_treeID].tile
            = (short)x + DAT_ViewportRenderState::instance.translationMatrix[(short)y].addXgetTile;
        // 8 micro units per tile, 3 is near the centre
        this->trees[_treeID].microX = x * 8 + 3;
        this->trees[_treeID].microY = y * 8 + 3;
        uint const _tile = this->trees[_treeID].tile;
        this->trees[_treeID].rng1 = DAT_TileMapState::instance.RandomLayer[_tile] & 0x7ff;
        this->trees[_treeID].param_6 = param_6;
        this->trees[_treeID].appleTreeColorVariation = stageRelatedValue;
        this->trees[_treeID].treeTypeBasedValue1
            = DAT_OrganismDefinedData::instance.TreeTypeBasedValueMapping[treeType];
        short const stageVisual = DAT_OrganismDefinedData::instance.TreeRelated1[treeType][stage];
        this->trees[_treeID].stageRelated4 = stageVisual;
        this->trees[_treeID].treeAdultHoodStageRelatedVisual3 = stageVisual;
        short const stageValue = DAT_OrganismDefinedData::instance.TreeRelated2[treeType][stage];
        this->trees[_treeID].stageRelated2 = stageValue;
        this->trees[_treeID].stageRelated1 = stageValue;
        this->trees[_treeID].gmOriginX = DAT_TextureRenderCoreObject::instance
                                             .gmFileHeaderColorpaletteArray[this->trees[_treeID].treeTypeBasedValue1]
                                             .originX;
        this->trees[_treeID].gmOriginY = DAT_TextureRenderCoreObject::instance
                                             .gmFileHeaderColorpaletteArray[this->trees[_treeID].treeTypeBasedValue1]
                                             .originY;
        this->trees[_treeID].treeTypeRelated2 = DAT_OrganismDefinedData::instance.field_0x854[treeType];
        this->trees[_treeID].zero = 0;
        this->trees[_treeID].animationFrameIndex = DAT_TileMapState::instance.RandomLayer[_tile] & 0x1f;
        this->trees[_treeID].one = 1;
        this->trees[_treeID].stage = stage;
        this->trees[_treeID].stageTracker = DAT_OrganismDefinedData::instance.TreeStageLevels[treeType][stage];
        DAT_CurrentTreeID::instance = _treeID;
        int colourVariation;
        /*
         ***   Set tree type dependent values   ***
         */
        // shrubs start at stage 4, the last growth stage
        switch (treeType) {
        case Map::Trees::TT_TREE_OLIVE:
            colourVariation = this->trees[_treeID].rng1 & 0xf;
            this->trees[_treeID].appleTreeColorVariation = colourVariation;
            if (colourVariation >= 15) {
                this->trees[_treeID].appleTreeColorVariation = 4;
            } else if (colourVariation >= 13) {
                this->trees[_treeID].appleTreeColorVariation = 6;
            } else if (colourVariation >= 11) {
                this->trees[_treeID].appleTreeColorVariation = 1;
            } else if (colourVariation > 8) {
                this->trees[_treeID].appleTreeColorVariation = 0;
            }
            break;
        case Map::Trees::TT_TREE_DATE:
            colourVariation = this->trees[_treeID].rng1 & 0xf;
            this->trees[_treeID].appleTreeColorVariation = colourVariation;
            if (colourVariation > 8) {
                this->trees[_treeID].appleTreeColorVariation = 8;
            }
            break;
        case Map::Trees::TT_TREE_COCONUT:
            this->trees[_treeID].appleTreeColorVariation = _treeID % 9;
            break;
        case Map::Trees::TT_TREE_CHERRY:
            colourVariation = this->trees[_treeID].rng1 & 0xf;
            this->trees[_treeID].appleTreeColorVariation = colourVariation;
            if (colourVariation >= 15) {
                this->trees[_treeID].appleTreeColorVariation = 4;
            } else if (colourVariation >= 13) {
                this->trees[_treeID].appleTreeColorVariation = 6;
            } else if (colourVariation >= 11) {
                this->trees[_treeID].appleTreeColorVariation = 1;
            } else if (colourVariation > 8) {
                this->trees[_treeID].appleTreeColorVariation = 0;
            }
            // the original reads the value back and clears it again above 8, which cannot happen here; without
            // this check the case loses 21 instructions (quick_diff 0.995 -> 0.935)
            if (this->trees[_treeID].appleTreeColorVariation <= 8) {
                break;
            }
            this->trees[_treeID].appleTreeColorVariation = 0;
            break;
        case Map::Trees::TT_SHRUB_NEEDLE_PALM_B:
            this->trees[_treeID].appleTreeColorVariation = 3;
            this->trees[_treeID].stage = 4;
            break;
        case Map::Trees::TT_SHRUB_NEEDLE_PALM_C:
            this->trees[_treeID].appleTreeColorVariation = 4;
            this->trees[_treeID].stage = 4;
            break;
        case Map::Trees::TT_SHRUB_NEEDLE_PALM_D:
            this->trees[_treeID].appleTreeColorVariation = 7;
            this->trees[_treeID].stage = 4;
            break;
        case Map::Trees::TT_SHRUB_NEEDLE_PALM_E:
            this->trees[_treeID].appleTreeColorVariation = 8;
            this->trees[_treeID].stage = 4;
            break;
        case Map::Trees::TT_SHRUB_NEEDLE_PALM_A:
        case Map::Trees::TT_SHRUB_PYGMY_A:
        case Map::Trees::TT_SHRUB_PIPE_CACTUS:
        case Map::Trees::TT_SHRUB_SUCCULENT:
        case Map::Trees::TT_SHRUB_CYCAD:
        case Map::Trees::TT_SHRUB_PRICKLYPEAR:
            this->trees[_treeID].stage = 4;
            this->trees[_treeID].appleTreeColorVariation = 0;
            break;
        }
        undefined4 const savedField0 = this->field_0x0;
        this->field_0x0 = 0;
        /*
         ***   Update the tree state   ***
         */
        (*DAT_OrganismDefinedData::instance.UpdateTree[this->trees[_treeID].treeType])();
        this->field_0x0 = savedField0;
        return _treeID;
    }

}
}
