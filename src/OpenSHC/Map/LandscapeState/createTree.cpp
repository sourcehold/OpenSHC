#include "../../Map.func.hpp"
#include "../LandscapeState.func.hpp"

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
        undefined2 uVar1;
        undefined4 uVar3;
        int uVar4;
        uint _tile;
        /*
         ***   Find a free tree slot   ***
         */
        int _treeID;
        for (_treeID = 1; _treeID < 2000; _treeID++) {
            if (!this->trees[_treeID].state) {
                break;
            }
            if (_treeID >= 1999) {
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
        DAT_GameCore::instance.uniqueGameObjectTracker = DAT_GameCore::instance.uniqueGameObjectTracker + 1;
        /*
         ***   Set initial state of tree   ***
         */
        switch (treeType) {
        case (TreeType)16:
        case (TreeType)17:
        case (TreeType)18:
        case (TreeType)19:
            this->trees[_treeID].state = 4;
            break;
        default:
            this->trees[_treeID].state = 1;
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
        this->trees[_treeID].microX = (ushort)x * 8 + 3;
        this->trees[_treeID].microY = (ushort)y * 8 + 3;
        _tile = this->trees[_treeID].tile;
        this->trees[_treeID].rng1 = DAT_TileMapState::instance.RandomLayer[_tile] & 0x7ff;
        this->trees[_treeID].param_6 = (short)param_6;
        this->trees[_treeID].appleTreeColorVariation = stageRelatedValue;
        this->trees[_treeID].treeTypeBasedValue1
            = (short)DAT_OrganismDefinedData::instance.TreeTypeBasedValueMapping[treeType];
        uVar1 = (undefined2)DAT_OrganismDefinedData::instance.TreeRelated1[treeType][stage];
        this->trees[_treeID].stageRelated4 = uVar1;
        this->trees[_treeID].treeAdultHoodStageRelatedVisual3 = uVar1;
        uVar1 = (undefined2)DAT_OrganismDefinedData::instance.TreeRelated2[treeType][stage];
        this->trees[_treeID].stageRelated2 = uVar1;
        this->trees[_treeID].stageRelated1 = uVar1;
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
        /*
         ***   Set tree type dependent values   ***
         */
        switch (treeType) {
        case ((TreeType)1):
            uVar4 = this->trees[_treeID].rng1 & 0xf;
            this->trees[_treeID].appleTreeColorVariation = uVar4;
            if (uVar4 >= 15) {
                this->trees[_treeID].appleTreeColorVariation = 4;
                break;
            }
            if (uVar4 >= 13) {
                this->trees[_treeID].appleTreeColorVariation = 6;
                break;
            }
            if (uVar4 >= 11) {
                this->trees[_treeID].appleTreeColorVariation = 1;
                break;
            }
            if (uVar4 <= 8) {
                break;
            }
            goto noColourVariation;
        case ((TreeType)2):
            uVar4 = this->trees[_treeID].rng1 & 0xf;
            this->trees[_treeID].appleTreeColorVariation = uVar4;
            if (8 < uVar4) {
                this->trees[_treeID].appleTreeColorVariation = 8;
            }
            break;
        case ((TreeType)3):
            this->trees[_treeID].appleTreeColorVariation = _treeID % 9;
            break;
        case ((TreeType)4):
            uVar4 = this->trees[_treeID].rng1 & 0xf;
            this->trees[_treeID].appleTreeColorVariation = uVar4;
            if (uVar4 >= 15) {
                this->trees[_treeID].appleTreeColorVariation = 4;
            } else if (uVar4 >= 13) {
                this->trees[_treeID].appleTreeColorVariation = 6;
            } else if (uVar4 >= 11) {
                this->trees[_treeID].appleTreeColorVariation = 1;
            } else if (uVar4 > 8) {
                this->trees[_treeID].appleTreeColorVariation = 0;
            }
            if (this->trees[_treeID].appleTreeColorVariation <= 8) {
                break;
            }
            goto noColourVariation;
        case ((TreeType)6):
            this->trees[_treeID].appleTreeColorVariation = 3;
            this->trees[_treeID].stage = 4;
            break;
        case ((TreeType)7):
            this->trees[_treeID].appleTreeColorVariation = 4;
            this->trees[_treeID].stage = 4;
            break;
        case ((TreeType)8):
            this->trees[_treeID].appleTreeColorVariation = 7;
            this->trees[_treeID].stage = 4;
            break;
        case ((TreeType)9):
            this->trees[_treeID].appleTreeColorVariation = 8;
            this->trees[_treeID].stage = 4;
            break;
        case ((TreeType)5):
        case ((TreeType)10):
        case ((TreeType)0x10):
        case ((TreeType)0x11):
        case ((TreeType)0x12):
        case ((TreeType)0x13):
            this->trees[_treeID].stage = 4;
        noColourVariation:
            this->trees[_treeID].appleTreeColorVariation = 0;
            break;
        }
        uVar3 = this->field_0x0;
        this->field_0x0 = 0;
        /*
         ***   Update the tree state   ***
         */
        (*DAT_OrganismDefinedData::instance.UpdateTree[(short)this->trees[_treeID].treeType])();
        this->field_0x0 = uVar3;
        return _treeID;
    }

}
}
