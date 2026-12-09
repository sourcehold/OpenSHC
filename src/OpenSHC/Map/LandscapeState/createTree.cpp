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
    int LandscapeState::createTree(undefined4 x, undefined4 y, TreeType treeType, undefined4 size,
        int stageRelatedValue, undefined4 param_6, int stage)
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
        this->trees[_treeID].xPosition = (ushort)x;
        this->trees[_treeID].treeType = (TreeTypeShort)treeType;
        this->trees[_treeID].size = (short)size;
        this->trees[_treeID].yPosition = (ushort)y;
        this->trees[_treeID].tile
            = (int)(short)(ushort)x + DAT_ViewportRenderState::instance.translationMatrix[(short)(ushort)y].addXgetTile;
        // 8 micro units per tile, 3 is near the centre
        this->trees[_treeID].microX = (ushort)x * 8 + 3;
        this->trees[_treeID].microY = (ushort)y * 8 + 3;
        uint const _tile = this->trees[_treeID].tile;
        this->trees[_treeID].rng1 = DAT_TileMapState::instance.RandomLayer[_tile] & 0x7ff;
        this->trees[_treeID].param_6 = (short)param_6;
        this->trees[_treeID].appleTreeColorVariation = stageRelatedValue;
        this->trees[_treeID].treeTypeBasedValue1
            = (short)DAT_OrganismDefinedData::instance.TreeTypeBasedValueMapping[treeType];
        undefined2 const stageVisual = (undefined2)DAT_OrganismDefinedData::instance.TreeRelated1[treeType][stage];
        this->trees[_treeID].stageRelated4 = stageVisual;
        this->trees[_treeID].treeAdultHoodStageRelatedVisual3 = stageVisual;
        undefined2 const stageValue = (undefined2)DAT_OrganismDefinedData::instance.TreeRelated2[treeType][stage];
        this->trees[_treeID].stageRelated2 = stageValue;
        this->trees[_treeID].stageRelated1 = stageValue;
        this->trees[_treeID].gmOriginX = (short)DAT_TextureRenderCoreObject::instance
                                             .gmFileHeaderColorpaletteArray[this->trees[_treeID].treeTypeBasedValue1]
                                             .originX;
        this->trees[_treeID].gmOriginY = (short)DAT_TextureRenderCoreObject::instance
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
                break;
            }
            if (colourVariation >= 13) {
                this->trees[_treeID].appleTreeColorVariation = 6;
                break;
            }
            if (colourVariation >= 11) {
                this->trees[_treeID].appleTreeColorVariation = 1;
                break;
            }
            if (colourVariation <= 8) {
                break;
            }
            goto noColourVariation;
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
            if (this->trees[_treeID].appleTreeColorVariation <= 8) {
                break;
            }
            goto noColourVariation;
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
        // the olive and cherry cases jump into this reset as in the original, where the two blocks are shared
        noColourVariation:
            this->trees[_treeID].appleTreeColorVariation = 0;
            break;
        }
        undefined4 const savedField0 = this->field_0x0;
        this->field_0x0 = 0;
        /*
         ***   Update the tree state   ***
         */
        (*DAT_OrganismDefinedData::instance.UpdateTree[(short)this->trees[_treeID].treeType])();
        this->field_0x0 = savedField0;
        return _treeID;
    }

}
}
