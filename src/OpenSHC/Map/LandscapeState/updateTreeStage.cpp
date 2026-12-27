#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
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

    using Game::GameMode;
    using Map::Trees::TreeTypeShort;
    using UI::Enums::DisplayElementID;
    using UI::Enums::MenuViewType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3CF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3960
    void LandscapeState::updateTreeStage(uint treeID, uint rng)
    {
        if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
            if (DAT_GameCore.isTimeHalted) {
                return;
            }
            if (UI::DisplayElements::GetIfDisplayElementStateNotZero(UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO)) {
                return;
            }
        }
        if ((this->trees[treeID].rng1 & 0x3fU) != rng) {
            return;
        }
        int const treeType = this->trees[treeID].treeType;
        if (treeType >= 5 && treeType <= 19) {
            return;
        }
        if (this->trees[treeID].fellState != 0) {
            return;
        }
        if (this->trees[treeID].health < (short)this->trees[treeID].maxHealth) {
            return;
        }
        if (!this->isTreeGrowthEnabled) {
            return;
        }
        if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
            return;
        }
        this->trees[treeID].stageTracker++;
        if (this->trees[treeID].stageTracker
            < DAT_OrganismDefinedData.TreeStageLevels[treeType][this->trees[treeID].stage + 1]) {
            return;
        }
        this->trees[treeID].stage++;
        this->resetTreeWoodAndHealthForStage(treeID, this->trees[treeID].stage);
        if (this->trees[treeID].stage >= 6) {
            this->trees[treeID].state = 3;
            return;
        }
        if (this->trees[treeID].stage < 4) {
            return;
        }
        DAT_GameState.mapAndTime.treeSpreadCounter++;
        if (DAT_GameState.mapAndTime.treeSpreadCounter > DAT_GameState.mapAndTime.treeSpreadInterval) {
            DAT_GameState.mapAndTime.treeSpreadCounter = 0;
            this->trees[treeID].stage = 5;
            this->trees[treeID].stageTracker = DAT_OrganismDefinedData.TreeStageLevels[this->trees[treeID].treeType][5];
            return;
        }
        // set the spread counter to the lowest value for the tree type
        this->trees[treeID].stageTracker = DAT_OrganismDefinedData.TreeStageLevels[this->trees[treeID].treeType][3];
        this->trees[treeID].stage = 3;
        DAT_GameState.mapAndTime.newOrganismsValue2++;
        if (!this->setupBabyTreeLocation(
                treeID, this->trees[treeID].treeType, this->trees[treeID].xPosition, this->trees[treeID].yPosition)) {
            return;
        }
        int const size = DAT_LandscapeState.getValueFrom0UpTo3ForTreeTypeAndTreeStage(this->trees[treeID].treeType, 0);
        int const newTreeID = DAT_LandscapeState.createTree(DAT_PathFindingState.ALG_ResultX,
            DAT_PathFindingState.ALG_ResultY, (TreeType)this->trees[treeID].treeType, size, 0, 0, 0);
        DAT_TileMapState.LogicLayer[DAT_PathFindingState.ALG_ResultTile] |= LogicHelpers::L_TREE;
        DAT_TileMapState.OrganismLayer[DAT_PathFindingState.ALG_ResultTile] = (short)newTreeID;
        DAT_TileMapState.applyTreeBrushToLogicalLayer(newTreeID, 0);
        DAT_PathFindingState.updatePathLinkagesInAllEightDirections(
            this->trees[newTreeID].yPosition, this->trees[newTreeID].tile);
        DAT_GameState.mapAndTime.newOrganisms++;
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
    }

}
}
