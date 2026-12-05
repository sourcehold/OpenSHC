#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Trees/TreeStateEnum.hpp"
#include "OpenSHC/Map/Trees/TreeType.hpp"
#include "OpenSHC/Map/Trees/TreeTypeShort.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F3960
    void LandscapeState::updateTreeStage(uint treeID, uint stageSlot)
    {
        if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY) {
            if (DAT_GameCore::instance.isTimeHalted) {
                return;
            }
            if (MACRO_CALL(UI::DisplayElements_Func::GetIfDisplayElementStateNotZero)(
                    UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO)) {
                return;
            }
        }
        // updateTrees draws one random slot (0 to 63) every eighth tick; a tree only advances in its own slot
        if ((this->trees[treeID].rng1 & 0x3fU) != stageSlot) {
            return;
        }
        int const treeType = this->trees[treeID].treeType;
        // the shrubs and the apple tree do not advance their stage here
        if (treeType >= Trees::TT_SHRUB_NEEDLE_PALM_A && treeType <= Trees::TT_SHRUB_PRICKLYPEAR) {
            return;
        }
        if (this->trees[treeID].zeroUpTo2 != 0) {
            return;
        }
        if (this->trees[treeID].stageRelated1 < this->trees[treeID].stageRelated2) {
            return;
        }
        if (!this->field_0x4) {
            return;
        }
        if (DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
            return;
        }
        this->trees[treeID].stageTracker++;
        if (this->trees[treeID].stageTracker
            < DAT_OrganismDefinedData::instance.TreeStageLevels[treeType][this->trees[treeID].stage + 1]) {
            return;
        }
        this->trees[treeID].stage++;
        MACRO_CALL_MEMBER(Map::LandscapeState_Func::setTreeStageRelatedValues, this)(treeID, this->trees[treeID].stage);
        if (this->trees[treeID].stage >= 6) {
            this->trees[treeID].state = Trees::TSE_TO_BE_REMOVED;
            return;
        }
        if (this->trees[treeID].stage < 4) {
            return;
        }
        DAT_GameState::instance.mapAndTime.treeSpreadCounter++;
        if (DAT_GameState::instance.mapAndTime.treeSpreadCounter
            > DAT_GameState::instance.mapAndTime.treeSpreadInterval) {
            DAT_GameState::instance.mapAndTime.treeSpreadCounter = 0;
            this->trees[treeID].stage = 5;
            this->trees[treeID].stageTracker
                = DAT_OrganismDefinedData::instance.TreeStageLevels[this->trees[treeID].treeType][5];
            return;
        }
        // set the spread counter to the lowest value for the tree type
        this->trees[treeID].stageTracker
            = DAT_OrganismDefinedData::instance.TreeStageLevels[this->trees[treeID].treeType][3];
        this->trees[treeID].stage = 3;
        DAT_GameState::instance.mapAndTime.newOrganismsValue2++;
        if (!MACRO_CALL_MEMBER(Map::LandscapeState_Func::setupBabyTreeLocation, this)(
                treeID, this->trees[treeID].treeType, this->trees[treeID].xPosition, this->trees[treeID].yPosition)) {
            return;
        }
        int const size = MACRO_CALL_MEMBER(Map::LandscapeState_Func::getValueFrom0UpTo3ForTreeTypeAndTreeStage,
            DAT_LandscapeState::ptr)(this->trees[treeID].treeType, 0);
        int const newTreeID = MACRO_CALL_MEMBER(Map::LandscapeState_Func::createTree, DAT_LandscapeState::ptr)(
            DAT_PathFindingState::instance.ALG_ResultX, DAT_PathFindingState::instance.ALG_ResultY,
            (TreeType)this->trees[treeID].treeType, size, 0, 0, 0);
        DAT_TileMapState::instance.LogicLayer[DAT_PathFindingState::instance.ALG_ResultTile] |= LogicHelpers::L_TREE;
        DAT_TileMapState::instance.OrganismLayer[DAT_PathFindingState::instance.ALG_ResultTile] = newTreeID;
        MACRO_CALL_MEMBER(Map::TileMapState_Func::applyTreeBrushToLogicalLayer, DAT_TileMapState::ptr)(newTreeID, 0);
        MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::updatePathLinkagesInAllEightDirections,
            DAT_PathFindingState::ptr)(this->trees[newTreeID].yPosition, this->trees[newTreeID].tile);
        DAT_GameState::instance.mapAndTime.newOrganisms++;
        DAT_PathFindingState::instance.toggleUpdateSeparateAreaTileMap = TRUE;
    }

} // namespace Map
} // namespace OpenSHC
